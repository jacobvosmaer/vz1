CFLAGS = -std=gnu89 -pedantic -Wall
EXE = vzsplit vzjoin vzlist
OBJ = splitmain.o
PREFIX ?= /usr/local

all: $(EXE)
vzsplit: splitmain.o
vzlist: splitmain.o

install: all
	install $(EXE) $(PREFIX)/bin/

test: CFLAGS += -Werror
test: $(EXE)
	./vzlist test.syx | diff test.txt -
	rm -rf -- tmp
	mkdir tmp
	cd tmp && ../vzsplit ../test.syx
	sh -c './vzjoin vc+op 1 tmp/T* tmp/O* > tmp/out.syx'
	cmp test.syx tmp/out.syx

clean:
	rm -f -- $(EXE) $(OBJ)

