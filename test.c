#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codexion.h"


int main(void)
{
	char* s = "2146997890";
	// printf("%d\n", strlen("2147483647"));
	// printf("%d\n", ft_strlen("2147483647"));

	printf("%d\n", int_validator(s));

	return 0;
}