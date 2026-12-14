#include <stdio.h>
#include <limits.h>
#include "console_utf8.h"

int main(void)
{
	console_use_utf8();
	printf("この処理系のchar型は%sです。\n",
								CHAR_MIN ? "符号付き型" : "符号無し型");
	return 0;
}
