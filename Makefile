SRCS = main.cpp
OBJS = $(SRCS:.cpp=.o)
CXX = c++
RM = rm -f

CXXFLAGS = -Wall -Wextra -Werror -I./glfw/include
LDFLAGS = -L./glfw/build/src -lglfw3 -lGL -lX11 -lpthread -lXrandr -lXi -ldl

NAME = scop

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ $(LDFLAGS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

