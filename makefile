RAYLIB := raylib-5.5_linux_amd64
CC := gcc
CFLAGS := -Wall -Wextra

bop: bop.c
	$(CC) $(CFLAGS) -I$(RAYLIB)/include -o bop bop.c -L$(RAYLIB)/lib -l:libraylib.a -lm
