/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunck_based_algo.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 15:25:49 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/09 17:15:58 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_chunck(t_data *data)
{
	int k;

	k = data->disorder * ft_sqrt(data->size_a);
	return (k);
}

//static void	split_data(t_data *data)
//{
//	int	n;
//	int	size
//	int	hi;
//	int	lo;
//	
//	n = data->size_a;
//	size = (n + count_chunck(data) - 1);
//	lo = 0;
//	while (lo < n)
//	{
//		
//	}
//}

void	ft_chunck_based(t_data *data)
{
	int	i;
	int	ope;
	
	if (data->size_a < 2)
		return ;
	data->b = malloc(sizeof(int) * data->size_a);
	if (!data->b)
		return ;
	data->size_b = 0;
	i = 0;
	ope = 0;
	setbuf(stdout, NULL);
	printf("Init a and b:\n");
	show(data);
	printf("CHUNK : ");
	printf("%d\n", count_chunck(data));
}