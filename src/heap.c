#include "heap.h"

#include <unistd.h>
#include <stdint.h>

#include "block/block.h"

// https://alphaknowledge.in/articles/buddy-system-memory-allocation-technique
// TODO: make second implementation using buddy system

// PRIVATE

// TODO: null checks sbrk
// TODO: metadata and buddy system
static heap_t *heap_init(heap_t *heap) {
	heap->start = sbrk(0);
	if (heap->start  == (void *)(-1))
		return NULL;

	heap->aligned_start = (void *)ALIGN_UP((uintptr_t)heap->start);
	heap->end = heap->start;
	heap->size = 0;
	heap->first_block = NULL;
	heap->last_block = NULL;

	return heap;
}


heap_t *get_heap() {
	static heap_t heap;

	if (!heap.start)
		return heap_init(&heap);
	return &heap;
}


void *increase_heap(heap_t *heap, size_t to_increase) {
	void *start = sbrk((intptr_t)to_increase);
	if (start == (void *)-1)
		return NULL;
		
	heap->end = (char *)heap->end + to_increase;
	heap->size += to_increase;
	
	return start;
}


bool shrink_heap(heap_t *heap, size_t to_shrink) {
    if (to_shrink > heap->size)
        return false;

	void *res = sbrk(-(intptr_t)to_shrink);
	if (res == (void *)-1)
		return false;
	
	heap->end = (char *)heap->end - to_shrink;
	heap->size -= to_shrink;

	return true;
}
