/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bubble_sort_alg.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 15:20:03 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/10 13:56:52 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	buble_sort(t_data *data)
{
	int	i;

	if (data->size_a < 2)
		return ;
	data->b = malloc(sizeof(int) * data->size_a);
	if (!data->b)
		return ;
	data->size_b = 0;
	i = 0;
	while (data->disorder > 0)
	{
		if (data->a[0] > data->a[1])
			do_op(data, SA);
		do_op(data, RA);
		i++;
		if (i == data->size_a - 1)
		{
			do_op(data, RA);
			i = 0;
		}
		calc_disorder(data->a, data->size_a, data);
	}
}
