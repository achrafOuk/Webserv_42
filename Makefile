COMPILER=c++
# FLAGS=-Wall -Wextra -Werror -std=c++98 -fsanitize=address
FLAGS=-std=c++98 -O0 -g -gdwarf-4 #-fsanitize=address 

NAME=webserv
FILES=main.cpp src/config/CommentRemover.cpp src/config/Parsing.cpp src/config/SyntaxError.cpp src/config/Token.cpp src/config/Tokenizer.cpp src/Server.cpp src/ServerHost.cpp src/utils/utils.cpp src/utils/url_parser_utils.cpp src/config/ServerHostFactory.cpp src/LocationConfig.cpp src/CgiConfig.cpp


HEADERS=src/CgiConfig.hpp src/config/CommentRemover.hpp src/config/Parsing.hpp src/config/ServerHostFactory.hpp src/config/SyntaxError.hpp src/config/Token.hpp src/config/Tokenizer.hpp src/LocationConfig.hpp src/ServerHost.hpp src/Server.hpp src/utils/utils.hpp src/LocationConfig.hpp src/CgiConfig.hpp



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
