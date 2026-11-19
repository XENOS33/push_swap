/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bubble_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 15:20:03 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/17 18:40:04 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_bubble_sort(t_data *data)
{
	int	i;

	data->b = malloc(sizeof(long) * data->size_a);
	if (!data->b)
		return ;
	data->size_b = 0;
	while (data->disorder > 0)
	{
		i = 0;
		while (i < data->size_a - 1)
		{
			if (data->a[0] > data->a[1])
				do_op(data, SA);
			do_op(data, RA);
			i++;
		}
		do_op(data, RA);
		ft_disorder(data->a, data->size_a, data);
	}
}
