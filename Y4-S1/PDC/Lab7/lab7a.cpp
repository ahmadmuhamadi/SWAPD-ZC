#include <mpi.h>

#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (size != 2) {
        if (rank == 0) fprintf(stderr, "run with -np 2\n");
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    const int sizes[] = {16, 1024, 65536, 1 << 20}, trips = 100;
    if (rank == 0) printf("doubles,bytes,round_trip_us\n");
    for (int n : sizes) {
        std::vector<double> buf(n, 1.0);
        MPI_Barrier(MPI_COMM_WORLD);
        double t = MPI_Wtime();
        for (int i = 0; i < trips; i++) {
            if (rank == 0) {
                MPI_Send(buf.data(), n, MPI_DOUBLE, 1, 0, MPI_COMM_WORLD);
                MPI_Recv(buf.data(), n, MPI_DOUBLE, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            } else {
                MPI_Recv(buf.data(), n, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                MPI_Send(buf.data(), n, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD);
            }
        }
        t = MPI_Wtime() - t;
        if (rank == 0) printf("%d,%zu,%.2f\n", n, n * sizeof(double), t / trips * 1e6);
    }
    MPI_Finalize();
}
