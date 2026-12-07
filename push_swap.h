/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrburns <mrburns@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 18:39:32 by clbranas          #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2026/12/02 17:54:27 by clbranas         ###   ########.fr       */
=======
/*   Updated: 2026/12/05 12:01:06 by mrburns          ###   ########.fr       */
>>>>>>> origin/jucourbe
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
	int			count[OP_COUNT];
	int			*a;
	int			*b;
	int			bench;
	int			size_a;
	int			size_b;
	int			flag;
	int			max_flag;
	int			total_count;
	int			malloc_a;
	float		disorder;
	float		start_disorder;
}	t_data;

/* Stack operations */
void	stack_swap(int *arr, int size);
void	stack_push(int *src, int *src_size, int *dst, int *dst_size);
void	stack_rotate(int *arr, int size);
void	stack_rrotate(int *arr, int size);

/* Push_swap operations */
void	do_op(t_data *data, long op);

/* Parsing */
int		parser(char **av, t_data *data);
int		ft_atoi(const char *nptr);
size_t	count_caractere_argument(char **av);
char	**ft_split(char const *s, char c);
int		is_num(char *tab);
int		check_double(int *a, int size_a);
int		check_empty(char *av);
int		file_tab(char **tmp, char ***tab, t_data *data);
int		legit_flag(char *av, t_data *data);
int		check_empty(char *av);
int		file_tab(char **tmp, char ***tab, t_data *data);
void	free_tab(char **tab);
char	**ft_split(char const *s, char c);

/* Disorder */
void	ft_disorder(int *a, int size, t_data *data);

/* Sorting algorithms */
void	ft_selection_sort(t_data *data);
void	ft_chunck_based(t_data *data);
void	ft_radix_sort(t_data *data);

/* Display */
void	show(t_data *data);
void	step(t_data *data, int op);
void	bench(t_data *data);

void	ft_normalize(t_data *data);

/* Bonus */
void	do_op_bonus(t_data *data, long op);
int	ft_strncmp(const char *s1, const char *s2);

#endif
