#include "main.h"

/**
 * write_all - writes @len bytes to standard output
 * @s: the bytes to write
 * @len: how many bytes to write
 *
 * Description: repeats write until every byte is out, because write may
 * accept fewer bytes than asked.
 *
 * Return: @len, or -1 if write fails
 */
int write_all(const char *s, int len)
{
	int done;
	int n;

	done = 0;
	while (done < len)
	{
		n = write(1, s + done, len - done);
		if (n <= 0)
			return (-1);
		done += n;
	}
	return (len);
}

/**
 * _putchar - writes one character to standard output
 * @c: the character
 *
 * Return: 1 on success, -1 on error
 */
int _putchar(char c)
{
	return (write_all(&c, 1));
}

/**
 * _strlen - counts the characters in a string
 * @s: the string
 *
 * Return: the length, not counting the terminating null byte
 */
int _strlen(const char *s)
{
	int len;

	len = 0;
	while (s[len] != '\0')
		len++;
	return (len);
}

/**
 * has_lone_percent - checks for a '%' with nothing after it
 * @format: the format string
 *
 * Description: walks the string a directive at a time, so the second
 * '%' of "%%" is never taken for a lone one.
 *
 * Return: 1 if the format ends in a lone '%', 0 otherwise
 */
int has_lone_percent(const char *format)
{
	while (*format != '\0')
	{
		if (*format == '%')
		{
			if (format[1] == '\0')
				return (1);
			format++;
		}
		format++;
	}
	return (0);
}
