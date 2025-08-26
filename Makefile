CFLAGS = -std=gnu89 -pedantic -Wall
EXE = split amble

all: $(EXE)

test: CFLAGS += -Werror
test: $(EXE)
	./split -l < test.syx | diff test.txt -
	rm -rf -- tmp
	mkdir tmp
	cd tmp && ../split < ../test.syx
	sh -c 'cat tmp/T* tmp/O* | ./amble vc+op > tmp/out.syx'
	cmp test.syx tmp/out.syx

clean:
	rm -f -- $(EXE)
