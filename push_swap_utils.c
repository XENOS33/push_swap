/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 00:29:08 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/19 14:51:25 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_atoi(const char *nptr)
{
	long	result;
	int		i;
	int		sign;

	i = 0;
	sign = 1;
	result = 0;
    while (nptr[i] == '0')
    {    
        i++;
    }
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == ' ')
		i++;
	if (nptr[i] == '+' || nptr[i] == '-')
	{
		if (nptr[i] == '-')
			sign *= -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		//if (result > (2147483647 - nptr[i]) / 10 || result > (-2147483648 - nptr[i]) / 10)
			//return (1);
		result = (result * 10) + nptr[i] - '0';
		i++;
	}
	return (result * sign);
}

int	count_word(const char *s, char c)
{
	int	i;
	int	count;

	count = 0;
	i = 0;
	while (s[i])
	{
		while (s[i] && s[i] == c)
			i++;
		if (s[i])
			count++;
		while (s[i] && s[i] != c)
			i++;
	}
	return (count);
}

char	*mallloc_tab(const char *s, char c)
{
	int		i;
	int		len;
	char	*new;

	len = 0;
	i = 0;
	while (s[len] && s[len] != c)
		len++;
	new = malloc(sizeof(char) * (len + 1));
	if (!new)
		return (NULL);
	while (i < len)
	{
		new[i] = s[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}

char	**ft_split(char const *s, char c)
{
	char	**new_tab;
	int		i;
	int		nb;

	i = 0;
	if (!s)
		return (NULL);
	nb = count_word(s, c);
	new_tab = malloc(sizeof(char *) * (nb + 1));
	if (!new_tab)
		return (NULL);
	while (i < nb)
	{
		while (*s && *s == c)
			s++;
		new_tab[i] = mallloc_tab(s, c);
		if (new_tab[i] == NULL)
		{
			while (i > 0)
			{
				i--;
				free(new_tab[i]);
			}
			free(new_tab);
			return (NULL);
		}
		while (*s && *s != c)
			s++;
		i++;
	}
	new_tab[i] = NULL;
	return (new_tab);
}
