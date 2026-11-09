/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 00:06:27 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/09 20:14:24 by clbranas         ###   ########.fr       */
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
			buble_sort(data);
	}
}

static void	print_operations(t_data *data)
{
	printf("sa:  %d\n", data->count[SA]);
	printf("sb:  %d\n", data->count[SB]);
	printf("ss:  %d\n", data->count[SS]);
	printf("pa:  %d\n", data->count[PA]);
	printf("pb:  %d\n", data->count[PB]);
	printf("ra:  %d\n", data->count[RA]);
	printf("rb:  %d\n", data->count[RB]);
	printf("rr:  %d\n", data->count[RR]);
	printf("rra: %d\n", data->count[RRA]);
	printf("rrb: %d\n", data->count[RRB]);
	printf("rrr: %d\n", data->count[RRR]);
}

int	main(int argc, char **argv)
{
	t_data	*data;
	float	disorder;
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
	disorder = calc_disorder(data->a, data->size_a);
	select_algorithm(data, disorder);
	print_operations(data);
	free(data->a);
	free(data->b);
	free(data);
	return (0);
}
