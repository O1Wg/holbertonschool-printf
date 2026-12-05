#include <limits.h>
#include "main.h"
#include "tests.h"

/**
 * run_int - cases for %d and %i
 * @pf: _printf or printf
 */
void run_int(pf_t pf)
{
	report(pf("%d", 0));
	report(pf("%i", 0));
	report(pf("%d\n", 1));
	report(pf("%d\n", -1));
	report(pf("%d %i\n", 42, -42));
	report(pf("Negative:[%d]\n", -762534));
	report(pf("Length:[%d, %i]\n", 39, 39));
	report(pf("%d\n", INT_MAX));
	report(pf("%i\n", INT_MAX));
	report(pf("%d\n", INT_MIN));
	report(pf("%i\n", INT_MIN));
	report(pf("%d%d%d\n", 1, 22, 333));
	report(pf("%d%%\n", 100));
	report(pf("%s is %d years and %c%i\n", "Ahmed", 20, 'x', 7));
	report(pf("%d%y\n", 5));
	report(pf("%d", 'A'));
	report(pf("%d\n", 1000000000));
	report(pf("%d\n", -1000000000));
}
