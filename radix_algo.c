/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_algo.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 15:44:02 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/11 14:10:51 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//int search_max(t_data *data)
//{
//	int i;
//	int max;
//
//	max = data->a[0];
//	i = 0;
//	while (i < data->size_a)
//	{
//		if (data->a[i] > max)
//			max = data->a[i];
//		i++;
//	}
//	return (max);
//}
//int	count_digit(int max)
//{
//	int i;
//	i = 0;
//
//	while (max != 0)
//	{
//		i++;
//		max /= 10;
//	}
//	return (i);
//}
//
//void	ft_radix(t_data *data)
//{
//	int max;
//	int digit;
//	int div;
//	
//	max = search_max(data);
//	digit = count_digit(max);
//	printf("DIGIT COUNT = %d\n", digit);
//	printf("DIGIT MAX = %d\n", max);\
//	div = 1;
//	while (digit != 0)
//	{
//		while(i < data->size_a)
//		{
//			if (((data->a[0] % 10) / div))
//			{
//				
//			}
//		}
//		div *= 10;
//		digit--;
//	}
//}