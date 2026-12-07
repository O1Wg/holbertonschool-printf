#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>
#include <stddef.h>
#include <unistd.h>

/**
 * typedef print_fn - a function that prints one argument
 *
 * Description: takes the argument list by pointer so that the caller's
 * copy advances too. Returns the characters printed, or -1 on error.
 */
typedef int (*print_fn)(va_list *);

/**
 * struct spec - pairs a conversion specifier with its print function
 * @c: the conversion specifier character
 * @f: the function that prints one argument for this specifier
 */
typedef struct spec
{
	char c;
	print_fn f;
} spec_t;

int _printf(const char *format, ...);
int print_spec(char c, va_list *ap);

print_fn get_print_func(char c);
int print_char(va_list *ap);
int print_string(va_list *ap);
int print_percent(va_list *ap);
int print_int(va_list *ap);
int print_binary(va_list *ap);
int print_unisgned(va_list *ap);
int print_octal(va_list *ap);
int print_hex(va_list *ap);
int print_hex_upper(va_list *ap);
int print_ base(unsigned int n, unsigned int base, const char *digits);

int _putchar(char c);
int write_all(const char *s, int len);
int _strlen(const char *s);
int has_lone_percent(const char *format);

#endif
