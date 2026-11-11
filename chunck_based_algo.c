/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunck_based_algo.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 15:25:49 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/12 00:09:07 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	max_b(t_data *data)
{
	int i;
	int max;

	i = 0;
	max = 0;
	while (i < data->size_b)
	{
		if (data->b[i] > data->b[max])
			max = i;
		i++;
	}
	return (max);
}

void	stack_back(t_data *data)
{
	int max;

	while (data->size_b > 0)
	{
		max = max_b(data);
		if (max <= data->size_b / 2)
		{
			while (max > 0)
			{
				do_op(data, RB);
				max--;
			}
		}
		else
		{
			max = data->size_b - max;
			while (max > 0)
			{
				do_op(data, RRB);
				max--;
			}
		}
		do_op(data, PA);
	}
}

int	count_chunck(t_data *data)
{
	int i;

	i = 1;
	while (i * i < data->size_a)
		i++;
	return (i / 2);
}
void	split_data(t_data *data)
{
	int	nb_chunks;
	int	chunk_size;
	int	limit;
	int	i;

	nb_chunks = count_chunck(data);
	if (nb_chunks <= 0)
		return ;
	chunk_size = data->size_a / nb_chunks;
	limit = chunk_size;
	i = 0;
	while (data->size_a > 0)
	{
		if (data->a[0] < limit)
		{
			do_op(data, PB);
			if (data->b[0] < limit - chunk_size / 2)
				do_op(data, RB);
			i++;
		}
		else
			do_op(data, RA);
		if (i == limit)
			limit += chunk_size;
	}
}

void	normalize(t_data *data)
{
	int	*rank;
	int	i;
	int	j;

	rank = malloc(sizeof(int) * data->size_a);
	if (!rank)
		return ;
	i = 0;
	while (i < data->size_a)
	{
		rank[i] = 0;
		j = 0;
		while (j < data->size_a)
		{
			if (data->a[j] < data->a[i])
				rank[i]++;
			j++;
		}
		i++;
	}
	i = 0;
	while (i < data->size_a)
	{
		data->a[i] = rank[i];
		i++;
	}
	free(rank);
}

void	ft_chunck_based(t_data *data)
{
	data->b = malloc(sizeof(int) * data->size_a);
	if (!data->b)
		return ;
	data->size_b = 0;
	normalize(data);
	split_data(data);
	stack_back(data);
}
