#ifndef TESTS_H
#define TESTS_H

/**
 * typedef pf_t - one signature that fits both _printf and printf
 */
typedef int (*pf_t)(const char *, ...);

void report(int r);
void run_int(pf_t pf);

#endif
