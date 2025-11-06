CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2

BIN = lab10
SRC = main.cpp cal.cpp
HDR = cal.hpp

.PHONY: all run clean Lab10

all: $(BIN)

$(BIN): $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) -o $(BIN) $(SRC)

Lab10: $(BIN)
	cp $(BIN) Lab10

run: $(BIN)
	./$(BIN) tests.txt

clean:
	rm -f $(BIN) Lab10
