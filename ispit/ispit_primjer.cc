#include <mpi.h>
#include <iostream>
#include <vector>
#include <unistd.h>

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Zadatak 1
    std::cout << "[Zadatak 1] Hello from " << rank << "!" << std::endl;

    // Zadatak 2
    int broj;
    if (rank == 0) {
        sleep(1);  // da ostali procesi prvo ispisu svoje
        std::cout << "[Zadatak 2] Unos: " << std::flush;
        std::cin >> broj;
        MPI_Send(&broj, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
    } else if (rank == 1) {
        MPI_Recv(&broj, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        std::cout << "[Zadatak 2] Proces 1 je primio " << broj << std::endl;
    }

    // Zadatak 3
    if (rank == 0) {
        sleep(1);  // da ostali procesi prvo ispisu svoje
        std::cout << "[Zadatak 3] Unos: " << std::flush;
        std::cin >> broj;
    }
    MPI_Bcast(&broj, 1, MPI_INT, 0, MPI_COMM_WORLD);
    if (rank != 0) {
        std::cout << "[Zadatak 3] Broj koji je primio " << rank << " je " << broj << std::endl;
    }

    // Zadatak 4
    if (rank == 0) {
        sleep(1);  // da ostali procesi prvo ispisu svoje
        std::cout << "[Zadatak 4] Unos: " << std::flush;
        std::cin >> broj;
    }
    MPI_Bcast(&broj, 1, MPI_INT, 0, MPI_COMM_WORLD);
    int kvadrat = 0;  // proces 0 ne racuna kvadrat, pa u sumu ulazi sa 0
    if (rank != 0) kvadrat = broj * broj;
    int suma = 0;
    MPI_Reduce(&kvadrat, &suma, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank == 0) std::cout << "[Zadatak 4] Suma kvadrata: " << suma << std::endl;

    // Zadatak 5
    int niz[5];
    for (int i = 0; i < 5; i++) niz[i] = i + rank;
    std::vector<int> svi(5 * size);  // bitan samo na procesu 0
    MPI_Gather(niz, 5, MPI_INT, svi.data(), 5, MPI_INT, 0, MPI_COMM_WORLD);
    if (rank == 0) {
        double zbir = 0;
        for (int x : svi) zbir += x;
        std::cout << "[Zadatak 5] Prosjek: " << zbir / svi.size() << std::endl;
    }

    // Zadatak 6
    struct Podaci {
        int cijeli;
        double realan;
        char znakovi[10];
    };
    Podaci p;
    if (rank == 0) {
        p = {5, 3.14, "abcdefghi"};  // 9 znakova + '\0'
        MPI_Send(&p, sizeof(Podaci), MPI_BYTE, 1, 0, MPI_COMM_WORLD);
    } else if (rank == 1) {
        MPI_Recv(&p, sizeof(Podaci), MPI_BYTE, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        std::cout << "[Zadatak 6] " << p.cijeli << " " << p.realan << " " << p.znakovi << std::endl;
    }

    MPI_Finalize();
}
