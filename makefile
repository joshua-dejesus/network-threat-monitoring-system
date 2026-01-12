all: main

main: main.o AVLTree.o HashTable.o Packet.o
	g++ -std=c++17 -Wall -Wextra -g main.o AVLTree.o HashTable.o Packet.o -o main

main.o: main.cpp HashTable.h AVLTree.h Packet.h
	g++ -std=c++17 -Wall -Wextra -g -c main.cpp

AVLTree.o: AVLTree.cpp AVLTree.h Packet.h
	g++ -std=c++17 -Wall -Wextra -g -c AVLTree.cpp

HashTable.o: HashTable.cpp HashTable.h AVLTree.h Packet.h
	g++ -std=c++17 -Wall -Wextra -g -c HashTable.cpp

Packet.o: Packet.cpp Packet.h
	g++ -std=c++17 -Wall -Wextra -g -c Packet.cpp

clean:
	rm -f *.o main
