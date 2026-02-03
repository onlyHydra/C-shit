CC = g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

SRCS = main.cpp A.cpp B.cpp C.cpp Base.cpp identify.cpp
OBJS = $(SRCS:.cpp=.o)

NAME = exec

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CXXFLAGS) -o $(NAME) $(OBJS)

%.o: %.cpp
	$(CC) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all
