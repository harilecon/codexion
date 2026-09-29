int ft_strlen(char* s)
{
	int	i;

	i = 0;
	while(s[i])
		i++;
	return (i);
}


int	ft_strcmp(char* s1, char* s2)
{
	int	i;

	i = 0;
	if (s1 && !s2)
		return (s1[i]);
	else if (!s1 && s2)
		return (s2[i]);
	else if(!s1 && !s2)
		return 0;
	else if (s1 && s2)
	{
		while (s1[i] && s2[i] && s1[i] == s2[i])
			i++;
	}
	return s1[i] - s2[i];
}

int ft_isdigit(char *s)
{
	int i;

	i = 0;
	while (s[i])
	{
		if (s[i] < 48 || s[i] > 57)
			return 0;
		i++;
	}
	return 1;
}

int int_validator(char* s)
{
	if (
		ft_isdigit(s) && 
		(ft_strlen(s) <= 10) && 
		(ft_strcmp("2147483647", s) >= 0)
	)
		return 1;
	return -1;
}