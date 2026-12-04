#include <unistd.h>
#include "main.h"

/**
 * _printf - produces output according to a format
 * @format: character string containing the format
 *
 * Return: number of characters printed (stub for now)
 */
int _printf(const char *format, ...)
{
	int i = 0;
	int count = 0;

	while (format[i] != '\0')
	{
		write(1, &format[i], 1);
		count = count + 1;
		i = i + 1;
	}
	return (count);
}
