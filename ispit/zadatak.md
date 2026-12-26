Četiri mjerne stanice rade kao 4 MPI procesa. Stanica 0 je centrala i jedina ima tastaturu. Napravite jednu konzolnu aplikaciju u kojoj operater na centrali unosi redni broj zadatka (1–6), a zatim sve stanice izvršavaju taj zadatak.
Zadaci
1. Prijava stanica
Svaka stanica ispisuje Hello from {redni broj stanice}!. Pokrenite zadatak pet puta. U plan upišite šta primjećujete u redoslijedu ispisa i zašto se to dešava.
2. Poruka jednoj stanici
Operater unosi cijeli broj i redni broj stanice kojoj je namijenjen (1–3). Samo ta stanica ispisuje Stanica {id} je primila {broj}. Ako stanica ne postoji, centrala ispisuje Neispravan primalac.
Primjer: za unos 42 i 2 ispis je Stanica 2 je primila 42.
3. Prag za alarm
Operater unosi prag temperature. Svaka stanica, uključujući centralu, zna samo svoju temperaturu, koja iznosi 20 + 5 × redni broj stanice. Svaka stanica sama odlučuje i ispisuje Stanica {id}: ALARM ako je njena temperatura veća od praga, a inače Stanica {id}: OK.
Primjer: za prag 28 stanice 0 i 1 ispisuju OK, a stanice 2 i 3 ALARM.
4. Zajednički rezultat
Operater unosi cijeli broj x. Stanice 1, 2 i 3 računaju (x + redni broj stanice)². Centrala ispisuje samo zbir ta tri rezultata. Pojedinačni rezultati joj ne trebaju, a njena vlastita vrijednost ne ulazi u zbir.
Primjer: za x = 2 zbir je 9 + 16 + 25 = 50.
5. Dnevni izvještaj
Svaka stanica pravi niz od 5 mjerenja, gdje je mjerenje i jednako i + redni broj stanice, za i od 0 do 4. Centrala u jednom nizu arhivira svih 20 mjerenja, poredanih po stanicama, a zatim ispisuje arhivu i prosjek.
Primjer: stanica 2 ima mjerenja 2, 3, 4, 5, 6. Ukupan prosjek je 3.5.
U plan upišite i odgovor: šta biste promijenili da centrali treba samo prosjek, bez arhive?
6. Kartica stanice
Operater unosi cijeli broj (šifru), realan broj (temperaturu) i naziv od tačno 10 znakova. Centrala sva tri podatka dostavlja stanici 1, koja ih ispisuje. Dozvoljena je samo jedna poruka, odnosno jedan poziv MPI_Send. Brojevi se ne smiju pretvarati u tekst.
Primjer: 7, 23.5, SARAJEVO01.
