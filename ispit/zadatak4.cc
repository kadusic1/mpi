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

    // Zadatak 4
    int x = 0;
    if (rank == 0) {
        std::cout << "[Zadatak 4] Unos x: " << std::flush;
        std::cin >> x;
    }
    MPI_Bcast(&x, 1, MPI_INT, 0, MPI_COMM_WORLD);
    int kvadrat = 0;  // centrala ne racuna kvadrat, pa u zbir ulazi sa 0
    if (rank != 0) kvadrat = (x + rank) * (x + rank);
    int zbir = 0;
    MPI_Reduce(&kvadrat, &zbir, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank == 0) std::cout << "[Zadatak 4] Zbir: " << zbir << std::endl;

    MPI_Finalize();
}
