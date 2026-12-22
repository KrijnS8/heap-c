
#ifndef HEAP_H
 #define HEAP_H

#include <unistd.h>
#include <stdbool.h>

#define ALIGNMENT _Alignof(max_align_t)
#define ALIGN_UP(size)\
		 (((size) + ALIGNMENT - 1) & ~(ALIGNMENT - 1))

typedef struct heap_block_s heap_block_t;

/**
 * Metadata structure describing the heap managed by the allocator.
 * @param start Original program break before heap initialization (unaligned)
 * @param end Current end address of the heap
 * @param size Total size of the heap, including alignment padding and block metadata
 * @param first_block Pointer to the first block; its address is aligned and may difffer from start
 * @param last_block Pointer to the last block
 */
typedef struct heap_s {
	void *start;
	void *end;
	void *aligned_start;
	size_t size;
	heap_block_t *first_block;
	heap_block_t *last_block;
	// TODO: add quick lookup for free blocks
}	heap_t;

heap_t *get_heap();
void *increase_heap(heap_t *heap, size_t to_increase);
bool shrink_heap(heap_t *heap, size_t to_shrink);

#endif
