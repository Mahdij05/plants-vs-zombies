CXX = g++ -g -std=c++20

FILES = build/PVZ.o build/Game.o
SFMLFLAGS = -lsfml-graphics -lsfml-window -lsfml-system
EXE = PlantsVsZombies.out

all: $(EXE)

$(EXE): $(FILES)
	$(CXX) $^ -o $@ $(SFMLFLAGS)

build/Game.o: cpp/Game.cpp hpp/Game.hpp hpp/include.hpp
	$(CXX) -c $< -o $@
build/PVZ.o: cpp/PVZ.cpp hpp/Game.hpp hpp/include.hpp
	$(CXX) -c $< -o $@

.PHONY: all clean

clean:
	rm -f $(FILES) $(EXE)