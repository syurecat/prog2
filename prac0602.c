#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include "console_utf8.h"

int min_array(const int a[], int len)
{
    int m = a[0];

    for (int i = 1; i < len; i++) {
        if (a[i] < m) {
            m = a[i];
        }
    }

    return m;
}

int main(void)
{
    console_use_utf8();

    int len;
    scanf("%d", &len);

    int *a = malloc(sizeof(int) * len);
    if (a == NULL) {
        return 1;
    }

    for (int i = 0; i < len; i++) {
        scanf("%d", &a[i]);
    }

    printf("%d\n", min_array(a, len));

    free(a);
    return 0;
}