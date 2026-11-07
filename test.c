#include <stdio.h>
#include <stdlib.h>


int main(void)
{
	int *a;
	int *b;

	a = NULL;
	b = NULL;

	a = malloc(sizeof(int));
	*a = 42;
	b = a;

	printf("%d\n", *b);
	free(b);
	// free(a);

	return (0);
}