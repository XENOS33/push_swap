/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clbranas <clbranas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 20:57:03 by clbranas          #+#    #+#             */
/*   Updated: 2026/11/17 18:47:00 by clbranas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdint.h>

int		ft_printf(const char *format, ...);
int		conversion(char c, va_list args);
int		p_hex(unsigned int n, char type);
int		p_hex(unsigned int n, char type);
int		ft_hex(char c, va_list args);
size_t	ft_strlen(const char *s);
char	*ft_itoa(int n);
void	ft_putchar_fd(char c);
void	ft_putstr_fd(char *s);
void	*ft_calloc(size_t n, size_t size);
void	ft_bzero(void *s, size_t n);
int		p_hex(unsigned int n, char type);
int		p_point(unsigned long n);
int		ft_float(double n);
int		ft_bin(unsigned int n);

#endif