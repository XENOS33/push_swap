/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 00:06:27 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/09 17:23:55 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_data	*data;
	float	taux_disorder;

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
	taux_disorder = calc_disorder(data->a, data->size_a, data);
	if (data->flag == 3)
	{
		if (taux_disorder < (float)0.21)
		{
			ft_chunck_based(data);
			//buble_sort(data);
		}
		else if ((taux_disorder >= (float)0.21) && (taux_disorder < (float)0.26))
			ft_chunck_based(data);
		else if (taux_disorder > (float)0.26)
			printf("Taux > 0.25");
	}
	else
		ft_chunck_based(data);
		//buble_sort(data);
	free(data->a);
	free(data);
	return (0);
}
