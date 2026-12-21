#include "malloc.h"

#include <stdint.h>

#include "block/block.h"

void *heap_malloc(size_t size) {
	return request_block(size, false);
}

void *heap_calloc(size_t nmemb, size_t size) {
	if (nmemb == 0 || size == 0)
		return NULL;
	if (size > SIZE_MAX / nmemb)
		return NULL;
	return request_block(nmemb * size, true);
}

void *heap_realloc(void *ptr, size_t size) {
	
}

void heap_free(void *ptr) {
	free_block(ptr);
}
