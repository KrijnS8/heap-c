#ifndef COALESCE_H
#define COALESCE_H

typedef struct heap_s heap_t;
typedef struct heap_block_s heap_block_t;

/**
 * Merge freed block with neighbouring free blocks; this function might remove the block pointed to by block.
 * @param heap Pointer to the heap
 * @param block Memory block to coalesce; must be BLOCK_FREE
 */
void coalesce_block(heap_t *heap, heap_block_t *block);

#endif
