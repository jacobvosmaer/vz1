CFLAGS = -std=gnu89 -pedantic -Wall -Werror

test: split amble
	ruby split.rb < test.syx | diff test.txt -
	./split -l < test.syx | diff test.txt -
	rm -rf -- tmp
	mkdir tmp
	cd tmp && ../split < ../test.syx
	sh -c 'cat tmp/T* tmp/O* | ./amble vc+op > tmp/out.syx'
	cmp test.syx tmp/out.syx

clean:
	rm -f split amble
