all: 0-hello_world 1-define 2-preproc 3-max 4-sizeof 5-struct 6-2darray 7-malloc
	find -type f -executable -exec {} \;
	$(MAKE) clean

clean:
	rm -f 0-hello_world 1-define 2-preproc 3-max 4-sizeof 5-struct 6-2darray 7-malloc

3-max: 3-max.c
	$(CC) -DN=12 $^ -o $@

6-2darray: 6-2darray.c
	$(CC) -DN=2 -DM=3 $< -o $@

7-malloc: 7-malloc.c
	$(CC) -DN=2 -DM=3 $< -o $@
