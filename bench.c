/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 19:57:45 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/11 23:29:36 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
/* Display the benchmark statistics. */

void	bench(t_data *data)
{
	int					i;
	float					dis_res;
	static const char	*strategy_names[] = {
		"Simple O(n2)", "Medium O(n√n)", "Complex O(n log n)", "Adaptive", "bench"
	};

	i = 0;
	dis_res = data->start_disorder * 100;
	while (i < OP_COUNT)
	{
		data->total_count += data->count[i];
		i++;
	}
	printf("[bench] disorder: %.2f", dis_res);
	printf("%%\n");
	if (data->flag == ADAPTIVE)
	{
		if (data->start_disorder < 0.2f)
			printf("[bench] stategy: %s %s\n", strategy_names[data->flag], "/ O(n2)");
		else if (data->start_disorder < 0.5f)
			printf("[bench] stategy: %s %s\n", strategy_names[data->flag], "/ O(n√n)");
		else
			printf("[bench] stategy: %s %s\n", strategy_names[data->flag], "/ (n log n)");
	}
	else
		printf("[bench] stategy: %s\n", strategy_names[data->flag]);
	printf("[bench] total_ops: %d\n", data->total_count);
	printf("[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n", data->count[SA],
		data->count[SB], data->count[SS], data->count[PA], data->count[PB]);
	printf("[bench] ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n", data->count[RA],
		data->count[RB], data->count[RR], data->count[RRA], data->count[RRB],
		data->count[RRR]);
}
