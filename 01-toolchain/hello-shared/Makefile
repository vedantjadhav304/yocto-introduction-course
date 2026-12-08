CC := $(CROSS_COMPILE)gcc

all: hello libmessage.so

message.o: message.c message.h
	$(CC) -fPIC -c message.c -o message.o

libmessage.so: message.o
	$(CC) -shared message.o -o libmessage.so

hello: main.c message.h libmessage.so
	$(CC) main.c -L. -lmessage -Wl,-rpath,'$$ORIGIN' -o hello

clean:
	rm -f hello libmessage.so message.o
