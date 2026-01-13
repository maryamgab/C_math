CC=gcc
AR=ar
ARFLAGS=rcs
CFLAGS=-Wall -Werror -Wextra -std=c11 -g -o
LIBFLAGS=-lm -lcheck
GCOV_FLAGS=--coverage
NAME=s21_math

OS=$(shell uname -s)
ifeq ($(OS), Linux)
	LIBFLAGS+=-lsubunit
endif

.PHONY: all test s21_math.a rebuild clean gcov_report clang

all: s21_math.a test

rebuild: clean all

clean:
	rm -rf $(NAME) *.a *.o report

s21_math.a:
	$(CC) -c s21_math.c -o s21_math.o
	$(AR) $(ARFLAGS) $@ s21_math.o

test: s21_math.a
	$(CC) $(CFLAGS) $(NAME) check_s21_math.c s21_math.a $(LIBFLAGS)

gcov_report: s21_math.a
	$(CC) $(GCOV_FLAGS) $(CFLAGS) $(NAME) check_s21_math.c s21_math.a $(LIBFLAGS)
	./s21_math
	lcov -t "gcov_report" -o gcov_report.info -c -d .
	genhtml -o report gcov_report.info
	rm -rf *.g* *.info
	open ./report/index.html

clang:
	clang-format --style=Google -n *.c *.h
	clang-format --style=Google -i *.c *.h