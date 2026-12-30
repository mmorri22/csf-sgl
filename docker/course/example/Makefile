# Computing in Spaceflight
#
# This is the Makefile for the environment check example. It has the same targets
# and compiler flags as the Power of Ten projects in the C programming course.

# bash is needed to load Cobra
SHELL := /bin/bash

# gcc is for the compiler for C
CC := gcc

# CFLAGS are the compiler flags for when we compile C code in this course
FLAGS := -O2 -g -Wall -Wextra -Wconversion -Wshadow -Werror
CFLAGS := -std=c2x $(FLAGS)

# CFLAGS_O0 is identical but unoptimized, so valgrind reports exact lines
CFLAGS_O0 := -std=c2x -O0 -g -Wall -Wextra -Wconversion -Wshadow -Werror

# The course installation of Cobra
COBRA_ENV := /escnfs/courses/fa26-cse-20133.01/public/cobra/cobra_env.sh

SRCS := main.c thermal.c
HDRS := thermal.h flight_assert.h

# Build and run
test: thermal
	./thermal

thermal: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) $(SRCS) -o thermal -lm

# Build the way a "release" would be built, with NDEBUG defined
release: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -DNDEBUG $(SRCS) -o thermal_release -lm
	./thermal_release

# GCC's static analyzer
analyze: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -fanalyzer -c $(SRCS)
	rm -f *.o

# AddressSanitizer and UndefinedBehaviorSanitizer
sanitize: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -fsanitize=address,undefined $(SRCS) -o thermal_san -lm
	./thermal_san

# valgrind
valgrind: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS_O0) $(SRCS) -o thermal_O0 -lm
	valgrind -q --leak-check=full --error-exitcode=9 ./thermal_O0

# Cobra's Power of Ten rule set, on every .c file
p10:
	source $(COBRA_ENV) && p10check *.c

# Executable Names
executable_names := thermal thermal_release thermal_san thermal_O0

# Make clean
clean:
	rm -rf *.o *.swp _P10_.txt $(executable_names)
