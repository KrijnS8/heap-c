
#ifndef MALLLOC_H
#define MALLOC_H

	#include <stddef.h>
	#include "heap.h"

	void *heap_malloc(size_t size);
	void heap_free(void *ptr);

#endif