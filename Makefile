# Makefile for password generator

CXX = g++
CXXFLAGS = -std=c++11 -O2 -Wall -Wextra
TARGET = pass_generator
SOURCE = pass_generator.cpp

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

clean:
	rm -f $(TARGET)

install:
	cp $(TARGET) /usr/local/bin/

uninstall:
	rm -f /usr/local/bin/$(TARGET)
