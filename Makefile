CXX = g++
CXXFLAGS = -std=c++20 -Iglfw/include -I includes
LDFLAGS = -Lbuild/glfw_build/src -lglfw3 -lX11 -lXrandr -lXi -lGL -lpthread -ldl

SRC = src/main.cpp
OBJ = $(SRC:.cpp=.o)
RM = rm -f
BIN = scop

all: $(BIN)

$(BIN): $(OBJ)
	$(CXX) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	${RM} $(OBJ) $(BIN)

fclean: clean
	${RM} ${NAME}

re: fclean all
