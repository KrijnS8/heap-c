#include <unistd.h>
#include <sys/mman.h>

// https://stackoverflow.com/questions/2726833/getting-the-start-address-of-the-current-processs-heap
// https://www.data-structures-in-practice.com/intrusive-linked-lists/
// https://mohitmishra786.github.io/exploring-os/src/day-18-memory-allocation-algorithms.html


typedef struct heap_s {
	void *start;
	void *end;
	size_t size;
}	heap_t;

heap_t *heap_init() {
	// get program break location and initialise heap struct
	void *start = sbrk(sizeof(heap_t));
	void *end = sbrk(0);

	heap_t *heap = start;

	heap->start = start;
	heap->end = end;
	heap->size += sizeof(heap_t);

	return heap;
}

int main() {
	heap_t *heap = init();

	int len = snprintf(heap, sizeof(heap), "%zu\n", sizeof(heap_t));
	write(STDOUT_FILENO, heap, len);

	return (0);
}

// write(STDOUT_FILENO, "START!\n", 7);
// void *ptr = (void *)syscall(
// 	SYS_mmap,
// 	NULL,
// 	4096,
//     PROT_READ | PROT_WRITE,
//     MAP_PRIVATE | MAP_ANONYMOUS,
//     -1, 0
// );
// if (ptr == MAP_FAILED) {
// 	write(STDERR_FILENO, "Error!\n", 7);
// 	return(1);
// }

// if (syscall(SYS_munmap, ptr, 4096) == -1) {
// 	write(STDERR_FILENO, "Error!\n", 7);
// 	return(1);
// }