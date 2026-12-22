#include "block/resize.h"

#include "heap.h"
#include "block/block.h"


static void *grow_heap_block() {
}


static void *grow_into_free_block() {
}


static bool split_off_free_block(heap_block_t *block, heap_block_t *next, size_t aligned_size) {
	size_t empty_space = (size_t)next - ((size_t)block->start + aligned_size);
	
	// no room for metadata? accept fragmentation
	if (empty_space < ALIGNED_METADATA_SIZE)
		return false;

	heap_block_t *empty_block = (char *)block->start + aligned_size;
	empty_block->aligned_size = empty_space - ALIGNED_METADATA_SIZE;
	empty_block->size = 0;
	empty_block->start = (char *)empty_block + ALIGNED_METADATA_SIZE;
	empty_block->end = (char *)empty_block->start + empty_block->aligned_size;
	empty_block->state = BLOCK_FREE;
	empty_block->list.next = block->list.next;
	empty_block->list.prev = &block->list;
	next->list.prev = &empty_block->list;
	block->list.next = &empty_block->list;
	
	return true;
}

static void *shrink_block(heap_t *heap, heap_block_t *block, size_t size) {
	size_t aligned_size = ALIGN_UP(size);

	block->size = size;

	// if aligned size is equal, no need to change anything but size so early return
	if (aligned_size == block->aligned_size)
		return block;

	// shrink heap when block is last block in heap
	if (!block->list.next) {
		if (shrink_heap(heap, block->aligned_size - aligned_size)) {
			block->end = (char *)block->start + aligned_size;
			block->aligned_size = aligned_size;
		}
		return block;
	}
	
	// block gets smaller but there might be a next block. if space inbetween in large enough for metadata create metadata, else keep in aligned size
	heap_block_t *next = container_of(block->list.next, heap_block_t, list);
	if (next->state == BLOCK_ALLOCATED) {
		if (!split_off_free_block(block, next, aligned_size))
			return block;
	}

	block->end = (char *)block->start + aligned_size;
	block->aligned_size = aligned_size;

	if (next->state == BLOCK_FREE) {
		heap_block_t *new = block->end;
		new->end = next->end;
		new->list.next = next->list.next;
		new->start = (char *)new + ALIGNED_METADATA_SIZE;
		new->aligned_size = new->end - new->start;
		new->size = 0;
		new->state = BLOCK_FREE;
		new->list.prev = &block->list;
		if (new->list.next)
			container_of(new->list.next, heap_block_t, list)->list.prev = &new->list;
		else
			heap->last_block = new;
		block->list.next = &new->list;
		return block;
	}

	return block;
}


/**
 * Resizes the block in place by either merging with following free block or requesting memory from the heap
 */
void *in_place_resize(heap_t *heap, heap_block_t *block, size_t size) {
	if (size == block->size)
		return block;
	if (size < block->size)
		return shrink_block(heap, block, size);
	if (!block->list.next)
		return grow_heap_block();
	
	heap_block_t *next = container_of(block->list.next, heap_block_t, list);
	if (next->state == BLOCK_FREE)
		return grow_into_free_block();
	
	return NULL;
}


bool can_resize(heap_block_t *block, size_t size) {
	size_t aligned_size = ALIGN_UP(size);

	if (aligned_size <= block->aligned_size)
		return true;
	if (!block->list.next)
		return true;

	heap_block_t *next = container_of(block->list.next, heap_block_t, list);

	if (next->state == BLOCK_FREE && (char *)block->start + aligned_size <= (char *)next->end)
		return true;
	return false;
}