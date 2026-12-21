# AI Reviewed My printf: One Comment Stood Out

*By Ahmed Alharbi. Originally published on [Medium](https://medium.com/@Ahmedwrote/ai-reviewed-my-printf-one-comment-stood-out-b083bd9febd1).*

![Header](https://miro.medium.com/v2/resize:fit:1100/format:webp/1*dHHXxL5NL0AEwPcjc0FZtw.png)

## Introduction

The Holberton bootcamp gave me a project where I wrote my own printf in C, called `_printf`. It supports `%c`, `%s`, `%%`, `%d`, `%i`, `%u`, `%o`, `%x`, `%X` and `%b`, using only `write` and the `va_*` macros. Honestly, it’s interesting making something from scratch to understand better how it works.

Basically, it reads the format string and writes normal text with `write`. When it finds a `%`, it looks up the right print function in a small table.

For this project I needed someone to review my code, so I gave it to Claude and checked if what it said was right. I didn’t change anything in the code, so it could review it as it is.

## Focus Area

I chose to focus on error handling and edge cases: stuff like a `NULL` format, a lone `%` at the end, unknown letters like `%r`, and extreme values like `INT_MIN`. This is where a homemade printf usually breaks.

## AI Prompt

```text
You are reviewing a C implementation of _printf written for a school project.
Constraints: gnu89 C (gcc -std=gnu89 -Wall -Werror -Wextra -pedantic), Betty
style (max 40 lines per function, max 5 functions per file). Allowed functions:
write, malloc, free, va_start, va_end, va_copy, va_arg.

Implemented specifiers: c, s, %, d, i, u, o, x, X, b

Review for:
1. Code structure and readability
2. Logical correctness
3. Memory safety and low-level concerns
4. Edge cases and undefined behavior
5. Efficiency and architectural decisions

Output format: one line per issue, ordered by severity:
[CRITICAL|MAJOR|MINOR] file:line - problem - why it matters
Lines are numbered on the left of each file. Cite those numbers.

Do not rewrite, optimize, or fix the code. Only review it.

The full codebase follows.
```

## Summary of AI Feedback

The AI found 0 critical, 3 major and 11 minor issues. It said my code matches the real printf on `INT_MIN`, `NULL` strings (I took that as a compliment), unknown specifiers and a lone `%`. Its main points: a duplicate table row, `%ld` not supported, partial output if `write` fails, repeated code and no buffer.

![The full review from Claude](https://miro.medium.com/v2/resize:fit:1100/format:webp/1*lMwyRc5C3QQ_vlS5RqD0pQ.png)
*The full review from Claude*

## Critical Evaluation

**Duplicate ‘x’ row (MAJOR):** the first row is always used. True, but not major. It changes nothing.

**Count can overflow (MAJOR):** needs over 2 GB of output. Maybe true. I couldn’t test it.

**`%ld` is printed as text:** I ran it, and it prints `%ld`. True, but it’s a missing feature, not a bug.

**`print_binary` repeats `print_base`:** `print_base(n, 2, "01")` does the same. True. Good catch.

**Remove the lone `%` check:** the real `printf("abc%")` prints nothing, and mine too. Wrong. Removing it would print `abc`.

![My _printf vs the real printf](https://miro.medium.com/v2/resize:fit:1050/1*Fd9UANgZkWt7JIoPLL0tUg.png)
*My `_printf` vs the real printf*

The comment that stood out was the last one. The AI said my `has_lone_percent` check is extra work and the main loop could do it instead. So I tested the real `printf("abc%")`: it prints nothing and returns -1, and mine does the same because of that check. If I removed it like the AI said, my `_printf` would print `abc` first and then return -1, which is different from the real one. The AI saw what the code does, but not why I wrote it.

![The check the AI wanted to remove](https://miro.medium.com/v2/resize:fit:1050/1*cXeTMUjRvx8yx5xDO4ESDA.png)
*The check the AI wanted to remove*

## Reflection on AI as a Reviewer

The AI was fast and mostly right. The problem with AI as a code reviewer is that it tells you what to change but doesn’t understand why you wrote something the way you did, and it can’t be compared to a professional or a mentor. AI can hallucinate, but in my review it didn’t: the line numbers were right and every claim I tested was true. Its mistakes were about judgment. It has these “what ifs” instead of thinking critically: 3 issues were called MAJOR but none of them changes what my program prints. It also missed things it should have mentioned, like the parts that were done right, such as passing the `va_list` by pointer and handling `INT_MIN` without overflow.

## Conclusion

AI is good for a first look at C code but not for the final answer. For anything about undefined behavior or how printf should behave, test it yourself, then ask the AI. The AI doesn’t think like you or know the purpose of why you did something unless you tell it why. Think first, ask second.
