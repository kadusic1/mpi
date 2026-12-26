#include <mpi.h>
#include <iostream>

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Moraju biti tacno 4 stanice
    if (size != 4) {
        if (rank == 0) std::cout << "Potrebna su tacno 4 procesa!" << std::endl;
        MPI_Finalize();
        return 0;
    }

    // Zadatak 1
    std::cout << "[Zadatak 1] Hello from " << rank << "!" << std::endl;

    MPI_Finalize();
}
