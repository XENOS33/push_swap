/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_float.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 13:21:09 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/17 18:47:09 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

static int	ft_putnbr_ull(unsigned long long n)
{
	int	count;

	count = 0;
	if (n >= 10)
		count += ft_putnbr_ull(n / 10);
	ft_putchar_fd((n % 10) + '0');
	return (count + 1);
}

int	ft_float(double n)
{
	int					count;
	unsigned long long	rounded;

	count = 0;
	if (n < 0)
	{
		ft_putchar_fd('-');
		count++;
		n = -n;
	}
	rounded = (unsigned long long)(n * 100 + 0.5);
	count += ft_putnbr_ull(rounded / 100);
	ft_putchar_fd('.');
	ft_putchar_fd((rounded % 100) / 10 + '0');
	ft_putchar_fd((rounded % 10) + '0');
	return (count + 3);
}
