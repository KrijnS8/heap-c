#include <unistd.h>
#include <string.h>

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
		return (1);
	}

	*i = 5000;

    const char message[] = "Hello world!\n";
    char *str = heap_malloc(sizeof(message));
    if (!str) {
        write(STDERR_FILENO, "Error\n", 6);
        return (1);
    }
    memcpy(str, message, sizeof(message));
    write(STDOUT_FILENO, str, sizeof(message) - 1);

    const char message1[] = "World hello!\n";
    char *str1 = heap_malloc(sizeof(message1));
    if (!str1) {
        write(STDERR_FILENO, "Error\n", 6);
        return (1);
    }
    memcpy(str1, message1, sizeof(message1));
    write(STDOUT_FILENO, str1, sizeof(message1) - 1);

	putnbr(*i);

	return (0);
}
