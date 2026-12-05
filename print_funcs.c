#include "main.h"

/**
 * print_char - prints the next argument as a character
 * @ap: pointer to the argument list
 *
 * Return: the number of characters printed, or -1 on error
 */
int print_char(va_list *ap)
{
	return (_putchar((char)va_arg(*ap, int)));
}

/**
 * print_string - prints the next argument as a string
 * @ap: pointer to the argument list
 *
 * Description: a NULL pointer prints "(null)", as the C library does.
 * The terminating null byte is not printed.
 *
 * Return: the number of characters printed, or -1 on error
 */
int print_string(va_list *ap)
{
	const char *s;

	s = va_arg(*ap, const char *);
	if (s == NULL)
		s = "(null)";
	return (write_all(s, _strlen(s)));
}

/**
 * print_percent - prints a '%'
 * @ap: pointer to the argument list; not used
 *
 * Return: the number of characters printed, or -1 on error
 */
int print_percent(va_list *ap)
{
	(void)ap;
	return (_putchar('%'));
}

/**
 * get_print_func - finds the print function for a specifier
 * @c: the conversion specifier character
 *
 * Return: the matching function, or NULL if @c is not supported
 */
print_fn get_print_func(char c)
{
	spec_t specs[] = {
		{'c', print_char},
		{'s', print_string},
		{'%', print_percent},
		{'\0', NULL}
	};
	int i;

	for (i = 0; specs[i].f != NULL; i++)
	{
		if (specs[i].c == c)
			return (specs[i].f);
	}
	return (NULL);
}
