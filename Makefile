# Compiler
CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Wno-unused-parameter

# SDL paths
INCLUDES = -I libraries/SDL3-3.2.26/x86_64-w64-mingw32/include
LIBS     = -L libraries/SDL3-3.2.26/x86_64-w64-mingw32/lib -lSDL3

# Source files
SRC = Main.cpp Game.cpp
OBJ = $(SRC:.cpp=.o)

# Output
OUT = game.exe

all: $(OUT)

$(OUT) : $(OBJ)
	$(CXX) $(OBJ) $(LIBS) -o $(OUT)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	del *.o $(OUT)
