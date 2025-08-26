CFLAGS = -std=gnu89 -pedantic -Wall
EXE = vzsplit vzjoin

all: $(EXE)

test: CFLAGS += -Werror
test: $(EXE)
	./vzsplit -l < test.syx | diff test.txt -
	rm -rf -- tmp
	mkdir tmp
	cd tmp && ../vzsplit < ../test.syx
	sh -c 'cat tmp/T* tmp/O* | ./vzjoin vc+op > tmp/out.syx'
	cmp test.syx tmp/out.syx

clean:
	rm -f -- $(EXE)
