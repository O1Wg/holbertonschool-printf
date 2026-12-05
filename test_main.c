#include <stdio.h>
#include "main.h"

int main(void)
{
    int n;

    n = _printf("Hello, world\n");
    printf("returned %d\n", n);
    return (0);
}
