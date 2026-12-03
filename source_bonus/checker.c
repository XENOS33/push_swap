/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrburns <mrburns@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:23:55 by jucourbe          #+#    #+#             */
/*   Updated: 2026/12/03 19:43:42 by mrburns          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include "../push_swap.h"
#include <stdio.h>

int     check_sorting(t_data *data)
{
    int i;

    i = 0;
        while (i < data->size_a - 1)
        {
            if (data->a[i] > data->a[i + 1])
                return (1);
            i++;
        }
        return (0);
}

int	ft_strncmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	if (s1[i] == '\0' && (s2[i] == '\0' || s2[i] == '\n'))
		return (0);
	return (1);
}

int     apply_operation(char *line, t_data *data)
{
        int i;
        char *tableau[] = {"sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr",
            "rra", "rrb", "rrr"};
        
        i = 0;
        while (i < 11)
        {
            if (ft_strncmp(tableau[i], line) == 0)
            {
                do_op_bonus(data, i);
                return (0);                
            }
                i++;
        }
        return (1);
}

static void	ft_init(t_data *data)
{
	int	i;

	i = 0;
	data->a = NULL;
	data->b = 0;
	data->malloc_a = 0;
	data->size_a = 0;
    data->size_b = 0;
	while (i < OP_COUNT)
	{
		data->count[i] = 0;
		i++;
	}
}

int main(int argc, char **argv)
{
    char *line;
    t_data *data;

    data = malloc(sizeof(t_data));
    if (!data)
        return (0);
    ft_init(data);
    if (argc < 2)
        return (0);
    if (parser(&argv[1], data) == 1)
    {
		write(2, "Error\n", 6);
		free(data->a);
		free(data->b);
		free(data);
		return (1);
    }
    data->b = malloc(sizeof(int) * data->size_a);
    if (!data->b)
        return (0);
    line = get_next_line(0);
    while (line != NULL)
    {
        if (apply_operation(line, data) == 1)
            {
                write(2, "Error\n", 6);
                return (0);
            }            
        free(line);
        line = get_next_line(0);
    }
    if (check_sorting(data) == 1 || data->size_b != 0)
    {
        write(1, "Ko\n", 3);
        return (0);
    }
    else
        write(1, "Ok\n", 3);
    free(data->a);
	free(data->b);
	free(data);
    free(line);
    return (0);
}

/*
1. Cas de base du checker
text
Copier

./checker 2 1 3




→ Ko (aucune opération, a non trié)
text
Copier

echo "sa" | ./checker 2 1 3




→ Ok
text
Copier

echo "" | ./checker 1 2 3




→ Ok (déjà trié, aucune op nécessaire)
text
Copier

echo "pb" | ./checker 2 1 3




→ Ko (élément perdu dans b)
2. Les 11 opérations
Teste chaque opération individuellement, et vérifie que la sortie a du sens :
text
Copier

echo "sa" | ./checker 2 1 3          → Ok
echo "ra" | ./checker 2 1 3          → Ko
echo "rra" | ./checker 3 1 2         → Ok
echo "pa" | ./checker 2 1 3          → Ko (pa sur b vide ne doit pas crasher)
echo "sa" | ./checker 5              → Ok (une seule valeur)




3. Entrées invalides → Error sur fd 2
text
Copier

echo "xyz" | ./checker 2 1 3          → Error
echo "sa
saa" | ./checker 2 1 3               → Error (2e ligne invalide, l'op 1 est bien appliquée avant)
echo " sa" | ./checker 2 1 3          → Error (espace devant)
echo "SA" | ./checker 2 1 3           → Error (majuscule)




Et la vérification du fd, à faire pour chacun :
text
Copier

echo "xyz" | ./checker 2 1 3 2> /dev/null




→ rien à l'écran
4. Arguments invalides → Error
text
Copier

./checker 2 2 3            → Error (doublon)
./checker 2 x 3            → Error (non numérique)
./checker "" 2              → Error (chaîne vide)
./checker 2 1 3 99999999999999999999    → Error (dépassement, à tester selon ton parser)




5. Cas limites d'arguments
text
Copier

./checker                  → rien du tout (ni Ok, ni Ko, ni Error)
./checker 42               → Ok
./checker "2 1 3"          → Ok attendu si tu gères les guillemets (vérifie ton parser)

*/
