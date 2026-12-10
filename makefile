execute: main.o cityGraph.o EmergencyHeap.o
	g++ -o execute main.o cityGraph.o EmergencyHeap.o

main.o: cityGraph.h main.cpp
	g++ -c main.cpp

cityGraph.o: Edge.h cityGraph.cpp cityGraph.h LinkedQueue.h LinkedStack.h node.h Route.h EmergencyHeap.h
	g++ -c cityGraph.cpp

EmergencyHeap.o: Emergency.h EmergencyHeap.h EmergencyHeap.cpp
	g++ -c EmergencyHeap.cpp

make clean:
	rm *.o execute