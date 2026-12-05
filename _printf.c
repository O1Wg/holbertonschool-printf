#include "main.h"

/**
 * print_spec - prints one argument for the specifier after a '%'
 * @c: the character that follows the '%'
 * @ap: pointer to the argument list
 *
 * Description: an unknown specifier is passed through untouched, '%'
 * followed by @c, as the C library does.
 *
 * Return: the number of characters printed, or -1 on error
 */
int print_spec(char c, va_list *ap)
{
	print_fn f;
	char pair[2];

	f = get_print_func(c);
	if (f != NULL)
		return (f(ap));
	pair[0] = '%';
	pair[1] = c;
	return (write_all(pair, 2));
}

/**
 * _printf - produces output according to a format
 * @format: the format string; handles %c, %s and %%
 *
 * Description: writes to standard output. A NULL format, or a format that
 * ends in a lone '%', prints nothing and returns -1.
 *
 * Return: the number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list ap;
	const char *start;
	int count;
	int n;

	if (format == NULL || has_lone_percent(format))
		return (-1);
	count = 0;
	va_start(ap, format);
	while (*format != '\0')
	{
		if (*format != '%')
		{
			start = format;
			while (*format != '\0' && *format != '%')
				format++;
			n = write_all(start, format - start);
		}
		else
		{
			n = print_spec(format[1], &ap);
			format += 2;
		}
		if (n == -1)
		{
			va_end(ap);
			return (-1);
		}
		count += n;
	}
	va_end(ap);
	return (count);
}

