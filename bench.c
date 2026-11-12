/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 19:57:45 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/12 14:53:18 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "ft_printf/ft_printf.h"

void	bench(t_data *data)
{
	int					i;
	float					dis_res;
	static const char	*strategy_names[] = {
		"Simple / O(n2)", "Medium / O(n√n)", "Complex / O(n log n)", "Adaptive", "bench"
	};

	i = 0;
	dis_res = data->start_disorder * 100;
	while (i < OP_COUNT)
	{
		data->total_count += data->count[i];
		i++;
	}
	ft_printf("[bench] disorder: %.2f", dis_res);
	ft_printf("%%\n");
	if (data->flag == ADAPTIVE)
	{
		if (data->start_disorder < 0.2f)
			ft_printf("[bench] stategy: %s %s\n", strategy_names[data->flag], "/ O(n2)");
		else if (data->start_disorder < 0.5f)
			ft_printf("[bench] stategy: %s %s\n", strategy_names[data->flag], "/ O(n√n)");
		else
			ft_printf("[bench] stategy: %s %s\n", strategy_names[data->flag], "/ (n log n)");
	}
	else
		ft_printf("[bench] stategy: %s\n", strategy_names[data->flag]);
	ft_printf("[bench] total_ops: %d\n", data->total_count);
	ft_printf("[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n", data->count[SA],
		data->count[SB], data->count[SS], data->count[PA], data->count[PB]);
	ft_printf("[bench] ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n", data->count[RA],
		data->count[RB], data->count[RR], data->count[RRA], data->count[RRB],
		data->count[RRR]);
}
