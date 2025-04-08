CXX := g++
CXXFLAGS := -std=c++17 -Wall -Iinclude
LDFLAGS := -L/usr/lib -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

SRC_DIR := src
SRC := $(wildcard $(SRC_DIR)/*.cpp)
OBJ := $(SRC:.cpp=.o)

TARGET := tetris

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $^ -o $@ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean