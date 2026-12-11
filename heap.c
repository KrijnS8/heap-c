#include "heap.h"

#include <valgrind/valgrind.h>

#include "list.h"

// https://alphaknowledge.in/articles/buddy-system-memory-allocation-technique

// PRIVATE

typedef enum block_state_e {
	FREE,
	ALLOCATED,
	SPLIT
} block_state_t;

typedef struct heap_block_s {
	// malloc for correct size here
	void *start;
	void *end;
	size_t size;
	block_state_t state;
	intrusive_tree_t tree;
} heap_block_t;

typedef struct heap_region_s {
	void *start;
	void *end;
	size_t size;
	intrusive_list_t list;
} heap_region_t;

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

	heap->start = heap;
	heap->end = end;
	heap->size = sizeof(heap_t);

	VALGRIND_MALLOCLIKE_BLOCK(heap, heap->size, 0, 0);
	return heap;
}

static heap_t *get_heap() {
	static heap_t *heap = NULL;

	if (!heap) {
		heap = heap_init();
	}
	return heap;
}



// PUBLIC

void *request_block(size_t size) {
	heap_t *heap = get_heap();	
	if (!heap) {
		return NULL;
	}

	void *ptr = sbrk(size);
	heap->end = sbrk(0);
	if (ptr == (void *)-1 || heap->end == (void *)-1) {
		return NULL;
	}

	heap->size += size;

	VALGRIND_MALLOCLIKE_BLOCK(ptr, size, 0, 0);
	return ptr;
}
