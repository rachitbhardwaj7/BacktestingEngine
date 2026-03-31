# Simple Makefile for Windows (MinGW/g++)
# Usage: make
#        make clean

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
TARGET = backtest_engine.exe
SRC = src/main.cpp
INCLUDE = -I src

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDE) -o $(TARGET) $(SRC)

run: $(TARGET)
	.\$(TARGET)

clean:
	del $(TARGET) 2>nul || true
	rmdir /s /q build 2>nul || true

rebuild: clean all

.PHONY: all run clean rebuild
