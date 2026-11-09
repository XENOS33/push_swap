/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 00:06:27 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/09 16:43:27 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_data	*data;
	float	taux_disorder;

	taux_disorder = 0;
	if (argc < 2)
		return (0);
	data = malloc(sizeof(t_data));
	if (!data)
		return (1);
	if (parse_args(argc, argv, data) == 1)
	{
		printf("bad parser\n");
		free(data);
		return (0);
	}
	else
		printf("Good parser\n");
	if (data->flag == 3)
	{
		taux_disorder = calc_disorder(data->a, data->size_a);
		if (taux_disorder < (float)0.21)
			buble_sort(data);
		else if ((taux_disorder >= (float)0.21) && (taux_disorder < (float)0.26))
			ft_chunck_based(data);
		else if (taux_disorder > (float)0.26)
			printf("Taux > 0.25");
	}
	else
		buble_sort(data);
	free(data->a);
	free(data);
	return (0);
}
