/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/27 18:54:17 by tsitoand          #+#    #+#             */
/*   Updated: 2026/09/29 19:11:28 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_strcmp(char* s1, char* s2);
int ft_strlen(char* s);
int int_validator(char* s);

typedef struct 
{
	int		number_of_coders;
	int		time_to_burnout;
	int		time_to_compile;
	int		time_to_debug;
	int		time_to_refactor;
	int		number_of_compiles_required;
	int		dongle_cooldown;
	char*	scheduler;
}    InputConfig;
