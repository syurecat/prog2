#include <stdio.h>
#include "console_utf8.h"

int min2(int a, int b)
{
	if (a < b)
		return a;
	else
		return b;
}

int main(void)
{
	console_use_utf8();
	int n1, n2;
    scanf("%d", &n1);
	scanf("%d", &n2);

    printf("%d", min2(n1, n2));
}
