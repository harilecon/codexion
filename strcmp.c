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