/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_data.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 15:33:20 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/09 15:34:09 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	show(t_data *d)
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

void	step(t_data *d, t_op op)
{
	printf("----------------------------\n");
	printf("Exec ");
	do_op(d, op);
	show(d);
}