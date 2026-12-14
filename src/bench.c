/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 19:57:45 by mrburns           #+#    #+#             */
/*   Updated: 2026/12/11 13:51:17 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/push_swap.h"
#include "ft_printf/ft_printf.h"

void	bench(t_data *data)
{
	int					i;
	static const char	*strategy_names[] = {
		"Simple / O(n2)", "Medium / O(n√n)", "Complex / O(n log n)",
		"Adaptive", "bench"
	};

	i = -1;
	while (++i < OP_COUNT)
		data->total_count += data->count[i];
	if (data->flag != TOTAL_COUNT)
	{
		ft_printf("[bench] disorder: %.2f%%\n", data->start_disorder * 100);
		ft_printf("[bench] strategy: %s", strategy_names[data->flag]);
		if (data->flag == ADAPTIVE && data->start_disorder < 0.2f)
			ft_printf(" / O(n2)");
		else if (data->flag == ADAPTIVE && data->start_disorder < 0.5f)
			ft_printf(" / O(n√n)");
		else if (data->flag == ADAPTIVE)
			ft_printf(" / (n log n)");
		ft_printf("\n");
		ft_printf("[bench] total_ops: %d\n", data->total_count);
		ft_printf("[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n", data->count[SA],
			data->count[SB], data->count[SS], data->count[PA], data->count[PB]);
		ft_printf("[bench] ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n",
			data->count[RA], data->count[RB], data->count[RR], data->count[RRA],
			data->count[RRB], data->count[RRR]);
	}
	else
		ft_printf("%d\n", data->total_count);
}
