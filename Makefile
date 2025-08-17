CFLAGS=-Wall -Wextra
INCLUDES=-I/usr/include/python3.12/
LINKERFLAGS=-L/usr/local/lib -Wl,-rpath,/usr/local/lib/
LIBS=-lpython3.12 -lgsl -lgslcblas -lm

lorenz: lorenz.c
	gcc -o lorenz lorenz.c $(CFLAGS) $(INCLUDES) $(LINKERFLAGS) $(LIBS)

clean:
	rm lorenz