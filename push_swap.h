#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR
}	t_op;

typedef enum e_strat
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE
}	t_strat;

typedef struct s_data
{
	int			*a;
	int			*b;
	int			size_a;
	int			size_b;
	int			n;
	float		disorder;
	t_strat		strat;
	const char	*complexity;
	int			bench;
	int			count[11];
	t_op		*ops;
	int			ops_len;
}	t_data;

void	stack_swap(int *arr, int size);
void	stack_push(int *src, int *src_size, int *dst, int *dst_size);
void	stack_rotate(int *arr, int size);
void	stack_rrotate(int *arr, int size);
void	do_op(t_data *c, t_op op);
float	calc_disorder(int *a, int size);
int		ft_atoi(const char *nptr);
int		parse_args(int ac, char **av, t_data *data); // return 0 ok et return 1 NOK
void	buble_sort(t_data *data);

#endif