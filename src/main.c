/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 00:06:27 by mrburns           #+#    #+#             */
/*   Updated: 2026/12/10 17:09:45 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/push_swap.h"

int	ft_is_sorted(int *stack_a, int size_a)
{
	int	i;

	i = 0;
	while (i < size_a - 1)
	{
		if (stack_a[i] > stack_a[i + 1])
			return (0);
		i++;
	}
	return (1);
}

static void	select_algorithm(t_data *data, float disorder)
{
	if (ft_is_sorted(data->a, data->size_a))
		return ;
	if (data->size_a <= 3)
		ft_selection_sort(data);
	else if (data->size_a <= 5)
		ft_selection_sort(data);
	else if (data->flag == SIMPLE)
		ft_selection_sort(data);
	else if (data->flag == MEDIUM)
		ft_chunck_based(data);
	else if (data->flag == COMPLEX)
		ft_radix_sort(data);
	else
	{
		if (disorder < 0.2f)
			ft_selection_sort(data);
		else if (disorder < 0.5f)
			ft_chunck_based(data);
		else
			ft_radix_sort(data);
	}
}

static void	ft_init(t_data *data)
{
	int	i;

	i = 0;
	data->a = NULL;
	data->b = NULL;
	data->malloc_a = 0;
	data->size_a = 0;
	data->size_b = 0;
	data->bench = 0;
	data->max_flag = 0;
	data->total_count = 0;
	data->flag = ADAPTIVE;
	while (i < OP_COUNT)
	{
		data->count[i] = 0;
		i++;
	}
	data->start_disorder = data->disorder;
}

int	main(int argc, char **argv)
{
	t_data	*data;

	if (argc < 2)
		return (0);
	data = malloc(sizeof(t_data));
	if (!data)
		return (1);
	ft_init(data);
	if (parser(&argv[1], data) == 1)
	{
		write(2, "Error\n", 6);
		free(data->a);
		free(data->b);
		free(data);
		return (1);
	}
	ft_disorder(data->a, data->size_a, data);
	data->start_disorder = data->disorder;
	select_algorithm(data, data->disorder);
	if (data->flag == TOTAL_COUNT && data->bench == 0)
		bench(data);
	else if (data->bench == 1)
		bench(data);
	free(data->a);
	free(data->b);
	free(data);
	return (0);
}
