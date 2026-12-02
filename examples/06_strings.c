#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool parse_int(const char *text, int *result)
{
    char *end;
    errno = 0;
    long value = strtol(text, &end, 10);
    if (end == text || errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return false;
    }
    while (isspace((unsigned char)*end)) {
        ++end;
    }
    if (*end != '\0') {
        return false;
    }
    *result = (int)value;
    return true;
}

int main(void)
{
    char line[128];
    if (fgets(line, sizeof line, stdin) == NULL) {
        fputs("expected an input line\n", stderr);
        return EXIT_FAILURE;
    }
    if (strchr(line, '\n') == NULL) {
        int next = getchar();
        if (next != '\n' && (next != EOF || ferror(stdin))) {
            while (next != '\n' && next != EOF) {
                next = getchar();
            }
            fputs("invalid or overlong input line\n", stderr);
            return EXIT_FAILURE;
        }
    }

    int value;
    if (!parse_int(line, &value)) {
        fputs("expected one decimal int\n", stderr);
        return EXIT_FAILURE;
    }
    printf("value=%d\n", value);
    return EXIT_SUCCESS;
}
