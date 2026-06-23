apc.exe : main.o add.o apc.o div.o mul.o sub.o
	gcc -o apc.exe main.o add.o apc.o div.o mul.o sub.o
	
main.o : main.c
	gcc -c main.c
add.o : add.c
	gcc -c add.c
apc.o : apc.c
	gcc -c apc.c
div.o : div.c
	gcc -c div.c
mul.o : mul.c
	gcc -c mul.c
sub.o : sub.c
	gcc -c sub.c
clean:
	rm *.exe *.o
