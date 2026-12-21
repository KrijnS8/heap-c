#include "block/resize.h"

#include "heap.h"
#include "block/block.h"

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


/**
 * Resizes the block in place by either merging with following free block or requesting memory from the heap
 */
void *in_place_resize(heap_t *heap, heap_block_t *block, size_t size) {
	if (size == block->size)
		return block;
	if (size < block->size) {
		size_t aligned_size = ALIGN_UP(size);

		block->size = size;
		block->end = (char *)block->start + aligned_size;
		block->aligned_size = aligned_size;
		
		if (!block->list.next)
			return block;
		
		heap_block_t *next = container_of(block->list.next, heap_block_t, list);
		// block gets smaller but there might be a next block. if space inbetween in large enough for metadata create metadata, else keep in aligned size
		if (next && next->state == BLOCK_FREE) {
			heap_block_t *new = block->end;
			new->end = next->end;
			new->start = (char *)new + ALIGNED_METADATA_SIZE;
			new->aligned_size = new->end - new->start;
			new->size = new->aligned_size;
			new->state = BLOCK_FREE;
			new->list.prev = &block->list;
			new->list.next = next->list.next;	
			if (next->list.next)
				container_of(next->list.next, heap_block_t, list)->list.prev = &new->list;
			block->list.next = &new->list;
		}
	}
}
