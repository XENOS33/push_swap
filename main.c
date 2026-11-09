/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 00:06:27 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/09 19:55:05 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	select_algorithm(t_data *data, float disorder)
{
	if (data->flag == SIMPLE)
		buble_sort(data);
	else if (data->flag == MEDIUM)
		ft_chunck_based(data);
	else if (data->flag == COMPLEX)
		ft_chunck_based(data);
	else if (data->flag == ADAPTIVE)
	{
		if (disorder < 0.2f)
			buble_sort(data);
		else if (disorder < 0.5f)
			ft_chunck_based(data);
		else
			radix_sort(data);
	}
}

int	main(int argc, char **argv)
{
	t_data	*data;
	float	disorder;

	if (argc < 2)
		return (0);
	data = malloc(1, sizeof(t_data));
	if (!data)
		return (1);
	data->flag = ADAPTIVE;
	if (parse_args(argc, argv, data) == 1)
	{
		write(2, "Error\n", 6);
		free(data);
		return (1);
	}
	disorder = calc_disorder(data->a, data->size_a);
	select_algorithm(data, disorder);
	free(data->a);
	free(data->b);
	free(data);
	return (0);
}
