NP = 4
PROGRAMI = zadatak zadatak1 zadatak2 zadatak3 zadatak4 zadatak5 zadatak6

all: $(PROGRAMI)

# svi zadaci redom
run: zadatak
	mpirun -np $(NP) ./zadatak

# pojedinacno: make run1, make run2...
run%: zadatak%
	mpirun -np $(NP) ./$<

zadatak: zadatak.cc
	mpicxx $< -o $@

zadatak%: zadatak%.cc
	mpicxx $< -o $@

clean:
	rm -f $(PROGRAMI)

.PHONY: all run clean
