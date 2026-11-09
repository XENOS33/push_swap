/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   do_op.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 22:10:50 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/09 01:02:13 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <unistd.h>

static const char	*op_type(t_op op)
{
	static const char	*names[] = {"sa", "sb", "ss", "pa", "pb", "ra",
		"rb", "rr", "rra", "rrb", "rrr"};

	if (op < SA || op > RRR)
		return (NULL);
	return (names[op]);
}

static void	op_exec(t_data *c, t_op op)
{
	if (op == SA || op == SS)
		stack_swap(c->a, c->size_a);
	if (op == SB || op == SS)
		stack_swap(c->b, c->size_b);
	if (op == PA)
		stack_push(c->b, &c->size_b, c->a, &c->size_a);
	if (op == PB)
		stack_push(c->a, &c->size_a, c->b, &c->size_b);
	if (op == RA || op == RR)
		stack_rotate(c->a, c->size_a);
	if (op == RB || op == RR)
		stack_rotate(c->b, c->size_b);
	if (op == RRA || op == RRR)
		stack_rrotate(c->a, c->size_a);
	if (op == RRB || op == RRR)
		stack_rrotate(c->b, c->size_b);
}

static void	print_op(t_op op)
{
	const char	*type;
	int			i;

    type = op_type(op);
    i = 0;
	while (type && type[i])
        i++;
	if (type)
	{
		write(1, type, i);
		write(1, "\n", 1);
	}
}

void	do_op(t_data *c, t_op op)
{
	if (op < SA || op > RRR)
		return ;
    op_exec(c, op);
    c->count[op]++;
    print_op(op);
}
