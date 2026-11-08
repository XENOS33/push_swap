/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 22:08:49 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/08 23:42:56 by clbranas         ###   ########.fr       */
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

int	main(int ac, char **av)
{
	int		a_arr[12] = {2, 1, 3, 6, 5, 8};
	int		b_arr[12] = {0};
	t_data	d = {0};

	if (ac < 2)
	{
		printf("To few argument");
		return(0);
	}
	setbuf(stdout, NULL);
	d.a = a_arr;
	d.b = b_arr;
	d.size_a = 6;
	d.size_b = 6;
	printf("Init a and b:\n");
	show(&d);
	step(&d, SA);
	step(&d, SB);
	step(&d, SS);
	step(&d, PA);
	step(&d, PB);
	step(&d, RA);
	step(&d, RB);
	step(&d, RR);
	step(&d, RRA);
	step(&d, RRB);
	step(&d, RRR);
	return (0);
}

// A B
// 2 3
// 1 1
// 3 5
// 6 8
// 5 6
// 8 2