/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 22:08:49 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/09 00:29:40 by clbranas         ###   ########.fr       */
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

int	main(void)
{
	int		a_arr[15] = {8, 3, 14, 1, 11, 6, 15, 4, 9, 2, 13, 5, 10, 7, 12};
	int		b_arr[6] = {0};
	int i = 0;
	int ope = 0;
	t_data	d = {0};

	setbuf(stdout, NULL);
	d.a = a_arr;
	d.b = b_arr;
	d.size_a = 15;
	d.size_b = 0;
	printf("Init a and b:\n");
	show(&d);
	while (calc_disorder(d.a, d.size_a) > 0) // Tri a bulle test. 
	{
		if (d.a[0] > d.a[1]) // Si la premiere valeur de la stack est superieur a la deuxieme valeur de la stack
		{
			step(&d, SA); // Swap
			ope++;		  // Incrementation du compteur d'operation
		}
		step(&d, RA); // On remonte de 1 tout les elements de la stack. (le Premier element de la stack passe en dernier)
		ope++; // Incrementation du compteur d'operation
		i++;
		if(i == d.size_a - 1) // si i est arriver a la fin de la stack, on le remet au debut.
		{
			step(&d, RA);
			ope++;
			i = 0;
		}
	}
	printf("%d\n", ope);
	return (0);
}