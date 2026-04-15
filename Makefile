# Makefile for Student Management System
# For Linux/MacOS users

CXX = g++
CXXFLAGS = -O2 -Wall -std=c++11
TARGET = StudentManagementSystem
SOURCE = StudentManagementSystem.cpp
OBJECT = $(SOURCE:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECT)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECT)

$(OBJECT): $(SOURCE)
	$(CXX) $(CXXFLAGS) -c $(SOURCE)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECT) $(TARGET)

distclean: clean
	rm -f students.dat

rebuild: clean all

help:
	@echo "Available targets:"
	@echo "  make         - Compile the program"
	@echo "  make run     - Compile and run the program"
	@echo "  make clean   - Remove object files and executable"
	@echo "  make distclean - Remove all generated files including data"
	@echo "  make rebuild - Clean and recompile"
	@echo "  make help    - Show this help message"

.PHONY: all run clean distclean rebuild help
