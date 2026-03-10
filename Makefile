# File: Standard Makefile for CSC415
#
# Description - This make file should be used for all your projects
# It should be modified as needed for each homework
#
# ROOTNAME should be set you your lastname_firstname_HW.  Except for
# and group projects, this will not change throughout the semester
#
# HW should be set to the assignment number (i.e. 1, 2, 3, etc.)
#
# FOPTION can be set to blank (nothing) or to any thing starting with an 
# underscore (_).  This is the suffix of your file name.
#
# With these three options above set your filename for your homework
# assignment will look like:  bierman_robert_HW1_main.c 
#
# RUNOPTIONS can be set to default values you want passed into the program
# this can also be overridden on the command line
#
# OBJ - You can append to this line for additional files necessary for
# your program, but only when you have multiple files.  Follow the convention
# but hard code the suffix as needed.
#
# To Use the Makefile - Edit as above
# then from the command line run:  make
# That command will build your program, and the program will be named the same
# as your main c file without an extension.
#
# You can then execute from the command line: make run
# This will actually run your program
#
# Using the command: make clean
# will delete the executable and any object files in your directory.
#

FIRSTNAME=Nicholas
LASTNAME=Blackson

# ROOTNAME=$(LASTNAME)_$(FIRSTNAME)_HW
ROOTNAME=assignment
HW=1
FOPTION=_main
RUNOPTIONS="Prompt> "

# Compiler
CC=gcc
CFLAGS= -g -I.

# Libraries
LIBS_PIGPIO = -lpthread -lpigpio
LIBS_DIRECT = -lpthread

DEPS = 

# Source, object, and executable files
SRCS = assignment1pigpio.c assignment1b.c
OBJ  = $(SRCS:.c=.o)
EXECS = assignment1pigpio assignment1b

# Default target
all: $(EXECS)

# PiGPIO version
assignment1pigpio: assignment1pigpio.o
	$(CC) -o $@ $^ $(CFLAGS) $(LIBS_PIGPIO)

# Direct register access version
assignment1b: assignment1b.o
	$(CC) -o $@ $^ $(CFLAGS) $(LIBS_DIRECT)

# Compile C to object
%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

# Clean build artifacts
clean:
	rm -f *.o $(EXECS)

# Run targets
runp: assignment1pigpio
	sudo ./assignment1pigpio

runb: assignment1b
	sudo ./assignment1b
#NOTE: this must run with sudo for direct register access
#	sudo ./assignment1b

# Valgrind targets
vrunpigpio: assignment1pigpio
	valgrind ./assignment1pigpio

vrunb: assignment1b
	valgrind ./assignment1b