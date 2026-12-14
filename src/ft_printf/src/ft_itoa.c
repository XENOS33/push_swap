/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/23 13:11:57 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/03 20:10:51 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

static int	ft_divcount(long nb)
{
	int	count;

	count = 1;
	if (nb < 0)
	{
		count++;
		nb *= -1;
	}
	while (nb > 9)
	{
		nb /= 10;
		count++;
	}
	return (count);
}

char	*ft_itoa(int n)
{
	int		count;
	int		i;
	long	nb;
	char	*res;

	nb = n;
	count = ft_divcount(nb);
	res = ft_calloc(sizeof(char), (count + 1));
	if (!res)
		return (NULL);
	res[count] = '\0';
	i = count - 1;
	if (nb < 0)
		nb = -nb;
	while (i >= 0 && (i >= 0 || n >= 0))
	{
		res[i] = nb % 10 + '0';
		nb /= 10;
		i--;
	}
	if (n < 0)
		res[0] = '-';
	return (res);
}
