/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrburns <mrburns@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 00:29:08 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/09 00:29:26 by mrburns          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

char	*ft_itoa(int n)
{
	char	*new;
	int		len_n;
	long	tmp_n;
	int		i;
	long	nb;

	len_n = 1;
	tmp_n = n;
	nb = n;
	if (n < 0)
	{
		nb *= -1;
		tmp_n *= -1;
		len_n++;
	}
	while (tmp_n > 9)
	{
		len_n++;
		tmp_n /= 10;
	}
	new = malloc(sizeof(char) * (len_n + 1));
	if (!new)
		return (NULL);
	new[len_n] = '\0';
	i = len_n - 1;
	if (nb < 0)
		nb *= -1;
	while (i >= 0 && (i > 0 || n >= 0))
	{
		new[i] = nb % 10 + '0';
		nb /= 10;
		i--;
	}
	if (n < 0)
		new[0] = '-';
	return (new);
}