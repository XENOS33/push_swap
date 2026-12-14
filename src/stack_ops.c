/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_ops.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jucourbe <jucourbe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 22:04:09 by clbranas          #+#    #+#             */
/*   Updated: 2026/12/08 16:36:31 by jucourbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/push_swap.h"

void	stack_swap(int *arr, int size)
{
	int	tmp;

	if (size < 2)
		return ;
	tmp = arr[0];
	arr[0] = arr[1];
	arr[1] = tmp;
}

void	stack_push(int *src, int *src_size, int *dst, int *dst_size)
{
	int	tmp;
	int	i;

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

void	stack_rotate(int *arr, int size)
{
	int	tmp;
	int	i;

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

void	stack_rrotate(int *arr, int size)
{
	int	tmp;
	int	i;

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
