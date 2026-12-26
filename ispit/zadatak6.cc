#include <mpi.h>
#include <iostream>
#include <string>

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

    // Zadatak 6
    struct Kartica {
        int sifra;
        double temperatura;
        char naziv[11];  // 10 znakova + '\0'
    };
    Kartica k = {};  // sve na nulu, pa je i '\0' vec na kraju naziva
    if (rank == 0) {
        std::cout << "[Zadatak 6] Unos sifre: " << std::flush;
        std::cin >> k.sifra;
        std::cout << "[Zadatak 6] Unos temperature: " << std::flush;
        std::cin >> k.temperatura;
        std::string naziv;
        std::cout << "[Zadatak 6] Unos naziva (tacno 10 znakova): " << std::flush;
        while (std::getline(std::cin >> std::ws, naziv) && naziv.size() != 10) {
            std::cout << "[Zadatak 6] Naziv mora imati tacno 10 znakova, ponovo: " << std::flush;
        }
        naziv.copy(k.naziv, 10);
        MPI_Send(&k, sizeof(Kartica), MPI_BYTE, 1, 0, MPI_COMM_WORLD);
    } else if (rank == 1) {
        MPI_Recv(&k, sizeof(Kartica), MPI_BYTE, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        std::cout << "[Zadatak 6] Stanica 1 je primila: " << k.sifra << ", " << k.temperatura << ", " << k.naziv << std::endl;
    }

    MPI_Finalize();
}
