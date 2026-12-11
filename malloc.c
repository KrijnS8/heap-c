#include "malloc.h"

#include <valgrind/valgrind.h>

#include "heap.h"

void *heap_malloc(size_t size) {
	return request_block(size);
}
