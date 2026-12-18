# makefile for Virtual Memeory Unit (MMU)
#
# usage: make mmu 

CC=gcc
CFLAGS=-Wall

SRCS = mmu.c phases.c
HDRS = mmu.h
TARGET = mmu

.PHONY: all clean mmu

all: mmu

mmu: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -rf *.o $(TARGET)
