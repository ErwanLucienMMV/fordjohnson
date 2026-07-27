RED = \033[0;31m
GREEN = \033[0;32m
YELLOW = \033[0;33m
RESET = \033[0m

SRC = srcs/main.cpp srcs/PMergeMe.cpp

NAME = PmergeMe

OBJ = $(SRC:.cpp=.o)

CXXFLAGS = -std=c++98 -Wall -Werror -Wextra -Iincludes -g3

CXX = c++

%.o: %.cpp
	@$(CXX) $(CXXFLAGS) -c $< -o $@

all	: $(NAME)

$(NAME)	: $(OBJ)
	@echo "$(YELLOW)[$(NAME)] $(GREEN).o created $(RESET)"
	@$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)
	@echo "$(YELLOW)[$(NAME)] $(GREEN)executable created successfully$(RESET)"

clean	:
	@rm -rf $(OBJ)
	@echo "$(YELLOW)[$(NAME)] $(RED).o deleted$(RESET)"

fclean	: clean
	@rm -rf $(NAME)
	@echo "$(YELLOW)[$(NAME)] $(RED).a deleted$(RESET)"
	@echo "$(YELLOW)[$(NAME)] $(GREEN)forced clean successfull$(RESET)"

re	: fclean all

.PHONY: all clean fclean re
