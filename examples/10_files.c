#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fputs("usage: count-file PATH\n", stderr);
        return EXIT_FAILURE;
    }
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        perror(argv[1]);
        return EXIT_FAILURE;
    }
    uintmax_t bytes = 0;
    uintmax_t newlines = 0;
    int character;
    while ((character = fgetc(file)) != EOF) {
        if (bytes == UINTMAX_MAX) {
            fclose(file);
            fputs("file size exceeds counter range\n", stderr);
            return EXIT_FAILURE;
        }
        ++bytes;
        if (character == '\n') {
            ++newlines;
        }
    }
    int read_failed = ferror(file);
    int close_failed = fclose(file);
    if (read_failed || close_failed) {
        fputs("could not read file completely\n", stderr);
        return EXIT_FAILURE;
    }
    printf("bytes=%" PRIuMAX " newlines=%" PRIuMAX "\n", bytes, newlines);
    return EXIT_SUCCESS;
}
