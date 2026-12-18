
#ifndef MALLLOC_H
#define MALLOC_H

	#include <stddef.h>

	void *heap_malloc(size_t size);
	void *heap_calloc(size_t nmemb, size_t size);
	void *heap_realloc(void *ptr, size_t size);
	void heap_free(void *ptr);

#endif