/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 00:06:27 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/12 14:25:21 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	select_algorithm(t_data *data, float disorder)
{
	if (data->flag == SIMPLE)
		simple_min_max_extraction(data);
	else if (data->flag == MEDIUM)
		ft_chunck_based(data);
	else if (data->flag == COMPLEX)
		ft_chunck_based(data);
	else if (data->flag == ADAPTIVE)
	{
		if (disorder < 0.2f)
			simple_min_max_extraction(data);
		else if (disorder < 0.5f)
			ft_chunck_based(data);
		else
			ft_chunck_based(data);
	}
}

int	main(int argc, char **argv)
{
	t_data	*data;
	int		i;

	if (argc < 2)
		return (0);
	data = malloc(sizeof(t_data));
	if (!data)
		return (1);
	data->a = NULL;
	data->b = NULL;
	data->size_a = 0;
	data->size_b = 0;
	data->bench = 0;
	data->max_flag = 0;
	data->total_count = 0;
	data->flag = ADAPTIVE;
	i = 0;
	while (i < OP_COUNT)
	{
		data->count[i] = 0;
		i++;
	}
	if (parse_args(argc, argv, data) == 1)
	{
		write(2, "Error\n", 6);
		free(data->a);
		free(data->b);
		free(data);
		return (1);
	}
	calc_disorder(data->a, data->size_a, data);
	data->start_disorder = data->disorder;
	select_algorithm(data, data->disorder);
	if (data->bench == 1)
		bench(data);
	free(data->a);
	free(data->b);
	free(data);
	return (0);
}
