#include <stdio.h>
#include <string.h>
#include "main.h"

/* One signature fits both _printf and the C library's printf. */
typedef int (*pf_t)(const char *, ...);

/**
 * report - prints a return value, then flushes stdout
 * @r: the value a printf call returned
 *
 * Description: flush keeps our buffered output in order with the
 * unbuffered writes that _printf makes.
 */
static void report(int r)
{
	printf("[ret=%d]\n", r);
	fflush(stdout);
}

/**
 * run_basic - our own cases, edge cases first
 * @pf: _printf or printf
 */
static void run_basic(pf_t pf)
{
	report(pf("Let's try to printf a simple sentence.\n"));
	report(pf(""));
	report(pf("%c", 'H'));
	report(pf("%c%c%c\n", 'a', 'b', 'c'));
	report(pf("%c", 0));
	report(pf("[%s]\n", ""));
	report(pf("%s%s%s\n", "a", "bc", "def"));
	report(pf("%%\n"));
	report(pf("Hello %s, grade %c%%\n", "Ahmed", 'A'));
	report(pf("%y|\n"));
	report(pf("%!\n"));
	report(pf("%K\n"));
	report(pf("%%%y\n"));
	report(pf("A%"));
	report(pf("%"));
	report(pf("%%%"));
}

/**
 * run_grader - the cases the project checker lists, same strings
 * @pf: _printf or printf
 */
static void run_grader(pf_t pf)
{
	report(pf("Let's print a simple sentence.\n"));
	report(pf("%c", 'S'));
	report(pf("A char inside a sentence: %c. Did it work?\n", 'F'));
	report(pf("Let'see if the cast is correctly done: %c. Did it work?\n",
		48));
	report(pf("%s", "This sentence is retrieved from va_args!\n"));
	report(pf("Complete the sentence: You %s nothing, Jon Snow.\n", "know"));
	report(pf("Complete the sentence: You %s nothing, Jon Snow.\n",
		(char *)0));
	report(pf("%c%cth %s%s a%cg%s: Y%sou %s no%ching%s Snow.%c",
		'W', 'i', "some ", "more", 'r', "s", "", "know", 't',
		", Jon", '\n'));
	report(pf("%%"));
	report(pf("Should print a single percent sign: %%\n"));
	report(pf("%s%c%c%c%s%%%s%c", "Loading ", '.', '.', '.', " 99",
		" Please wait", '\n'));
	report(pf("css%ccs%scscscs", 'T', "Test"));
	report(pf("%c", '\0'));
}

/**
 * run_big - big strings, as a format and as a %s argument
 * @pf: _printf or printf
 */
static void run_big(pf_t pf)
{
	static char big[70000];
	static char mix[70000];
	int len;
	int i;

	len = 0;
	for (i = 0; len < 60000; i++)
		len += sprintf(big + len, "line %d: lorem ipsum dolor sit\n", i);
	len = 0;
	for (i = 0; len < 60000; i++)
		len += sprintf(mix + len, "50%%%% off %%y|%%!\n");
	report(pf(big));
	report(pf("man gcc:\n%s", big));
	report(pf(mix));
}

/**
 * main - prints every case through _printf, or through printf with "ref"
 * @ac: argument count
 * @av: argument vector
 *
 * Return: 0 on success, 1 if _printf(NULL) does not return -1
 */
int main(int ac, char **av)
{
	pf_t pf;

	pf = _printf;
	if (ac > 1 && strcmp(av[1], "ref") == 0)
		pf = printf;
	else if (_printf(NULL) != -1)
		return (1);
	run_basic(pf);
	run_grader(pf);
	run_big(pf);
	return (0);
}
