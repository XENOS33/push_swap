/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   do_op.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 22:10:50 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/08 23:28:57 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <unistd.h>

static const char   *op_type(t_op op)
{
    if (op == SA)
        return ("sa");
    if (op == SB)
        return ("sb");
    if (op == SS)
		return ("ss");
	if (op == PA)
		return ("pa");
	if (op == PB)
		return ("pb");
	if (op == RA)
		return ("ra");
	if (op == RB)
		return ("rb");
	if (op == RR)
		return ("rr");
	if (op == RRA)
		return ("rra");
	if (op == RRB)
		return ("rrb");
	return ("rrr");
}

static void op_exec(t_data *c, t_op op)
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

static void print_op(t_op op)
{
    const char *type;
    int i;

    type = op_type(op);
    i = 0;
    while (type[i])
        i++;
    write(1, type, i);
    write(1, "\n", 1);
}

void    do_op(t_data *c, t_op op)
{
    op_exec(c, op);
    c->count[op]++;
    print_op(op);
}