/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 19:55:22 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/19 15:4501 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/push_swap.h"

static int	handle_arg(char *arg, char ***tab, t_data *data)
{
	char	**tmp;
	int		ret;

	if (arg[0] == '-' && arg[1] == '-')
	{
		ret = legit_flag(arg, data);
		return (ret);
	}
	if (check_empty(arg) == 1)
		return (1);
	tmp = ft_split(arg, ' ');
	if (!tmp)
		return (1);
	ret = fill_tab(tmp, tab, data);
	return (ret);
}

static int	legit_split(t_data *data, char **av, char ***tab)
{
	int	i;

	i = 0;
	while (av[i])
	{
		if (handle_arg(av[i], tab, data) == 1)
			return (1);
		i++;
	}
	return (0);
}

static int	fill_a(char **tab, t_data *data)
{
	int	i;

	data->size_a = data->malloc_a;
	data->a = malloc (sizeof(int) * data->malloc_a);
	if (!data->a)
		return (1);
	i = 0;
	while (tab[i])
	{
		if (is_num(tab[i]) == 1)
			return (1);
		data->a[i] = ft_atoi(tab[i]);
		i++;
	}
	return (0);
}

void	free_tab(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

int	parser(char **av, t_data *data)
{
	int		ret;
	char	**tab;

	tab = malloc(sizeof(char *) * (count_caractere_argument(av) + 1));
	if (!tab)
		return (1);
	tab[0] = NULL;
	ret = legit_split(data, av, &tab);
	if (ret == 0)
		ret = fill_a(tab, data);
	free_tab(tab);
	if (ret == 1)
		return (1);
	ret = check_double(data->a, data->size_a);
	return (ret);
}
