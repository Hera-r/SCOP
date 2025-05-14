SRCS = main.cpp glad.c

OBJS = $(SRCS:.cpp=.o)
OBJS := $(OBJS:.c=.o)

NAME = scop
CXX = c++
RM = rm -f

CXXFLAGS = -Wall -Wextra -Werror -I./glfw/include
LDFLAGS = -L./glfw/build/src -lglfw3 -lGL -lX11 -lpthread -lXrandr -lXi -ldl

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ $(LDFLAGS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.o: %.c
	$(CXX) $(CXXFLAGS) -x c -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

