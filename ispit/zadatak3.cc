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

    // Zadatak 3
    double prag = 0;
    if (rank == 0) {
        std::cout << "[Zadatak 3] Unos praga: " << std::flush;
        std::cin >> prag;
    }
    MPI_Bcast(&prag, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    int temperatura = 20 + 5 * rank;  // svaka stanica zna samo svoju
    if (temperatura > prag) {
        std::cout << "[Zadatak 3] Stanica " << rank << ": ALARM" << std::endl;
    } else {
        std::cout << "[Zadatak 3] Stanica " << rank << ": OK" << std::endl;
    }

    MPI_Finalize();
}
