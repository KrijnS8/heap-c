#include "block.h"

#include <unistd.h>
#include <valgrind/valgrind.h>

#include "heap.h"

/**
 * Finds the uppermost memory block on the heap; assumes blocks is not NULL
 */
static heap_block_t *upper_block() {
	intrusive_list_t *current = &get_heap()->blocks->list;

	while (current->next) {
		current = current->next;
	}
	return container_of(current, heap_block_t, list);
}

/**
 * Create a new memory block of a certain size;
 * this function calls sbrk and increases the heap
 * @param content_size size of content data
 * @param state initialial block state
 * @return the created block
 */
static heap_block_t *create_block(
	size_t content_size,
	block_state_t state
) {
	// TODO: fix alignment issues
	void *start = sbrk(sizeof(heap_block_t) + content_size);
	void *end = sbrk(0);
	if (start == (void *)-1 || end == (void *)-1) {
		return NULL;
	}

	// Own
	heap_block_t *block = start;
	block->start = (char *)start + sizeof(heap_block_t);
	block->end = end;
	block->size = (char *)block->end - (char *)block->start;
	block->state = state;
	block->list.next = NULL;
	block->list.prev = NULL;

	// Heap
	heap_t *heap = get_heap();
	heap->end = end;
	if (!heap->blocks)
		heap->blocks = block;
	else
		block->list.prev = &upper_block()->list;

	// Left neighbour
	if (block->list.prev)
		block->list.prev->next = &block->list; 

	

	return block;
}

static heap_block_t *find_available_block(size_t size) {
	// search algorithm

	heap_t *heap = get_heap();

	heap_block_t *current = heap->blocks;

	if (!current)
		return create_block(size, ALLOCATED);

	while (current->end <= heap->end) {
		// TODO: implement algorithm

		if (current->state == FREE && current->size >= size) {
			return current;
		}

		if (!current->list.next)
			break ;
		current = container_of(
			current->list.next,
			heap_block_t,
			list
		);
	}
	return create_block(size, ALLOCATED);
}

void *request_block(size_t size) {
	
	heap_block_t *block = find_available_block(size);
	if (!block)
		return NULL;

	block->state = ALLOCATED;

	void *ptr = (void *)(block + 1);

	VALGRIND_MALLOCLIKE_BLOCK(ptr, size, 0, 0);
	return ptr;
}
