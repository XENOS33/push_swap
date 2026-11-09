/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 21:04:37 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/09 01:35:15 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>
#include "push_swap.h"
// strchr pour comparer chaque caractere n est pas au desssus du min ou max;


// compter le nombre de flag et si il y a pas le compte c'est qu il y avait des flags 
int legit_flag(char *av) // if flag_existe == 0 & is it no existe == 1
{
	int		i;
	int		j;

	i = 0;
	j = 0;
	char *flags[6] = {"--simple", "--medium", "--complex", "--complex", "--adaptive", "--bench"};

	//verifier si c'est un flag avec les deux "--""
	i = 0;
	
	while (flags[i])
	{
		while (flags[i][j] == av[j])
		{
			if (av[j + 1] == '\0' && flags[i][j + 1] == '\0')
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

// veirifier si c est un chiffre 
int		is_num(char **av) // lui donner le pointer apres 
{
	int	i;
	int	j;

	j = 0;
	i = 0;
	while(av[i])
	{
		while (av[i][j])
		{
			if (av[i][j] < '0' || av[i][j] > '9')
				return (1);
			j++;
		}
		j = 0;
		i++;
	}
	return (0); // que des chiffres
}

void	strcopy(char **av, t_data *data)
{
	int	i;
	//unsigned long	max;

	//max = 0;
	i = 0;
	while (av[i])
	{
		data->a[i] = ft_atoi(av[i]);
		i++;
	}
}

// check qu il faut max 1 flags 

// checker que chaque nombre fasse pas plus 10 ou 11
int		parse_args(int ac, char **av, t_data *data) // return 0 ok et return 1 NOK
{
	//int		*a;
	int		i;
	int		count_malloc;
	int		count_flag;
	int		count_numbers;

	count_numbers = 0;
	i = 1;
	count_flag =  0;
	count_malloc = 0; // -1 pour l'executable
	// verifier le nombre minimum d arguments : l'executable / une liste / le flag 
	if (ac > 2)
	{
		// tant que l'argument est un flag on augmente le counter pour malloc
		while (av[i])
		{
			if (av[i][0] == '-' && av[i][1] == '-')
			{
				count_flag++;
				if (legit_flag(av[i]) == 1)
					return (1);
			}
			i++;
		}
		if (count_flag > 1)
			return (1);
		if(is_num(&av[count_flag + 1]) == 1) // verifie si les nombres en sont bien 
			return (1);
		i = 0;
		count_numbers = ac - 1 - count_flag;
		if (count_malloc + count_flag  == -1)
			return (1);
		data->size_a = count_numbers;
		data->a = malloc(sizeof(int) * count_numbers); // nombre d'argument - les flags
		if (!data->a)
			return(0);
		strcopy(&av[count_flag + 1], data);
	}
	return (0);
}