#include <unistd.h>

#include "malloc.h"

// https://stackoverflow.com/questions/2726833/getting-the-start-address-of-the-current-processs-heap
// https://www.data-structures-in-practice.com/intrusive-linked-lists/
// https://mohitmishra786.github.io/exploring-os/src/day-18-memory-allocation-algorithms.html

// valgrind
// https://developers.redhat.com/articles/2022/03/23/use-valgrind-memcheck-custom-memory-manager#the_running_on_valgrind_macro


void putnbr(long n)
{
    char buffer[20];
    int i = 0;

    if (n < 0)
    {
        write(1, "-", 1);
        n = -n;
    }
    do
    {
        buffer[i++] = '0' + (n % 10);
        n /= 10;
    } while (n > 0);

    while (i > 0)
        write(1, &buffer[--i], 1);
}

int main() {

	int *i = heap_malloc(sizeof(int));
	if (!i) {
		write(STDERR_FILENO, "Error\n", 6);
	}

	*i = 5000;

	putnbr(*i);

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