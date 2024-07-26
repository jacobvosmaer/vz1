CFLAGS = -std=gnu89 -pedantic -Wall -Werror

test: split
	ruby split.rb < test.syx | diff test.txt -
	./split < test.syx | diff test.txt -

clean:
	rm -f split