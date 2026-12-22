#ifndef BLOCK_H
#define BLOCK_H

#include <stddef.h>
#include <stdbool.h>

#include "list.h"

#define ALIGNED_METADATA_SIZE ALIGN_UP(sizeof(heap_block_t))

typedef enum block_state_e {
	BLOCK_FREE,
	BLOCK_ALLOCATED,
	BLOCK_SPLIT
} block_state_t;

/**
 * Metadata structure describing an individual memory block.
 * Stored directly before the block's content.
 * @param start Start address of the block's content
 * @param end End address of block's content (exclusive)
 * @param size Requested content size in bytes; zero when free
 * @param aligned_size Available content space in bytes (including alignment and fragmentation)
 * @param state Current state of the block [BLOCK_FREE, BLOCK_ALLOCATED]
 * @param list Intrusive list node linking this block to neighbouring blocks
 */
typedef struct heap_block_s {
	// start and end will be of data after metadata(heap_block_t) stored directly after in memory
	// malloc for correct size here
	void *start;
	void *end;
	size_t size;
	size_t aligned_size;
	block_state_t state;
	intrusive_list_t list;
} heap_block_t;

void *request_block(size_t size, bool init_as_null);
void free_block(void *ptr);

#endif