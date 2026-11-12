/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_min_max_extraction.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 15:20:03 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/12 15:48:08 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_min(t_data *data)
{
	int	i;
	int	min;

	i = 1;
	min = 0;
	while (i < data->size_a)
	{
		if (data->a[i] < data->a[min])
			min = i;
		i++;
	}
	return (min);
}

static int	get_max(t_data *data)
{
	int	i;
	int	max;

	i = 1;
	max = 0;
	while (i < data->size_a)
	{
		if (data->a[i] > data->a[max])
			max = i;
		i++;
	}
	return (max);
}

static int  get_cost(t_data *data, int i)
{
	if (i <= data->size_a / 2)
		return (i);
	return (data->size_a - i);
}
static void to_top(t_data *data, int i)
{
	int n;	
	if (i <= data->size_a / 2)
	{
		n = i;
		while (n-- > 0)
			do_op(data, RA);
	}
	else
	{
		n = data->size_a - i;
		while (n-- > 0)
			do_op(data, RRA);
	}
}

void	simple_min_max_extraction(t_data *data)
{
	int	min;
	int	max;
	int	nb_max;

	if (data->size_a < 2)
		return ;
	data->b = malloc(sizeof(int) * data->size_a);
	if (!data->b)
		return ;
	data->size_b = 0;
	nb_max = 0;
	while (data->size_a > 3 && data->disorder > 0)
	{
		min = get_min(data);
		max = get_max(data);

		if (get_cost(data, min) <= get_cost(data, max))
		{
			to_top(data, min);
			do_op(data, PB);
			if (data->size_b > 1)
				do_op(data, RB); // min -> fond de B
		}
		else
		{
			to_top(data, max);
			do_op(data, PB); // max -> reste en haut de B
			nb_max++;
		}
		calc_disorder(data->a, data->size_a, data);
	}
	while (nb_max-- > 0)
	{
		do_op(data, PA);
		do_op(data, RA); // max -> fond de A
	}
	while (data->size_b > 0)
	{
		do_op(data, RRB); // min du fond de B -> haut de B
		do_op(data, PA);
	}
}
