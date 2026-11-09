/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 22:08:49 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/09 01:31:49 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

static void	show(t_data *d)
{
	int	i;
	int	max;

	max = d->size_a;
	if (d->size_b > max)
		max = d->size_b;
	i = 0;
	while (i < max)
	{
		if (i < d->size_a)
			printf("%d", d->a[i]);
		else
			printf(" ");
		if (i < d->size_b)
			printf(" %d", d->b[i]);
		printf("\n");
		i++;
	}
	printf("_ _\na b\n");
}

static void	step(t_data *d, t_op op)
{
	printf("----------------------------\n");
	printf("Exec ");
	do_op(d, op);
	show(d);
}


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
	while (calc_disorder(data->a, data->size_a) > 0)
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