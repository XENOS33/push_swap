/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_selection_sort.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 15:20:03 by clbranas          #+#    #+#             */
/*   Updated: 2026/12/02 18:06:37 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_move_min(t_data *data, int pos)
{
	if (pos <= data->size_a / 2)
	{
		while (pos > 0)
		{
			do_op(data, RA);
			pos--;
		}
	}
	else
	{
		pos = data->size_a - pos;
		while (pos > 0)
		{
			do_op(data, RRA);
			pos--;
		}
	}
	do_op(data, PB);
}

void	ft_selection_sort(t_data *data)
{
	int	i;
	int	pos;
	int	min;

	data->b = malloc(sizeof(int) * data->size_a);
	if (!data->b)
		return ;
	data->size_b = 0;
	while (data->size_a >= 2)
	{
		min = data->a[0];
		i = 0;
		pos = 0;
		while (++i <= data->size_a - 1)
		{
			if (min > data->a[i])
			{
				min = data->a[i];
				pos = i;
			}
		}
		ft_move_min(data, pos);
	}
	while (data->size_b != 0)
		do_op(data, PA);
}
