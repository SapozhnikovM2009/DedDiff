#!/bin/bash
gcc Diff.c difflib.c oneginlib.c AddressStacklib.c Simplify.c differentiate.c -o test -Wall -Wextra -g -lm -fsanitize=leak,address