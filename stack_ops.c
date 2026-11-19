/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_ops.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrburns <mrburns@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 22:04:09 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/09 23:39:30 by mrburns          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	stack_swap(long *arr, long size)
{
	long	tmp;

	if (size < 2)
		return ;
	tmp = arr[0];
	arr[0] = arr[1];
	arr[1] = tmp;
}

void	stack_push(long *src, long *src_size, long *dst, long *dst_size)
{
	long	tmp;
	long	i;

	if (*src_size == 0)
		return ;
	tmp = src[0];
	i = 0;
	while (i < *src_size - 1)
	{
		src[i] = src[i + 1];
		i++;
	}
	(*src_size)--;
	i = *dst_size;
	while (i > 0)
	{
		dst[i] = dst[i - 1];
		i--;
	}
	dst[0] = tmp;
	(*dst_size)++;
}

void	stack_rotate(long *arr, long size)
{
	long	tmp;
	long	i;

	if (size < 2)
		return ;
	tmp = arr[0];
	i = 0;
	while (i < size - 1)
	{
		arr[i] = arr[i + 1];
		i++;
	}
	arr[size - 1] = tmp;
}

void	stack_rrotate(long *arr, long size)
{
	long	tmp;
	long	i;

	if (size < 2)
		return ;
	tmp = arr[size - 1];
	i = size - 1;
	while (i > 0)
	{
		arr[i] = arr[i - 1];
		i--;
	}
	arr[0] = tmp;
}
