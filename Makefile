CC = gcc
CFLAGS = -Wall

DBG_OBJS = main.o process.o registers.o memory.o breakpoint.o

all: target patcher tracer mini_dbg

target: target.c
	$(CC) $(CFLAGS) target.c -o target

patcher: patcher.c
	$(CC) $(CFLAGS) patcher.c -o patcher

tracer: tracer.c
	$(CC) $(CFLAGS) tracer.c -o tracer

mini_dbg: $(DBG_OBJS)
	$(CC) $(CFLAGS) $(DBG_OBJS) -o mini_dbg

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f target patcher tracer mini_dbg $(DBG_OBJS)