/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 00:06:27 by mrburns           #+#    #+#             */
/*   Updated: 2026/11/09 01:36:31 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int main(int argc, char **argv)
{
	if (argc < 2)
		return (0);
	t_data *data;
	
	data = malloc(sizeof(t_data));
	if (parse_args(argc, argv, data) == 1)
	{
		printf("bad parser\n");
		return (0);	
	}
	else
		printf("Good parser\n");
	
	//for (int i = 0; i < data->size_a; i++)
    //printf("%d\n", data->a[i]);
	buble_sort(data);
	return (0);
}