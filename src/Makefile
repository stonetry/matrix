CC = gcc --sysroot=/Library/Developer/CommandLineTools/SDKs/MacOSX14.sdk 
CFLAGS = -Wall -Werror -Wextra -std=c11
LDFLAGS = -lcheck
SOURCES = s21_matrix_func.c help_functions.c
LIBS = $(shell pkg-config --libs check)
GCOVFLAGS = -fprofile-arcs -ftest-coverage
SRC = matrix_tests/test_s21_matrix.c
EXECUTABLE = s21_matrix

all: s21_matrix.a

clang:
	clang-format -i $(SRC) $(SOURCES)

test: s21_matrix.a
	$(CC) $(CFLAGS) $(SRC) s21_matrix.a -o test $(LIBS)
	./test

gcov_report: 
	$(CC) $(CFLAGS) $(GCOVFLAGS) $(SRC) $(SOURCES) -o gcov.out $(LIBS) 
	./gcov.out 
	lcov --capture --directory . --output-file coverage.info
	genhtml coverage.info --output-directory coverage_report
	open ./coverage_report/index.html

s21_matrix.a:
	gcc $(FLAGS) -c $(SOURCES)
	ar rcs s21_matrix.a *.o
	@rm *.o

clean:
	rm -rf *.o *.a test *.gcda *.gcno coverage.info coverage_report s21_matrix.info gcov.out report

valg: test
	valgrind --tool=memcheck --leak-check=yes --log-file="temp" ./test

