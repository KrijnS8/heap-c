#include "heap.h"

#include <unistd.h>

#include "block.h"

// https://alphaknowledge.in/articles/buddy-system-memory-allocation-technique
// TODO: make second implementation using buddy system

// PRIVATE

typedef struct heap_s {
		void *start;
		void *end;
		size_t size;
		// TODO: add quick lookup for free blocks
		heap_block_t *blocks;
}	heap_t;

// TODO: null checks sbrk
// TODO: metadata and buddy system
static heap_t *heap_init() {
	// get program break location and initialise g_heap struct
	void *start = sbrk(sizeof(heap_t));
	void *end = sbrk(0);
	if (start == (void *)-1 || end == (void *)-1) {
		return NULL;
	}

	heap_t *heap = start;

	heap->start = end;
	heap->end = end;
	heap->size = 0;
	heap->blocks = NULL;

	return heap;
}

heap_t *get_heap() {
	static heap_t *heap = NULL;

	if (!heap) {
		heap = heap_init();
	}
	return heap;
}
