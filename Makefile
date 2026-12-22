a.out: Grafo.o main.o
	g++ Grafo.o main.o

Grafo.o: Grafo.cpp Grafo.h
	g++ -c Grafo.cpp

main.o: main.cpp Grafo.h
	g++ -c main.cpp
