/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_hex.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 21:37:08 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/03 20:10:49 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

static	int	p_point_hex(unsigned long n)
{
	char	*hex;
	int		count;

	hex = "0123456789abcdef";
	count = 0;
	if (n >= 16)
		count += p_point_hex(n / 16);
	ft_putchar_fd(hex[n % 16], 1);
	return (count + 1);
}

int	p_hex(unsigned int n, char type)
{
	char	*hex;
	int		count;

	count = 0;
	if (type == 'X')
		hex = "0123456789ABCDEF";
	else
		hex = "0123456789abcdef";
	if (n >= 16)
		count += p_hex(n / 16, type);
	ft_putchar_fd(hex[n % 16], 1);
	return (count + 1);
}

int	p_point(unsigned long n)
{
	if (n == 0)
	{
		ft_putstr_fd("(nil)", 1);
		return (5);
	}
	ft_putstr_fd("0x", 1);
	return (p_point_hex(n) + 2);
}
