# 1.
```
adi@legion:~/Fakultet/3semester/prs/mpi/ispit$ make
mpicxx zadatak.cc -o zadatak
mpirun -np 4 ./zadatak
Hello from 0!
Hello from 2!
Hello from 1!
Hello from 3!
adi@legion:~/Fakultet/3semester/prs/mpi/ispit$ make
mpirun -np 4 ./zadatak
Hello from 0!
Hello from 1!
Hello from 3!
Hello from 2!
adi@legion:~/Fakultet/3semester/prs/mpi/ispit$ make
mpirun -np 4 ./zadatak
Hello from 1!
Hello from 0!
Hello from 2!
Hello from 3!
adi@legion:~/Fakultet/3semester/prs/mpi/ispit$ make
mpirun -np 4 ./zadatak
Hello from 0!
Hello from 1!
Hello from 2!
Hello from 3!
adi@legion:~/Fakultet/3semester/prs/mpi/ispit$ make
mpirun -np 4 ./zadatak
Hello from 2!
Hello from 3!
Hello from 0!
Hello from 1!
```

Svaki put je drugi redoslijed ispisa jer redoslijed zavisi od toga kako sistem
operativni sistem rasporedjuje procese.

# 5.
Umjesto Gather koristiti Reduce. Svaka stanica sabere lokalno svojih 5 mjerenja
pa onda MPI_Reduce sa MPI_Sum sabere ta 4 zbira i root je centrala. Centrala rezultat
dijeli sa 4.