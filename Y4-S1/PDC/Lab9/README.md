# PDC Lab 9: Hadoop HDFS and First MapReduce Job

```bash
./run.sh
docker compose down -v
```

Needs Docker. The cluster has 1 NameNode, 3 DataNodes, 1 ResourceManager and 1 NodeManager (Hadoop 3.3.6). The input is Pride and Prejudice from Project Gutenberg (`book.txt`, 772479 bytes). The mapper and reducer are compiled statically in a Linux container so they run on the cluster nodes.

While the cluster is up: NameNode UI at http://localhost:9870, YARN UI at http://localhost:8088.

## Top 10 words

| Word | Count |
|---|---:|
| the | 4841 |
| to | 4374 |
| of | 3956 |
| and | 3785 |
| her | 2276 |
| i | 2102 |
| a | 2079 |
| in | 2037 |
| was | 1877 |
| she | 1745 |

The local pipeline and the Hadoop job give identical counts for every word (`results/compare.txt`).

## Blocks and replicas

| | Blocks | Replicas | Nodes |
|---|---:|---:|---|
| before `setrep` | 1 | 3 | all three DataNodes |
| after `setrep 2` | 1 | 2 | two of the three DataNodes |

The file is much smaller than the 128 MB block size, so it is one block. Full output with node addresses is in `results/fsck_rep3.txt` and `results/fsck_rep2.txt`.

## Map and reduce tasks

**2 map tasks and 1 reduce task** (`results/job.log`).

Hadoop Streaming asks for at least 2 map tasks by default, so the single block was cut into 2 input splits. With large files there is about one map task per block. The default number of reducers is 1.

## Map, shuffle and reduce

- **Map:** `mapper` reads its split and writes `word<TAB>1` for every word.
- **Shuffle and sort:** Hadoop moves the pairs to the reducer and sorts them by word.
- **Reduce:** `reducer` adds up each run of equal words.
