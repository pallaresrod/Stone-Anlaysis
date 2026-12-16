##
## EPITECH PROJECT, 2026
## Stone Analysis
## File description:
## Makefile
##

CXX = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -Werror -I./include/ 
LDFLAGS =

SRC_FILES = src/Fft.cpp \
			src/Wavfile.cpp \
			src/ParseFrequency.cpp \
			src/Decypher.cpp \
			src/Cypher.cpp \
			src/Analyzer.cpp \
			src/ArgParser.cpp \

SRC = src/main.cpp $(SRC_FILES)
OBJ = $(SRC:.cpp=.o)

OUT = stone_analysis
TEST_NAME = unit_tests
TEST_SRCS = $(SRC_FILES)
TEST_FLAGS = -lcriterion

all: $(OUT)

$(OUT): $(OBJ)
	$(CXX) $(OBJ) -o $(OUT) $(LDFLAGS)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(OUT)
	rm -f $(TEST_NAME)
	find . -name "*.gcda" -delete
	find . -name "*.gcno" -delete

re: fclean all

TEST_FILES = tests/test_fft.cpp \
			 tests/test_parse_frequency.cpp \
			 tests/test_arg_parser.cpp \
			 tests/test_wavfile.cpp \
			 tests/test_steganography.cpp \
			 tests/test_redirect.cpp \
			 tests/test_analyzer.cpp

tests_run:
	$(CXX) -o $(TEST_NAME) --coverage $(TEST_SRCS) $(TEST_FILES) $(CXXFLAGS) $(TEST_FLAGS)
	./$(TEST_NAME)

.PHONY: all clean fclean re tests_run