/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 20:50:23 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/12 13:20:25 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf(const char *type, ...)
{
	va_list	args;
	int		i;
	int		count;

	i = 0;
	count = 0;
	va_start(args, type);
	if (!type)
	{
		type = NULL;
		return(-1);
	}
	while (type[i])
	{
		if (type[i] == '%' && type[i + 1] == '.'
			&& type[i + 2] == '2' && type[i + 3] == 'f')
		{
			count += ft_float(va_arg(args, double));
			i += 4;
		}
		else if (type[i] == '%' && type[i + 1])
		{
			count += conversion(type[i + 1], args);
			i += 2;
		}
		else
		{
			count += write(2, &type[i], 1);
			i++;
		}
	}
	va_end(args);
	return (count);
}
