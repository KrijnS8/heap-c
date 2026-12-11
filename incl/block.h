#ifndef BLOCK_H
#define BLOCK_H

#include <stddef.h>

#include "list.h"

typedef enum block_state_e {
	FREE,
	ALLOCATED,
	SPLIT
} block_state_t;

typedef struct heap_block_s {
	// start and end will be of data after metadata(heap_block_t) stored directly after in memory
	// malloc for correct size here
	void *start;
	void *end;
	size_t size;
	block_state_t state;
	intrusive_list_t list;
} heap_block_t;

void update_block(heap_block_t *position, size_t size, block_state_t state);

void *request_block(size_t size);

#endif