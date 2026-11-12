/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 21:04:37 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/12 17:47:52 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "push_swap.h"

int	check_double(int *a, int size)
{
	int	i;
	int	j;

	i = 0;
	while (i < size)
	{
		j = i + 1;
		while (j < size)
		{
			if (a[i] == a[j])
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

int        check_args(char **av)
{
    int    i;

    i = 0;
    while (av[i])
    {
        if (av[i][0] == '\0')
            return (1);
        i++;
    }
    return (0);
}

int	legit_flag(char *av, t_data *data)
{
	int		i;
	int		j;
	char	*flags[5];

	flags[0] = "--simple";
	flags[1] = "--medium";
	flags[2] = "--complex";
	flags[3] = "--adaptive";
	flags[4] = "--bench";
	i = 0;
	j = 0;
	while (i < 5)
	{
		while (flags[i][j] == av[j])
		{
			if (av[j] == '\0' && flags[i][j] == '\0')
			{
				if (i < 4)
				{
					data->max_flag += 1;
					data->flag = i;
				}
				if (i == 4)
					data->bench = 1;
				return (0);
			}
			j++;
		}
		j = 0;
		i++;
	}
	return (1);
}

int	is_num(char **av)
{
	int	i;
	int	j;

	j = 0;
	i = 0;
	while (av[i])
	{
		while (av[i][j])
		{
			while (av[i][j] == ' ')
                j++;
			if (av[i][j] == '-')
				j++;
			if (av[i][j] < '0' || av[i][j] > '9')
				return (1);
			j++;
		}
		j = 0;
		i++;
	}
	return (0);
}

void	strcopy(char **av, t_data *data)
{
	int	i;

	i = 0;
	while (av[i])
	{
		data->a[i] = ft_atoi(av[i]);
		i++;
	}
}

int	parse_args(int ac, char **av, t_data *data)
{
	int		i;
	int		count_flag;
	int		count_numbers;

	count_numbers = 0;
	i = 1;
	count_flag = 0;
	if (ac >= 2)
	{
		while (av[i])
		{
			if (av[i][0] == '-' && av[i][1] == '-')
			{
				count_flag++;
				if (legit_flag(av[i], data) == 1)
					return (1);
				if (data->max_flag > 1)
					return (1);
			}
			i++;
		}
		if (count_flag > 2)
			return (1);
		if (check_args(&av[i]) == 1)
            return (1);
		if (is_num(&av[count_flag + 1]) == 1)
			return (1);
		i = 0;
		count_numbers = ac - 1 - count_flag;
		if (count_numbers < 2)
			return (1);
		data->size_a = count_numbers;
		data->a = malloc(sizeof(int) * count_numbers);
		if (!data->a)
			return (1);
		strcopy(&av[count_flag + 1], data);
		if (check_double(data->a, data->size_a) == 1)
			return (1);
	}
	return (0);
}
