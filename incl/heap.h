
#ifndef HEAP_H
 #define HEAP_H

	#include <unistd.h>

	typedef struct heap_block_s heap_block_t;

	typedef struct heap_s {
		void *start;
		void *end;
		size_t size;
		// TODO: add quick lookup for free blocks
		heap_block_t *blocks;
}	heap_t;

	heap_t *get_heap();

#endif
