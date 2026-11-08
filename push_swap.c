/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 11:26:48 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/08 11:57:34 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

float	calc_disorder(int *a, int size)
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
	return ((float)mistakes / (float)total_pairs);
}

#include <stdio.h>

int main()
{
    int a[] = {3,4,5,1,2,6,9,7,8};
    int size = 5;
    float res;
    res = calc_disorder(a, size);
    printf("%f\n",res);
    if (res < 0.2)
       return(printf("Simple algorithm needed.\n"));
    if (res >= 0.2 && res < 0.5)
        return(printf("Medium algorithm needed.\n"));
    if (res >= 0.5)
        return(printf("Complex algorithm needed.\n"));
    return (0);
}
