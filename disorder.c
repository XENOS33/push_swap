/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 11:26:48 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/09 17:00:51 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

float	calc_disorder(int *a, int size, t_data *data)
{
	int		i;
	int		j;
	long	mistakes;
	long	total_pairs;

	mistakes = 0;
	total_pairs = 0;
	i = 0;
	while (i < size)
	{
		j = i + 1;
		while (j < size)
		{
			total_pairs++;
			if (a[i] > a[j])
				mistakes++;
			j++;
		}
		i++;
	}
	if (total_pairs == 0)
		return (0.0f);
	printf("%f\n", (float)mistakes / (float)total_pairs);
	data->disorder = (float)mistakes / (float)total_pairs;
	return ((float)mistakes / (float)total_pairs);
}
