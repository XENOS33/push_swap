/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_normalise.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jucourbe <jucourbe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 18:03:07 by clbranas          #+#    #+#             */
/*   Updated: 2026/12/09 22:03:23 by jucourbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/push_swap.h"

void	ft_normalize(t_data *data)
{
	int	*rank;
	int	i;
	int	j;

	rank = malloc(sizeof(int) * data->size_a);
	if (!rank)
		return ;
	i = -1;
	while (++i < data->size_a)
	{
		rank[i] = 0;
		j = -1;
		while (++j < data->size_a)
		{
			if (data->a[j] < data->a[i])
				rank[i]++;
		}
	}
	i = -1;
	while (++i < data->size_a)
		data->a[i] = rank[i];
	free(rank);
}
