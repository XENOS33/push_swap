/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrburns <mrburns@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:23:55 by jucourbe          #+#    #+#             */
/*   Updated: 2026/12/03 12:22:24 by mrburns          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include "../push_swap.h"
#include <stdio.h>

int     check_sorting(t_data *data)
{
    int i;

    i = 0;
    if (data->b == NULL)
    {
        while (i < data->size_a)
        {
            if (data->a[i] > data->a[i + 1])
                return (1);
            i++;
        }
    }
    return (0);
        
}

int     apply_operation(char *line, t_data *data)
{
        char *tableau[] = {"sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr",
            "rra", "rrb", "rrr"};
        
        
}

int main(int argc, char **argv)
{
    char *line;
    t_data *data;
    
    data = malloc(sizeof(t_data));
    if (!data)
        return (0);
    if (argc < 1)
        return (0);
    parser(&argv[1], data);
    {
		write(2, "Error\n", 6);
		free(data->a);
		free(data->b);
		free(data);
		return (1);
    }
    line = get_next_line(0);
    printf("%s", line);
    while (line != NULL)
    {
        line = get_next_line(0);
        printf("%s", line);
    }
    return (0);
}