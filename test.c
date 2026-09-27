#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codexion.h"

int main(void)
{
	char* s = "18446744073709551616";
	if (int_validator(s) > 0)
	{
		printf("%d\n", atoi(s));
	}
	else
	{
		printf("error\n");
	}
	return 0;
}