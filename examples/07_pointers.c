#include <stdio.h>

static void swap(int *left, int *right)
{
    int saved = *left;
    *left = *right;
    *right = saved;
}

int main(void)
{
    int values[] = {10, 20, 30};
    int *first = values;
    const int *view = first;
    *first = 12;
    printf("observed=%d\n", *view);

    swap(first, first + 1);
    for (const int *item = values; item != values + 3; ++item) {
        printf("%d%s", *item, item + 1 == values + 3 ? "\n" : " ");
    }
    return 0;
}
