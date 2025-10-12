CC := g++ -O2 -std=c++23 -Wall
SRCS := src/tuples.hpp src/Mat.hpp src/Ray.hpp src/Shape.hpp src/PointLight.hpp src/Light.hpp src/Color.hpp src/Material.hpp

all: tests circledrawer clockdrawer kray kray_chapter6

tests: obj/tests.o
	$(CC) obj/tests.o  -o tests -lgtest

obj/tests.o: src/tests.cpp  $(SRCS)
	$(CC) src/tests.cpp -c -o obj/tests.o

obj/:
	mkdir -p obj

clockdrawer: obj/clockdrawer.o obj/SDLCanvas.o
	$(CC) obj/clockdrawer.o obj/SDLCanvas.o -o clockdrawer -lSDL3

obj/clockdrawer.o: src/clockdrawer.cpp src/SDLCanvas.hpp
	$(CC) src/clockdrawer.cpp -c -o obj/clockdrawer.o

circledrawer: obj/circledrawer.o obj/SDLCanvas.o
	$(CC) obj/circledrawer.o obj/SDLCanvas.o -o circledrawer -lSDL3

obj/circledrawer.o: src/circledrawer.cpp $(SRCS)
	$(CC) src/circledrawer.cpp -c -o obj/circledrawer.o

obj/SDLCanvas.o: src/SDLCanvas.cpp src/SDLCanvas.hpp src/Canvas.hpp src/Color.hpp
	$(CC) src/SDLCanvas.cpp -c -o obj/SDLCanvas.o

kray: obj/kray.o obj/SDLCanvas.o
	$(CC) obj/kray.o obj/SDLCanvas.o -o kray -lSDL3

obj/kray.o: src/kray.cpp $(SRCS)
	$(CC) src/kray.cpp -c -o obj/kray.o

kray_chapter6: obj/kray_chapter6.o obj/SDLCanvas.o
	$(CC) obj/kray_chapter6.o obj/SDLCanvas.o -o kray_chapter6 -lSDL3

obj/kray_chapter6.o: src/kray_chapter6.cpp $(SRCS)
	$(CC) src/kray_chapter6.cpp -c -o obj/kray_chapter6.o
