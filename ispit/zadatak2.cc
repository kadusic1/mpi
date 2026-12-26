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

    // Zadatak 2
    int broj = 0, primalac = 0;
    if (rank == 0) {
        std::cout << "[Zadatak 2] Unos broja: " << std::flush;
        std::cin >> broj;
        std::cout << "[Zadatak 2] Unos stanice (1-" << size - 1 << "): " << std::flush;
        std::cin >> primalac;
    }
    MPI_Bcast(&primalac, 1, MPI_INT, 0, MPI_COMM_WORLD);  // da svaka stanica zna da li prima poruku
    if (rank == 0) {
        if (primalac < 1 || primalac >= size) {
            std::cout << "[Zadatak 2] Neispravan primalac" << std::endl;
        } else {
            MPI_Send(&broj, 1, MPI_INT, primalac, 0, MPI_COMM_WORLD);
        }
    } else if (rank == primalac) {
        MPI_Recv(&broj, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        std::cout << "[Zadatak 2] Stanica " << rank << " je primila " << broj << std::endl;
    }

    MPI_Finalize();
}
