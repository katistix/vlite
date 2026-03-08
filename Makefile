all:
	gcc -O3 main.c vlite.c -o vlite -lm

test:
	gcc -O3 test.c vlite.c -o test_runner -lm
	./test_runner
	rm test_runner

clean:
	rm -f vlite test_runner
