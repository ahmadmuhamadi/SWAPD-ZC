#!/bin/sh
set -e
cd "$(dirname "$0")"
mkdir -p bin results
for p in kvserver kvclient loadtest chord p2p; do
    g++ -O2 -std=c++17 -pthread $p.cpp -o bin/$p
done
g++ -O2 -std=c++17 -pthread -DNO_MUTEX kvserver.cpp -o bin/kvserver_nomutex

start() {
    ./bin/$1 > /dev/null 2>&1 &
    server=$!
    sleep 0.5
    kill -0 $server
}

start kvserver
printf 'PUT name ali\nGET name\nDELETE name\nGET name\nHELLO\n' | nc 127.0.0.1 5000 > results/nc.txt
printf 'PUT x 1\nGET x\n' | ./bin/kvclient > results/client.txt
for i in 1 2 3; do ./bin/loadtest; done > results/loadtest.txt
kill $server
wait $server 2>/dev/null || true

: > results/loadtest_nomutex.txt
for i in 1 2 3; do
    start kvserver_nomutex
    timeout 60 ./bin/loadtest >> results/loadtest_nomutex.txt || echo "load test did not finish" >> results/loadtest_nomutex.txt
    if kill $server 2>/dev/null; then
        echo "run $i: server survived" >> results/loadtest_nomutex.txt
        wait $server 2>/dev/null || true
    else
        code=0
        wait $server || code=$?
        echo "run $i: server crashed, exit status $code" >> results/loadtest_nomutex.txt
    fi
done

clang++ -O1 -g -std=c++17 -pthread -fsanitize=thread -DNO_MUTEX kvserver.cpp -o bin/kvserver_tsan
./bin/kvserver_tsan > /dev/null 2> results/tsan.txt &
server=$!
sleep 1
timeout 120 ./bin/loadtest > /dev/null || true
kill $server 2>/dev/null || true
wait $server 2>/dev/null || true
echo "data race reports: $(grep -c 'WARNING: ThreadSanitizer' results/tsan.txt)"

./bin/chord > results/chord.txt
for seed in 1 2 3; do ./bin/p2p $seed; done > results/p2p.txt
