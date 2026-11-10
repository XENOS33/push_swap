/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrburns <mrburns@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 19:57:45 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/10 01:41:34 by mrburns          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
/* Display the benchmark statistics. */

void	bench(t_data *data)
{
	int					i;
	float					dis_res;
	static const char	*strategy_names[] = {
		"simple O(n2)", "medium O(n√n)", "complex O(n log n)", "adaptive", "bench"
	};

	i = 0;
	dis_res = data->start_disorder * 100;
	while (i < OP_COUNT)
	{
		data->total_count += data->count[i];
		i++;
	}
	printf("disorder: %.2f", dis_res);
	printf("%%\n");
	printf("stategy: %s\n", strategy_names[data->flag]);
	printf("total_ops: %d\n", data->total_count);
	printf("sa: %d sb: %d ss: %d pa: %d pb: %d\n", data->count[SA],
		data->count[SB], data->count[SS], data->count[PA], data->count[PB]);
	printf("ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n", data->count[RA],
		data->count[RB], data->count[RR], data->count[RRA], data->count[RRB],
		data->count[RRR]);
}
