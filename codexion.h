/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/27 18:54:17 by tsitoand          #+#    #+#             */
/*   Updated: 2026/10/19 17:35:36 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>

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


typedef struct s_dongle
{
    pthread_mutex_t mutex;
    long            last_release_ms;
} 				t_dongle;



typedef struct
{
	int id;
	InputConfig *data;
}		data;
