#!/bin/sh
set -e
cd "$(dirname "$0")"
mkdir -p bin results

g++ -O2 mapper.cpp -o bin/mapper
g++ -O2 reducer.cpp -o bin/reducer
./bin/mapper < book.txt | LC_ALL=C sort | ./bin/reducer > results/local_counts.txt
LC_ALL=C sort -k2 -nr results/local_counts.txt | head > results/local_top10.txt

docker build -q -t pdc-mpi ../Lab7 > /dev/null
docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp -v "$PWD":/lab -w /lab pdc-mpi sh -c '
    g++ -O2 -static mapper.cpp -o bin/mapper_static
    g++ -O2 -static reducer.cpp -o bin/reducer_static
'

docker compose down -v > /dev/null 2>&1
docker compose up -d

nn() {
    docker compose exec -T namenode "$@"
}

tries=0
until nn hdfs dfsadmin -report 2>/dev/null | grep -q 'Live datanodes (3)' &&
    nn yarn node -list 2>/dev/null | grep -q RUNNING; do
    tries=$((tries + 1))
    if [ $tries -gt 60 ]; then
        echo "cluster did not start"
        docker compose logs --tail 20
        exit 1
    fi
    sleep 3
done

docker compose cp book.txt namenode:/tmp/book.txt
docker compose cp bin/mapper_static namenode:/tmp/mapper
docker compose cp bin/reducer_static namenode:/tmp/reducer

nn hdfs dfs -mkdir -p /user/student/input
nn hdfs dfs -put /tmp/book.txt /user/student/input/
nn hdfs dfs -ls /user/student/input > results/ls.txt
nn hdfs fsck /user/student/input/book.txt -files -blocks -locations > results/fsck_rep3.txt
nn hdfs dfs -setrep -w 2 /user/student/input/book.txt
nn hdfs fsck /user/student/input/book.txt -files -blocks -locations > results/fsck_rep2.txt

nn sh -c 'cd /tmp && hadoop jar /opt/hadoop/share/hadoop/tools/lib/hadoop-streaming-*.jar \
    -files mapper,reducer \
    -input /user/student/input -output /user/student/out_wc \
    -mapper ./mapper -reducer ./reducer' > results/job.log 2>&1

nn sh -c "hdfs dfs -cat '/user/student/out_wc/part-*'" > results/hadoop_counts.txt
tr -d '\r' < results/hadoop_counts.txt | LC_ALL=C sort -k2 -nr | head > results/hadoop_top10.txt

if [ "$(LC_ALL=C sort results/local_counts.txt | sha256sum)" = "$(LC_ALL=C sort results/hadoop_counts.txt | sha256sum)" ]; then
    echo "local and Hadoop counts are identical" | tee results/compare.txt
else
    echo "local and Hadoop counts differ" | tee results/compare.txt
fi

echo "NameNode UI http://localhost:9870   YARN UI http://localhost:8088"
echo "stop the cluster with: docker compose down -v"
