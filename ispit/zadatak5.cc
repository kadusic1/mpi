#include <mpi.h>
#include <iostream>
#include <vector>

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

    // Zadatak 5
    const int n = 5;  // broj mjerenja po stanici
    int mjerenja[n];
    for (int i = 0; i < n; i++) mjerenja[i] = i + rank;
    int ukupno = size * n;
    std::vector<int> arhiva(ukupno);  // bitna samo na centrali
    MPI_Gather(mjerenja, n, MPI_INT, arhiva.data(), n, MPI_INT, 0, MPI_COMM_WORLD);
    if (rank == 0) {
        double zbir = 0;
        std::cout << "[Zadatak 5] Arhiva: ";
        for (int i = 0; i < ukupno; i++) {
            std::cout << arhiva[i] << " ";
            zbir += arhiva[i];
        }
        std::cout << std::endl;
        std::cout << "[Zadatak 5] Prosjek: " << zbir / ukupno << std::endl;
    }

    MPI_Finalize();
}
