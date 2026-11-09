#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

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
	int			flag;
	int			count[0];
	float		disorder;
}	t_data;

void	stack_swap(int *arr, int size);
void	stack_push(int *src, int *src_size, int *dst, int *dst_size);
void	stack_rotate(int *arr, int size);
void	stack_rrotate(int *arr, int size);
void	do_op(t_data *c, t_op op);
float	calc_disorder(int *a, int size, t_data *data);
int		ft_atoi(const char *nptr);
int		parse_args(int ac, char **av, t_data *data);
int		ft_sqrt(int nb);
void	buble_sort(t_data *data);
void	ft_chunck_based(t_data *data);
void	show(t_data *d);
void	step(t_data *d, t_op op);

#endif
