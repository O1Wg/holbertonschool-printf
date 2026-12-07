#include "main.h"

/**
 * print_binary - prints the next argument as an unsigned binary number
 * @ap: pointer to the argument list
 *
 * Description: the bits are written into a small array from the end, one
 * at a time, lowest bit first. Zero prints as a single 0.
 *
 * Return: the number of characters printed, or -1 on error
 */
int print_binary(va_list *ap)
{
	char buf[32];
	unsigned int n;
	int i;

	n = va_arg(*ap, unsigned int);
	i = 32;
	do {
		i--;
		buf[i] = '0' + (n & 1);
		n >>= 1;
	} while (n != 0);
	return (write_all(buf + i, 32 - i));
}

