/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   do_op.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrburns <mrburns@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 22:10:50 by clbranas          #+#    #+#             */
/*   Updated: 2026/12/03 19:26:13 by mrburns          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <unistd.h>

static const char	*op_type(long op)
{
	static const char	*names[] = {"sa", "sb", "ss", "pa", "pb", "ra",
		"rb", "rr", "rra", "rrb", "rrr"};

	if (op < SA || op > RRR)
		return (NULL);
	return (names[op]);
}

static void	op_exec(t_data *data, long op)
{
	if (op == SA || op == SS)
		stack_swap(data->a, data->size_a);
	if (op == SB || op == SS)
		stack_swap(data->b, data->size_b);
	if (op == PA)
		stack_push(data->b, &data->size_b, data->a, &data->size_a);
	if (op == PB)
		stack_push(data->a, &data->size_a, data->b, &data->size_b);
	if (op == RA || op == RR)
		stack_rotate(data->a, data->size_a);
	if (op == RB || op == RR)
		stack_rotate(data->b, data->size_b);
	if (op == RRA || op == RRR)
		stack_rrotate(data->a, data->size_a);
	if (op == RRB || op == RRR)
		stack_rrotate(data->b, data->size_b);
}

static void	print_op(long op)
{
	const char	*type;
	int			i;

	type = op_type(op);
	if (!type)
		return ;
	i = 0;
	while (type[i])
		i++;
	write(1, type, i);
	write(1, "\n", 1);
}

void	do_op(t_data *data, long op)
{
	if (op < SA || op > RRR)
		return ;
	op_exec(data, op);
	data->count[op]++;
	print_op(op);
}

void	do_op_bonus(t_data *data, long op)
{
	if (op < SA || op > RRR)
		return ;
	op_exec(data, op);
	data->count[op]++;
}
