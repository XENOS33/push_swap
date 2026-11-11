/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   conversion.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 20:48:44 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/11 13:12:39 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static	int	p_char(int c)
{
	ft_putchar_fd(c, 1);
	return (1);
}

static int	p_str(char *s)
{
	if (!s)
		s = "(null)";
	ft_putstr_fd(s, 1);
	return (ft_strlen(s));
}

static int	p_nbr(int n)
{
	char	*str;
	int		len;

	str = ft_itoa(n);
	if (!str)
		return (0);
	ft_putstr_fd(str, 1);
	len = ft_strlen(str);
	free(str);
	return (len);
}

static int	p_unsigned(unsigned int n)
{
	int	count;

	count = 0;
	if (n >= 10)
		count += p_unsigned(n / 10);
	ft_putchar_fd((n % 10) + '0', 1);
	return (count + 1);
}

static int ft_bin(unsigned int n)
{
	int		count;

	count = 0;
	if (n >= 2)
		count += ft_bin(n / 2);
	ft_putchar_fd((n % 2) + '0', 1);
	return (count + 1);
}

int	conversion(char c, va_list args)
{
	if (c == 'c')
		return (p_char(va_arg(args, int)));
	if (c == 's')
		return (p_str(va_arg(args, char *)));
	if (c == 'd' || c == 'i')
		return (p_nbr(va_arg(args, int)));
	if (c == '%')
	{
		ft_putchar_fd('%', 1);
		return (1);
	}
	if (c == 'u')
		return (p_unsigned(va_arg(args, unsigned int)));
	if (c == 'x' || c == 'X')
		return (p_hex(va_arg(args, unsigned int), c));
	if (c == 'p')
		return (p_point((unsigned long)va_arg(args, void *)));
	if (c == 'b')
		return(ft_bin(va_arg(args, unsigned int)));
	return (0);
}
