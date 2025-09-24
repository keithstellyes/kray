CC := g++ -O2 -std=c++23 -Wall

all: tests circledrawer

tests: obj/tests.o
	$(CC) obj/tests.o  -o tests -lgtest

obj/tests.o: src/tests.cpp src/tuples.hpp src/Mat.hpp
	$(CC) src/tests.cpp -c -o obj/tests.o

obj/:
	mkdir -p obj

circledrawer: obj/circledrawer.o obj/SDLCanvas.o
	$(CC) obj/circledrawer.o obj/SDLCanvas.o -o circledrawer -lSDL3

obj/circledrawer.o: src/circledrawer.cpp src/SDLCanvas.hpp src/Canvas.hpp
	$(CC) src/circledrawer.cpp -c -o obj/circledrawer.o

obj/SDLCanvas.o: src/SDLCanvas.cpp src/SDLCanvas.hpp src/Canvas.hpp
	$(CC) src/SDLCanvas.cpp -c -o obj/SDLCanvas.o
