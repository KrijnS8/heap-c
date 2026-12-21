#include "coalesce.h"

#include "heap.h"
#include "block.h"

/**
 * Remove the mast memory block from the heap if it is free.
 * @param heap Pointer to the heap
 * @retval 1 Block successfully removed
 * @retval 0 Block is not free
 * @retval -1 sbrk failed
 */
static int remove_last_block(heap_t *heap) {
	heap_block_t *block = heap->last_block;

	if (block->state != BLOCK_FREE)
		return 0;
	
	size_t size = ALIGNED_METADATA_SIZE + block->aligned_size;
	if (block == heap->first_block)
		size += (char *)heap->aligned_start - (char *)heap->start;

	intrusive_list_t *prev = block->list.prev;
	
	void *res = sbrk(-(intptr_t)size);
	if (res == (void *)-1)
		return -1;

	heap->size -= size;
	if (!prev) {
		heap->first_block = NULL;
		heap->last_block = NULL;
		heap->end = heap->start;
		return 1;
	}

	heap->last_block = container_of(
		prev,
		heap_block_t,
		list
	);
	heap->end = block;
	heap->last_block->list.next = NULL;
	return 1;
}


void coalesce_block(heap_t *heap, heap_block_t *block) {
	intrusive_list_t *next = block->list.next;
	intrusive_list_t *prev = block->list.prev;

	if (block->state != BLOCK_FREE)
		return ;

	while (next) {
		heap_block_t *next_block = container_of(next, heap_block_t, list);
		if (next_block->state != BLOCK_FREE)
			break;
		
		block->end = next_block->end;
		block->aligned_size += ALIGNED_METADATA_SIZE + next_block->aligned_size;
		block->list.next = next->next;
		if (block->list.next)
			block->list.next->prev = &block->list;
		next = block->list.next;
	}
	while (prev) {
		heap_block_t *prev_block = container_of(prev, heap_block_t, list);
		if (prev_block->state != BLOCK_FREE)
			break;

		prev_block->end = block->end;
		prev_block->aligned_size += ALIGNED_METADATA_SIZE + block->aligned_size;
		prev_block->list.next = block->list.next;
		if (prev_block->list.next)
			prev_block->list.next->prev = &prev_block->list;
		block = prev_block;
		prev = block->list.prev;
	}
	if (!next) {
		heap->last_block = block;
		remove_last_block(heap);
	}
}
