#include <mpi.h>
#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>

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

    // Zadatak 2
    int broj = 0, primalac = 0;
    if (rank == 0) {
        sleep(1);  // da ostali procesi prvo ispisu svoje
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

    // Zadatak 3
    double prag = 0;
    if (rank == 0) {
        sleep(1);  // da ostali procesi prvo ispisu svoje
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

    // Zadatak 4
    int x = 0;
    if (rank == 0) {
        sleep(1);  // da ostali procesi prvo ispisu svoje
        std::cout << "[Zadatak 4] Unos x: " << std::flush;
        std::cin >> x;
    }
    MPI_Bcast(&x, 1, MPI_INT, 0, MPI_COMM_WORLD);
    int kvadrat = 0;  // centrala ne racuna kvadrat, pa u zbir ulazi sa 0
    if (rank != 0) kvadrat = (x + rank) * (x + rank);
    int zbir = 0;
    MPI_Reduce(&kvadrat, &zbir, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank == 0) std::cout << "[Zadatak 4] Zbir: " << zbir << std::endl;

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
