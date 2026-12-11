
#ifndef HEAP_H
 #define HEAP_H

	#include <sys/types.h>
	#include <stddef.h>
	#include <unistd.h>

	typedef enum block_state_e block_state_t;

	typedef struct heap_block_s heap_block_t;
	typedef struct heap_region_s heap_region_t;


	typedef struct heap_s {
		void *start;
		void *end;
		size_t size;
	}	heap_t;

	void *request_block(size_t size);

#endif
