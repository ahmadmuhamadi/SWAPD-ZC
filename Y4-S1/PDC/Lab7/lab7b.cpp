#include <mpi.h>

#include <cmath>
#include <cstdio>
#include <vector>

const int N = 1 << 20, ROUNDS = 100, CHUNKS = 200;

double compute(long steps, MPI_Request* q) {
    double s = 0;
    int done = 0;
    for (int c = 0; c < CHUNKS; c++) {
        for (long i = 0; i < steps / CHUNKS; i++) s += std::sqrt((double)i + c);
        if (q && !done) MPI_Testall(2, q, &done, MPI_STATUSES_IGNORE);
    }
    return s;
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    int other = 1 - rank;
    std::vector<double> sbuf(N, 1.0), rbuf(N, 0.0);
    volatile double sink = 0;
    const long steps = 2000000;

    auto run = [&](bool comm, bool work, bool test) {
        MPI_Barrier(MPI_COMM_WORLD);
        double t = MPI_Wtime();
        for (int r = 0; r < ROUNDS; r++) {
            MPI_Request q[2];
            if (comm) {
                MPI_Irecv(rbuf.data(), N, MPI_DOUBLE, other, 0, MPI_COMM_WORLD, &q[0]);
                MPI_Isend(sbuf.data(), N, MPI_DOUBLE, other, 0, MPI_COMM_WORLD, &q[1]);
            }
            if (work) sink = sink + compute(steps, test ? q : nullptr);
            if (comm) MPI_Waitall(2, q, MPI_STATUSES_IGNORE);
        }
        return (MPI_Wtime() - t) / ROUNDS * 1e3;
    };

    double comm = run(true, false, false);
    double work = run(false, true, false);
    double plain = run(true, true, false);
    double tested = run(true, true, true);

    if (rank == 0) {
        printf("message %zu bytes, %d rounds, times in ms per round\n", N * sizeof(double), ROUNDS);
        printf("communication only          %.3f\n", comm);
        printf("computation only            %.3f\n", work);
        const char* names[] = {"overlapped, Waitall only", "overlapped, with Testall"};
        double times[] = {plain, tested};
        for (int i = 0; i < 2; i++) {
            double hidden = comm + work - times[i];
            printf("%-27s %.3f  hidden %.3f (%.0f%% of communication)\n", names[i], times[i],
                   hidden, 100 * hidden / comm);
        }
    }
    MPI_Finalize();
}
