#include "malloc.h"

#include "block.h"

void *heap_malloc(size_t size) {
	return request_block(size);
}
