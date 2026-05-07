#include <stdio.h>

void bminor_print_integer(long long x) {
    printf("%lld", x);
}

void bminor_print_boolean(long long x) {
    printf("%s", x ? "true" : "false");
}

void bminor_print_char(long long x) {
    printf("%c", (char)x);
}

void bminor_print_string(char *s) {
    printf("%s", s);
}