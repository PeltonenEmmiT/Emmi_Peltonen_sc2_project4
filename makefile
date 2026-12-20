all: p

walker.o : walker.cpp
	g++-16 -std=c++26 walker.cpp -c

project.o : project.cpp walker.o
	g++-16 -std=c++26 project.cpp -c

p : project.o walker.o
	g++-16 -std=c++26 walker.o project.o -o p

clean:
	rm -f ./*.o
	rm -f p