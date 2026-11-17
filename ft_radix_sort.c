/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_radix_sort.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 15:53:05 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/17 17:11:42 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_bits(int n)
{
	int	count;

	count = 0;
	while (n > 0)
	{
		n /= 2;
		count++;
	}
	return (count);
}

static void	normalize(t_data *data)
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

static void	ft_radix_op(t_data *data, int max_bits, int bit, int size)
{
	int	i;
	int	top;

	while (bit < max_bits)
	{
		i = 0;
		while (i < size)
		{
			top = data->a[0];
			if (((top >> bit) & 1) == 0)
				do_op(data, PB);
			else
				do_op(data, RA);
			i++;
		}
		while (data->size_b > 0)
			do_op(data, PA);
		bit++;
	}
}

void	ft_radix_sort(t_data *data)
{
	int	max_bits;
	int	bit;
	int	size;

	data->b = malloc(sizeof(int) * data->size_a);
	if (!data->b)
		return ;
	data->size_b = 0;
	normalize(data);
	size = data->size_a;
	max_bits = count_bits(size - 1);
	bit = 0;
	ft_radix_op(data, max_bits, bit, size);
}
