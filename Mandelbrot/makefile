
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
SFML = $(shell pkg-config --cflags --libs sfml-graphics sfml-window sfml-system)

TARGET = mandelbrot.out
SOURCES = main.cpp ComplexPlane.cpp

all:
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(SFML)

clean:
	rm -f $(TARGET)
