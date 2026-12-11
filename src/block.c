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
	void *start = sbrk(sizeof(heap_block_t) + content_size);
	void *end = sbrk(0);

	heap_block_t *block = start;
	block->start = start + sizeof(heap_block_t);
	block->end = end;
	block->size = block->end - block->start;
	block->state = state;
	block->list.next = next;
	block->list.prev = prev;

	return block;
}

static heap_block_t *find_available_block(size_t size) {
	// search algorithm

	// while (position < end) {
	// 	heap_block_t *current = position;
	// 	// TODO: implement algorithm
	// 	if (current->state == FREE && current->size >= size) {
	// 		update_block(current, size, ALLOCATED);
	// 		return current;
	// 	}
	// 	position += sizeof(heap_block_t) + current->size;
	// }

	// heap_t heap = get_heap();

	// heap_block_t *block = 

	return create_block(size, ALLOCATED, NULL, NULL);
}

void *request_block(size_t size) {
	
	heap_block_t *block = find_available_block(size);

	void *ptr = (void *)(block + 1);

	VALGRIND_MALLOCLIKE_BLOCK(ptr, size, 0, 0);
	return ptr;
}
