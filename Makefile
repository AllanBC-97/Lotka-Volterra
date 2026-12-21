CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

TARGET = rk4
SRC = rk4_oat.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean plot plot_oat

plot: run
	python3 graficos.py

plot_oat: run
	python3 plot_oat.py