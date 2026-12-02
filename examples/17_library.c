#include <errno.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static bool parse_coordinate(const char *text, double *coordinate)
{
    char *end;
    errno = 0;
    double value = strtod(text, &end);
    if (end == text || *end != '\0' || errno == ERANGE || !isfinite(value)) {
        return false;
    }
    *coordinate = value;
    return true;
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fputs("usage: distance X Y\n", stderr);
        return EXIT_FAILURE;
    }
    double x;
    double y;
    if (!parse_coordinate(argv[1], &x) || !parse_coordinate(argv[2], &y)) {
        fputs("coordinates must be finite numbers\n", stderr);
        return EXIT_FAILURE;
    }
    double distance = hypot(x, y);
    if (!isfinite(distance)) {
        fputs("distance is outside the supported range\n", stderr);
        return EXIT_FAILURE;
    }
    char display[64];
    int characters = snprintf(display, sizeof display, "distance=%.3f", distance);
    if (characters < 0 || (size_t)characters >= sizeof display) {
        fputs("distance does not fit the output format\n", stderr);
        return EXIT_FAILURE;
    }
    return puts(display) == EOF ? EXIT_FAILURE : EXIT_SUCCESS;
}
