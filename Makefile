CFLAGS = -std=gnu89 -pedantic -Wall
EXE = vzsplit vzjoin

all: $(EXE)

test: CFLAGS += -Werror
test: $(EXE)
	./vzsplit -l < test.syx | diff test.txt -
	rm -rf -- tmp
	mkdir tmp
	cd tmp && ../vzsplit < ../test.syx
	sh -c './vzjoin vc+op 1 tmp/T* tmp/O* > tmp/out.syx'
	cmp test.syx tmp/out.syx

clean:
	rm -f -- $(EXE)
