/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jucourbe <jucourbe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:23:55 by jucourbe          #+#    #+#             */
/*   Updated: 2026/12/02 18:14:11 by jucourbe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>

int main()
{
    char *line;
    fd = open("args.txt", O_RONLY);
    while (get_next_line(1) != NULL)
    {
        line = get_next_line(1);
        printf("%s", line);
    }
    return (0);
}