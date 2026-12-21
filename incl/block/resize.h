#ifndef RESIZE_H
#define RESIZE_H

#include <stdbool.h>
#include <stddef.h>

typedef struct heap_s heap_t;
typedef struct heap_block_s heap_block_t;

bool can_resize(heap_block_t *block, size_t size);
void *in_place_resize(heap_t *heap, heap_block_t *block, size_t size);

#endif
