#!/bin/sh
set -e
cd "$(dirname "$0")"
mkdir -p bin results
docker build -q -t pdc-mpi . > /dev/null
in_container="docker run --rm --user $(id -u):$(id -g) -e HOME=/tmp -v $PWD:/lab -w /lab pdc-mpi"

$in_container sh -c '
    mpicxx -O2 -std=c++17 lab7a.cpp -o bin/lab7a
    mpicxx -O2 -std=c++17 lab7b.cpp -o bin/lab7b
    g++ -O2 -std=c++17 -pthread rpc_server.cpp -o bin/rpc_server
    g++ -O2 -std=c++17 rpc_client.cpp -o bin/rpc_client
    : > results/pingpong.csv
    for i in 1 2 3; do mpirun -np 2 bin/lab7a >> results/pingpong.csv; done
    : > results/overlap.txt
    for i in 1 2 3; do mpirun -np 2 bin/lab7b >> results/overlap.txt; done
    : > results/overlap_tcp.txt
    for i in 1 2 3; do mpirun --mca btl self,tcp --mca btl_tcp_if_include lo -np 2 bin/lab7b >> results/overlap_tcp.txt; done
'
python3 plot.py | tee results/plot.txt

cleanup() {
    docker rm -f rpc-server > /dev/null 2>&1 || true
    docker network rm rpc-net > /dev/null 2>&1 || true
}
cleanup
trap cleanup EXIT
docker network create rpc-net > /dev/null

server() {
    docker rm -f rpc-server > /dev/null 2>&1 || true
    docker run -d --name rpc-server --network rpc-net -v "$PWD/bin":/bin-lab:ro pdc-mpi /bin-lab/rpc_server $1 > /dev/null
    sleep 1
}
client() {
    docker run --rm --network rpc-net -v "$PWD/bin":/bin-lab:ro pdc-mpi /bin-lab/rpc_client rpc-server "$@"
}

server 0
{
    echo '--- client container ---'
    client 3
    echo '--- server container ---'
    docker logs rpc-server
} > results/rpc.txt

server 10
{
    echo '--- server killed during the call ---'
    (sleep 2; docker kill rpc-server > /dev/null) &
    client 5 || true
    wait
} > results/rpc_failures.txt

server 10
{
    echo '--- server alive but slower than the 3 s timeout ---'
    client 3 || true
    docker logs rpc-server
} >> results/rpc_failures.txt
