#include <unistd.h>
#include <string.h>

// https://stackoverflow.com/questions/2726833/getting-the-start-address-of-the-current-processs-heap
// https://www.data-structures-in-practice.com/intrusive-linked-lists/
// https://mohitmishra786.github.io/exploring-os/src/day-18-memory-allocation-algorithms.html

// valgrind
// https://developers.redhat.com/articles/2022/03/23/use-valgrind-memcheck-custom-memory-manager#the_running_on_valgrind_macro

#include "malloc.h"

// void putnbr(long n)
// {
//     char buffer[20];
//     int i = 0;

//     if (n < 0)
//     {
//         write(1, "-", 1);
//         n = -n;
//     }
//     do
//     {
//         buffer[i++] = '0' + (n % 10);
//         n /= 10;
//     } while (n > 0);

//     while (i > 0)
//         write(1, &buffer[--i], 1);
// }

// int main() {

// 	int *i = heap_malloc(sizeof(int));
// 	if (!i) {
// 		write(STDERR_FILENO, "Error\n", 6);
// 		return (1);
// 	}

// 	*i = 5000;

//     const char message[] = "Hello world!\n";
//     char *str = heap_malloc(sizeof(message));
//     if (!str) {
//         write(STDERR_FILENO, "Error\n", 6);
//         return (1);
//     }
//     memcpy(str, message, sizeof(message));
//     write(STDOUT_FILENO, str, sizeof(message) - 1);

//     const char message1[] = "World hello!\n";
//     char *str1 = heap_malloc(sizeof(message1));
//     if (!str1) {
//         write(STDERR_FILENO, "Error\n", 6);
//         return (1);
//     }
//     memcpy(str1, message1, sizeof(message1));
//     write(STDOUT_FILENO, str1, sizeof(message1) - 1);

// 	putnbr(*i);

//     heap_free(str1);
//     heap_free(str);
//     heap_free(i);


// 	return (0);
// }

#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define BLOCK_SIZE 32

static void assert_true(int condition, const char *message) {
    if (!condition) {
        write(STDERR_FILENO, message, strlen(message));
        write(STDERR_FILENO, "\n", 1);
        abort();
    }
}

int main(void) {
    printf("%d\n", _Alignof(max_align_t));

    // void *initial_break = sbrk(0);

    // // Allocate five consecutive blocks
    // void *a = heap_malloc(BLOCK_SIZE);
    // void *b = heap_malloc(BLOCK_SIZE);
    // void *c = heap_malloc(BLOCK_SIZE);
    // void *d = heap_malloc(BLOCK_SIZE);
    // void *e = heap_malloc(BLOCK_SIZE);

    // assert_true(a && b && c && d && e, "Allocation failed");

    // // Fill blocks with identifiable data
    // memset(a, 'A', BLOCK_SIZE);
    // memset(b, 'B', BLOCK_SIZE);
    // memset(c, 'C', BLOCK_SIZE);
    // memset(d, 'D', BLOCK_SIZE);
    // memset(e, 'E', BLOCK_SIZE);

    // // Test forward coalescing
    // heap_free(b);
    // heap_free(c);

    // // Test backward coalescing
    // heap_free(a);

    // // D and E must remain intact
    // assert_true(((char *)d)[0] == 'D', "Block D corrupted");
    // assert_true(((char *)e)[0] == 'E', "Block E corrupted");

    // // Allocate again: should reuse the merged A/B/C region
    // void *f = heap_malloc(BLOCK_SIZE * 3);

    // assert_true(f != NULL, "Allocation from coalesced region failed");

    // // Free the remaining blocks in a particular order
    // heap_free(f);
    // heap_free(e);
    // heap_free(d);

    // // All blocks should have been returned to the OS
    // assert_true(
    //     sbrk(0) == initial_break,
    //     "Heap did not return to initial break"
    // );

    // write(STDOUT_FILENO, "All tests passed!\n", 18);

    // return (0);
}
