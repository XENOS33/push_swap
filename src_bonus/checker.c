/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jucourbe <jucourbe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:23:55 by jucourbe          #+#    #+#             */
/*   Updated: 2026/12/08 16:45:47 by jucourbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include "../inc/push_swap.h"

int	check_sorting(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->size_a - 1)
	{
		if (data->a[i] > data->a[i + 1])
			return (1);
		i++;
	}
	return (0);
}

int	apply_operation(char *line, t_data *data)
{
	int		i;
	char	*tableau[OP_COUNT];

	tableau[SA] = "sa";
	tableau[SB] = "sb";
	tableau[SS] = "ss";
	tableau[PA] = "pa";
	tableau[PB] = "pb";
	tableau[RA] = "ra";
	tableau[RB] = "rb";
	tableau[RR] = "rr";
	tableau[RRA] = "rra";
	tableau[RRB] = "rrb";
	tableau[RRR] = "rrr";
	i = 0;
	while (i < OP_COUNT)
	{
		if (ft_strncmp(tableau[i], line) == 0)
		{
			do_op_bonus(data, i);
			return (0);
		}
		i++;
	}
	return (1);
}

static void	ft_init(t_data *data)
{
	int	i;

	i = 0;
	data->a = NULL;
	data->b = 0;
	data->malloc_a = 0;
	data->size_a = 0;
	data->size_b = 0;
	while (i < OP_COUNT)
	{
		data->count[i] = 0;
		i++;
	}
}

int	applicate_algorythm(t_data *data, char *line)
{
	data->b = malloc(sizeof(int) * data->size_a);
	if (!data->b)
		return (0);
	line = get_next_line(0);
	while (line != NULL)
	{
		if (apply_operation(line, data) == 1)
		{
			write(2, "Error\n", 6);
			return (1);
		}
		free(line);
		line = get_next_line(0);
	}
	if (check_sorting(data) == 1 || data->size_b != 0)
	{
		write(1, "KO\n", 3);
		return (1);
	}
	else
		write(1, "OK\n", 3);
	return (0);
}

int	main(int argc, char **argv)
{
	char	*line;
	t_data	*data;

	line = NULL;
	if (argc < 2)
		return (0);
	data = malloc(sizeof(t_data));
	if (!data)
		return (0);
	ft_init(data);
	if (parser(&argv[1], data) == 1)
	{
		write(2, "Error\n", 6);
		free(data->a);
		free(data->b);
		free(data);
		return (1);
	}
	applicate_algorythm(data, line);
	free(data->a);
	free(data->b);
	free(data);
	free(line);
	return (0);
}
