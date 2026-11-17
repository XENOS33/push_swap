/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrburns <mrburns@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 19:55:22 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/17 20:34:17 by mrburns          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] || s2[i])
	{
		if (s1[i] != s2[i])
			return (0);
		i++;
	}
	return (1);
}

int	check_double(char **a)
{
	int	i;
	int	j;

	i = 0;
	if (!a)
		return (1);
	while (a[i])
	{
		j = i + 1;
		while (a[j])
		{
			if (ft_strcmp(a[i], a[j]))
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

size_t	count_caractere_argument(char **av)
{
	int		i;
	int		j;
	size_t	count;

	count = 0;
	j = 0;
	i = 0;
	while (av[i])
	{
		while (av[i][j])
			{
				j++;
				count++;
			}
		j = 0;
		i++;
	}
	return (count);
}

int	file_tab(char **tmp, char ***tab, t_data *data)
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
        data->malloc_a++;
		i++;
		j++;
	}
	free(tmp);
	(*tab)[i] = NULL;
	return (0);
}

int	is_num(char *tab)
{
	int	i;

	i = 0;
	while (tab[i])
	{
		if (tab[i] == '-' || tab[i] == '+')
			i++;
		if (tab[i] == ' ')
			return (1);
		if (tab[i] < '0' || tab[i] > '9')
			return (1);
		i++;
	}
	return (0);
}

int	legit_flag(char *av, t_data *data)
{
	int		i;
	int		j;
	char	*flags[5] = {"--simple", "--medium", "--complex", "--adaptive", "--bench"};

	i = 0;
	j = 0;
	while (i < 5)
	{
		while (flags[i][j] == av[j])
		{
			if (av[j] == '\0' && flags[i][j] == '\0')
			{
                if (i < 4)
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

int	check_empty(char *av)
{
	int	i;

	i = 0;
	while (av[i] == ' ')
	{
		i++;
		if (av[i] == '\0')
			return (1);
	}
	return (0);
}

int	parser(char **av, t_data *data)
{
	int i;
	char **tab;
	char **tmp;

    i = 0;
	tab = malloc(sizeof(char *) * (count_caractere_argument(av) + 1));
	tab[i] = NULL;
	if (!tab)
		return (1);
	while (av[i])
	{
		if (check_empty(av[i]) == 1)
			return (1);
		tmp = ft_split(av[i], ' ');
		file_tab(tmp, &tab, data);
		i++;
	}
	if (check_double(tab) == 1)
		return (1);
	i = 0;
	while (tab[i])
	{
		if (tab[i][0] == '-' && tab[i][1] == '-')
		{
			if (legit_flag(tab[i], data) == 1)
				return (1);
		}
		else {
			if (is_num(tab[i]) == 1)
				return (1);
		}
		i++;
	}
    data->size_a = data->malloc_a;
    data->a = malloc(sizeof(int) * data->malloc_a);
    i = 0;
    while (tab[i])
    {
        data->a[i] = ft_atoi(tab[i]);
        //printf("%d\n", data->a[i]);
        i++;
    }
	return (0);
}
