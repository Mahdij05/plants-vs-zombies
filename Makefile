CXX = g++ -g -std=c++20

FILES = build/PVZ.o build/Game.o build/Field.o build/Plant.o build/Sunflower.o build/Zombie.o build/Seed.o
SFMLFLAGS = -lsfml-graphics -lsfml-window -lsfml-system
EXE = pvz.out
INCLUDE_HPP = hpp/include.hpp

all: $(EXE)

$(EXE): $(FILES)
	$(CXX) $^ -o $@ $(SFMLFLAGS)

build/Game.o: cpp/Game.cpp hpp/Game.hpp $(INCLUDE_HPP)
	$(CXX) -c $< -o $@
build/PVZ.o: cpp/PVZ.cpp hpp/Game.hpp $(INCLUDE_HPP)
	$(CXX) -c $< -o $@
build/Field.o: cpp/Field.cpp hpp/Field.hpp $(INCLUDE_HPP)
	$(CXX) -c $< -o $@
build/Plant.o: cpp/Plant.cpp hpp/Plant.hpp $(INCLUDE_HPP)
	$(CXX) -c $< -o $@
build/Sunflower.o: cpp/Sunflower.cpp hpp/Sunflower.hpp $(INCLUDE_HPP)
	$(CXX) -c $< -o $@
build/Zombie.o: cpp/Zombie.cpp hpp/Zombie.hpp $(INCLUDE_HPP)
	$(CXX) -c $< -o $@
build/Seed.o: cpp/Seed.cpp hpp/Seed.hpp $(INCLUDE_HPP)
	$(CXX) -c $< -o $@
.PHONY: all clean

clean:
	rm -f $(FILES) $(EXE)