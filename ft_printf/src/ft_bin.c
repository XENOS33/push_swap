/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bin.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 18:42:22 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/17 18:47:16 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

int	ft_bin(unsigned int n)
{
	int		count;

	count = 0;
	if (n >= 2)
		count += ft_bin(n / 2);
	ft_putchar_fd((n % 2) + '0');
	return (count + 1);
}
