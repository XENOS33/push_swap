/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 20:50:23 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/17 18:45:40 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf(const char *type, ...)
{
	va_list	args;
	int		count;

	if (!type)
		return (-1);
	count = 0;
	va_start(args, type);
	while (*type)
	{
		if (type[0] == '%' && type[1] == '.'
			&& type[2] == '2' && type[3] == 'f')
		{
			count += ft_float(va_arg(args, double));
			type += 4;
		}
		else if (type[0] == '%' && type[1])
		{
			count += conversion(type[1], args);
			type += 2;
		}
		else
			count += write(2, type++, 1);
	}
	va_end(args);
	return (count);
}
