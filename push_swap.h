/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrburns <mrburns@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 18:39:32 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/19 13:53:26 by mrburns          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

/* Operations */
# define SA 0
# define SB 1
# define SS 2
# define PA 3
# define PB 4
# define RA 5
# define RB 6
# define RR 7
# define RRA 8
# define RRB 9
# define RRR 10

# define OP_COUNT 11

/* Strategies */
# define SIMPLE 0
# define MEDIUM 1
# define COMPLEX 2
# define ADAPTIVE 3
# define BENCH 4

typedef struct s_data
{
	char		*strat;
	long			count[OP_COUNT];
	long		*a;
	long			*b;
	long			bench;
	long			size_a;
	long			size_b;
	long			flag;
	long			max_flag;
	long			total_count;
    long         malloc_a;
	float		disorder;
	float		start_disorder;
}	t_data;

/* Stack operations */
void	stack_swap(long *arr, long size);
void	stack_push(long *src, long *src_size, long *dst, long *dst_size);
void	stack_rotate(long *arr, long size);
void	stack_rrotate(long *arr, long size);

/* Push_swap operations */
void	do_op(t_data *data, long op);

/* Parsing */
int		parser(char **av, t_data *data);
long	ft_atoi(const char *nptr);
char	**ft_split(char const *s, char c);

/* Disorder */
void	ft_disorder(long *a, long size, t_data *data);

/* Sorting algorithms */
void	ft_bubble_sort(t_data *data);
void	ft_chunck_based(t_data *data);
void	ft_radix_sort(t_data *data);

/* Display */
void	show(t_data *data);
void	step(t_data *data, int op);
void	bench(t_data *data);

void	ft_normalize(t_data *data);

#endif
