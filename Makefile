CFLAGS = -std=gnu89 -pedantic -Wall -Werror

test: split amble
	ruby split.rb < test.syx | diff test.txt -
	./split < test.syx | diff test.txt -
	rm -rf -- tmp
	mkdir tmp
	cd tmp && ../split -f < ../test.syx && sh -c 'cat N* O* | ../amble > out.syx' && cmp ../test.syx out.syx

clean:
	rm -f split