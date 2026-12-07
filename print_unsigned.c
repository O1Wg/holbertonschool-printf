#include "main.h"

/**
 * print_base - prints an unsigned number in a given base
 * @n: the number
 * @base: 8, 10 or 16
 * @digits: the digit characters, one for each value below the base
 *
 * Description: the digits are written into a small array from the end,
 * lowest digit first. Zero prints as a single 0.
 *
 * Return: the number of characters printed, or -1 on error
 */
int print_base(unsigned int n, unsigned int base, const char *digits)
{
	char buf[32];
	int i;

	i = 32;
	do {
		i--;
		buf[i] = digits[n % base];
		n /= base;
	} while (n != 0);
	return (write_all(buf + i, 32 - i));
}

/**
 * print_unsigned - prints the next argument as an unsigned decimal number
 * @ap: pointer to the argument list
 *
 * Return: the number of characters printed, or -1 on error
 */
int print_unsigned(va_list *ap)
{
	return (print_base(va_arg(*ap, unsigned int), 10, "0123456789"));
}

/**
 * print_octal - prints the next argument as an unsigned octal number
 * @ap: pointer to the argument list
 *
 * Return: the number of characters printed, or -1 on error
 */
int print_octal(va_list *ap)
{
	return (print_base(va_arg(*ap, unsigned int), 8, "01234567"));
}

/**
 * print_hex - prints the next argument as lowercase hexadecimal
 * @ap: pointer to the argument list
 *
 * Return: the number of characters printed, or -1 on error
 */
int print_hex(va_list *ap)
{
	return (print_base(va_arg(*ap, unsigned int), 16, "0123456789abcdef"));
}

/**
 * print_hex_upper - prints the next argument as uppercase hexadecimal
 * @ap: pointer to the argument list
 *
 * Return: the number of characters printed, or -1 on error
 */
int print_hex_upper(va_list *ap)
{
	return (print_base(va_arg(*ap, unsigned int), 16, "0123456789ABCDEF"));
}
