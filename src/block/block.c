#include "block/block.h"

#include <unistd.h>
#include <stdlib.h>
#include <valgrind/valgrind.h>
#include <stddef.h>
#include <stdint.h>

#include "heap.h"
#include "resize.h"
#include "coalesce.h"


// PRIVATE


/**
 * Set content of block to null
 * @param block Pointer to memory block
 */
static void set_null(heap_block_t *block) {
	size_t size = block->aligned_size;
	char *ptr = block->start;

	for (size_t i = 0; i < size; i++) {
		ptr[i] = '\0';
	}
}


static void *my_memcpy(void *dest, const void *src, size_t n) {
	for (size_t i = 0; i < n; i++)
		((unsigned char *)dest)[i] = ((unsigned char *)src)[i];
	return dest;
}


/**
 * Create a new memory block of a certain size;
 * this function calls sbrk and increases the heap.
 * @param heap Pointer to the heap
 * @param content_size Size of content data
 * @return Metadata of the created block
 */
static heap_block_t *create_block(heap_t *heap, size_t content_size) {
	// TODO: check if last block is free and can be merged

	if (content_size > SIZE_MAX - (ALIGNMENT - 1))
		return NULL;
	
	// Add padding if first block
	size_t padding = 0;
	if (!heap->first_block) {
		void *current = sbrk(0);
		if (current == (void *)-1) 
			return NULL;

		size_t remainder = (uintptr_t)current % ALIGNMENT;
		if (remainder != 0)
			padding = ALIGNMENT - remainder;
	}

	size_t metadata_size = ALIGNED_METADATA_SIZE;
	size_t aligned_content_size = ALIGN_UP(content_size);

	if (metadata_size > SIZE_MAX - padding ||
		aligned_content_size > SIZE_MAX - padding - metadata_size)
		return NULL;

	size_t total = padding + metadata_size + aligned_content_size;
	if (total > (size_t)INTPTR_MAX ||
		heap->size > (size_t)INTPTR_MAX - total)
		return NULL;

	void *start = sbrk((intptr_t)total);
	if (start == (void *)-1)
		return NULL;

	// Own
	heap_block_t *block = (heap_block_t *)((char *)start + padding);
	block->start = (char *)block + metadata_size;
	block->end = (char *)block->start + aligned_content_size;
	block->size = 0;
	block->aligned_size = aligned_content_size;
	block->state = BLOCK_FREE;
	block->list.next = NULL;
	block->list.prev = NULL;

	// Heap
	heap->end = block->end;
	heap->size += total;
	if (!heap->first_block)
		heap->first_block = block;
	else
		block->list.prev = &heap->last_block->list;
	heap->last_block = block;

	// Left neighbour
	if (block->list.prev)
		block->list.prev->next = &block->list;

	return block;
}


/**
 * Find first available block in heap or create new if none exist.
 * @param heap Pointer to the heap
 * @param size Size of requested block
 */
static heap_block_t *find_available_block(heap_t *heap, size_t size) {
	// better search algorithm
	heap_block_t *current = heap->first_block;

	if (!current)
		return create_block(heap, size);

	while (1) {
		// TODO: implement algorithm

		if (current->state == BLOCK_FREE && current->aligned_size >= size) {
			// split block up and only return for needed size
			return current;
		}

		if (!current->list.next)
			break;
		current = container_of(
			current->list.next,
			heap_block_t,
			list
		);
	}
	return create_block(heap, size);
}


// PUBLIC

void free_block(void *ptr) {
	// TODO: check return
	// TODO: maybe add memory poisoning
	VALGRIND_FREELIKE_BLOCK(ptr, 0);

	heap_block_t *block = (heap_block_t*)((char *)ptr - ALIGNED_METADATA_SIZE);
	heap_t *heap = get_heap();
	if (!heap)
		return ;

	if (block->state == BLOCK_FREE) {
		write(STDERR_FILENO, "Error: double free detected. Use valgrind to debug\n", 51);
    	abort();
	}

	block->size = 0;
	block->state = BLOCK_FREE;
	coalesce_block(heap, block);
}


void *request_block(size_t size, bool init_as_null) {
	
	heap_t *heap = get_heap();
	if (!heap)
		return NULL;

	heap_block_t *block = find_available_block(heap, size);
	if (!block)
		return NULL;

	if (init_as_null)
		set_null(block);

	block->size = size;
	block->state = BLOCK_ALLOCATED;

	void *ptr = block->start;

	VALGRIND_MALLOCLIKE_BLOCK(ptr, size, 0, 0);
	return ptr;
}


/**
 * Make sure ptr points to the start of an allocated block, if not this results in undefined behaviour (and will probably crash your program)
 */
void *resize_block(void *ptr, size_t size) {
	// TODO: null check and behaviour when ptr is not pointing to the start of the content
	heap_block_t *block = (heap_block_t*)((char *)ptr - ALIGNED_METADATA_SIZE);
	if (!block)
		return request_block(size, false);
	if (ptr && size == 0)
		free_block(ptr);
	

	heap_t *heap = get_heap();
	if (!heap)
		return NULL;
	
	// TODO: check if ptr is last block and you can increase heap only by added size
	if (can_resize(ptr, size)) {
		// in place resize
	}
	else {
		// new block
		heap_block_t *new_block = request_block(size, false);
		my_memcpy(new_block->start, new_block->start, new_block->size);
		free_block(block);
		return new_block;
	}
	return NULL;
}
