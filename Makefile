COMPILER=c++
FLAGS=-Wall -Wextra -Werror -std=c++98
NAME=webserv

FILES = AForm.cpp Bureaucrat.cpp main.cpp PresidentialPardonForm.cpp RobotomyRequestForm.cpp ShrubberyCreationForm.cpp

HEADERS = AForm.hpp Bureaucrat.hpp PresidentialPardonForm.hpp RobotomyRequestForm.hpp ShrubberyCreationForm.hpp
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
