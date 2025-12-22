
COBJ = bin/main.o bin/io.o bin/main_loop.o bin/rng.o bin/subseq.o bin/upper_bound.o

bin/langcards: $(COBJ)
	$(CC) $(CFLAGS) -Isrc -static $^ -o $@

bin/%.o: src/%.c
	$(CC) $(CFLAGS) -Isrc $^ -c -o $@

.PHONY: clear
clear:
	rm -f bin/*
