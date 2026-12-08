bit_tests: unit_tests.c unit_tests.h bits.c bits.h
	gcc -Wall -Wextra -g unit_tests.c bits.c -o bit_tests

test: bit_tests
	./bit_tests

clean:
	rm -f bit_tests
