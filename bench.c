/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrburns <mrburns@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 19:57:45 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/09 20:49:29 by mrburns          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
/*
 The computed disorder (% with two decimals).
◦ The name of the strategy used and its theoretical complexity class.
◦ The total number of operations.
◦ The count of each operation type (sa, sb, ss, pa, pb, ra, rb, rr, rra, rrb,
rrr).
*/

void	bench(t_data *data)
{
	printf("disorder: %2f\n", data->disorder);
	printf("stategy: %s\n", data->flag);
	printf("total_ops: %d\n", data->disorder);
	printf("sa: %d sb: %d ss: %d pa: %d pb: %d\n", data->count[SA], data->count[SB], data->count[SS], data->count[PA], data->count[PB]);
	printf("ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n", data->count[RA], data->count[RB], data->count[RR], data->count[RRB], data->count[RRR]);
}