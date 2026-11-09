/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bubble_sort_alg.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 15:20:03 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/09 17:05:20 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	buble_sort(t_data *data)
{
	int	i;
	int	ope;

	if (data->size_a < 2)
		return ;
	data->b = malloc(sizeof(int) * data->size_a);
	if (!data->b)
		return ;
	data->size_b = 0;
	i = 0;
	ope = 0;
	setbuf(stdout, NULL);
	printf("Init a and b:\n");
	show(data);
	while (calc_disorder(data->a, data->size_a, data) > 0)
	{
		if (data->a[0] > data->a[1])
		{
			step(data, SA);
			ope++;
		}
		step(data, RA);
		ope++;
		i++;
		if (i == data->size_a - 1)
		{
			step(data, RA);
			ope++;
			i = 0;
		}
	}
	printf("%d operations\n", ope);
	free(data->b);
}