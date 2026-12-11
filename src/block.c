#include "block.h"

#include <unistd.h>
#include <valgrind/valgrind.h>

#include "heap.h"

/**
 * Enlarge heap and create a new block of a certain size
 * @param content_size size of content data
 * @param state initialial block state
 * @param next next block in memory
 * @param prev previous block in memory
 * @return the created block
 */
static heap_block_t *create_block(
	size_t content_size,
	block_state_t state,
	intrusive_list_t *next,
	intrusive_list_t *prev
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
	block->list.next = next;
	block->list.prev = prev;

	// Left neighbour
	if (block->list.prev)
		block->list.prev->next = &block->list; 

	// Heap
	heap_t *heap = get_heap();
	heap->end = end;
	if (!heap->blocks)
		heap->blocks = block;

	return block;
}

static heap_block_t *find_available_block(size_t size) {
	// search algorithm

	heap_t *heap = get_heap();

	heap_block_t *current = heap->blocks;

	if (!current)
		return create_block(size, ALLOCATED, NULL, NULL);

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
	return create_block(size, ALLOCATED, NULL, &current->list);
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
