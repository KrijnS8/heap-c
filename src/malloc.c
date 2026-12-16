#include "malloc.h"

#include "block.h"

void *heap_malloc(size_t size) {
	return request_block(size);
}

void heap_free(void *ptr) {
	free_block(ptr);
}