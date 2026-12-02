#include <stddef.h>
#include <stdio.h>

enum { COLUMNS = 3 };

static void print_row_sums(size_t rows, const int matrix[][COLUMNS])
{
    for (size_t row = 0; row < rows; ++row) {
        int sum = 0;
        for (size_t column = 0; column < COLUMNS; ++column) {
            sum += matrix[row][column];
        }
        printf("row %zu: %d\n", row, sum);
    }
}

int main(void)
{
    const int matrix[][COLUMNS] = {{1, 2, 3}, {4, 5, 6}};
    print_row_sums(sizeof matrix / sizeof matrix[0], matrix);
    return 0;
}
