/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parser_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 15:43:53 by clbranas          #+#    #+#             */
/*   Updated: 2026/12/10 17:12:34 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/push_swap.h"

int	check_double(int *a, int size_a)
{
	int	i;
	int	j;

	i = 0;
	if (!a)
		return (1);
	while (i < size_a)
	{
		j = i + 1;
		while (j < size_a)
		{
			if (a[i] == a[j])
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

int	is_num(char *tab)
{
	long	n;
	int		neg;
	int		i;

	i = 0;
	n = 0;
	neg = (tab[0] == '-');
	if (tab[0] == '-' || tab[0] == '+')
		i++;
	if (!tab[i])
		return (1);
	while (tab[i])
	{
		if (tab[i] < '0' || tab[i] > '9')
			return (1);
		n = n * 10 + (tab[i] - '0');
		if ((!neg && n > 2147483647) || (neg && (n * -1) < -2147483648))
			return (1);
		i++;
	}
	return (0);
}

int	check_empty(char *av)
{
	int	i;

	i = 0;
	while (av[i] == ' ')
		i++;
	return (av[i] == '\0');
}

int	legit_flag(char *av, t_data *data)
{
	int					i;
	int					j;
	static const char	*flags[6] = {"--simple", "--medium",
		"--complex", "--adaptive", "--total-count", "--bench"};

	i = 0;
	j = 0;
	while (i < 6)
	{
		while (flags[i][j] == av[j])
		{
			if (av[j] == '\0' && flags[i][j] == '\0')
			{
				if (i < 5)
					data->flag = i;
				else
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

int	fill_tab(char **tmp, char ***tab, t_data *data)
{
	int	i;
	int	j;

	j = 0;
	i = 0;
	if (!tmp || !tab)
		return (1);
	while ((*tab)[i] != NULL)
		i++;
	while (tmp[j] != NULL)
	{
		(*tab)[i] = tmp[j];
		if ((tmp[j][0] != '-') || (tmp[j][1] != '-'))
			data->malloc_a++;
		i++;
		j++;
	}
	free(tmp);
	(*tab)[i] = NULL;
	return (0);
}
