NAME = scop

OBJS = main.o glad.o
GLFW = glfw/build/src/libglfw3.a

CC = cc
CXX = c++
RM = rm -f

CFLAGS = -Wall -Wextra -Werror -I./include -I./glfw/include
CXXFLAGS = $(CFLAGS) -std=c++11

ifeq ($(shell uname), Darwin)
LDFLAGS = $(GLFW) -framework Cocoa -framework IOKit -framework OpenGL
else
LDFLAGS = $(GLFW) -lGL -lX11 -lpthread -lXrandr -lXi -ldl -lm
endif

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) -o $@

$(OBJS): | $(GLFW)

$(GLFW):
	./build_glfw.sh

main.o: main.cpp include/shader.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

glad.o: glad.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
