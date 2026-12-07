
CXX = g++
AR = ar

CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude
ARFLAGS = rcs

SRC = src
OBJ = obj
LIB = lib

APP = LinearSystemSolver
STATIC_LIB = $(LIB)/libLinearSystemSolver.a

HEADERS = $(wildcard include/*.h)

LIB_OBJECTS = $(OBJ)/matrix.o $(OBJ)/solver.o $(OBJ)/vector.o
MAIN_OBJECT = $(OBJ)/main.o

.PHONY: all clean app library

all: app library

# Static library
library: $(STATIC_LIB)

$(STATIC_LIB): $(LIB_OBJECTS)
	mkdir -p $(LIB)
	$(AR) $(ARFLAGS) $@ $^

# Executable
app: $(APP)

$(APP): $(MAIN_OBJECT) $(STATIC_LIB)
	$(CXX) $(CXXFLAGS) -o $@ $(MAIN_OBJECT) -L$(LIB) -lLinearSystemSolver

# Object files
$(OBJ)/%.o: $(SRC)/%.cpp $(HEADERS)
	mkdir -p $(OBJ)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)/*.o $(APP) $(STATIC_LIB)
