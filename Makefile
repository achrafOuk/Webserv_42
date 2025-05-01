COMPILER=c++
# FLAGS=-Wall -Wextra -Werror -std=c++98 -fsanitize=address
FLAGS=-std=c++98 -fsanitize=address -g

NAME=webserv
FILES=main2.cpp src/config/CommentRemover.cpp src/config/Parsing.cpp src/config/SyntaxError.cpp src/config/Token.cpp src/config/Tokenizer.cpp src/Server.cpp src/ServerHost.cpp src/utils/utils.cpp
FILES=main2.cpp src/config/CommentRemover.cpp src/config/Parsing.cpp src/config/SyntaxError.cpp src/config/Token.cpp src/config/Tokenizer.cpp src/Server.cpp src/ServerHost.cpp src/utils/utils.cpp

OBJ= $(FILES:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(COMPILER) $(FLAGS) -o $(NAME) $(OBJ)

%.o: %.cpp $(HEADERS)
	$(COMPILER) $(FLAGS) -c $< -o $@

re: fclean all

clean:
	@rm -rf $(OBJ)
	@echo "Cleaned the object files."

fclean: clean
	@rm -rf $(NAME)
	@echo "Cleaned the executable file."
