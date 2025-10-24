/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils00.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 15:33:04 by dperez-p          #+#    #+#             */
/*   Updated: 2025/10/24 11:20:51 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

/* Map a number from one range to another */
double	map(t_map_coords coords)
{
	return ((coords.new_max - coords.new_min)
		* (coords.unscaled_num - coords.old_min)
		/ (coords.old_max - coords.old_min) + coords.new_min);
}

/* Square a complex number */
t_complex	square_complex(t_complex z)
{
	t_complex	result;

	result.r = (z.r * z.r) - (z.i * z.i);
	result.i = 2 * z.r * z.i;
	return (result);
}

/* Sum two complex numbers */
t_complex	sum_complex(t_complex z1, t_complex z2)
{
	t_complex	result;

	result.r = z1.r + z2.r;
	result.i = z1.i + z2.i;
	return (result);
}

/* Convert a string to a double */
double	atod(char *str)
{
	long	i;
	double	fractional;
	double	power;
	int		sign;

	i = 0;
	fractional = 0.0;
	power = 1;
	sign = 1;
	while (*str == ' ' || (*str >= '\t' && *str <= '\n'))
		str++;
	while (*str == '-' || *str == '+' || ft_isalpha(*str))
		if (*str++ == '-')
			sign = -1;
	while (ft_isdigit(*str))
		i = (i * 10) + (*str++ - '0');
	if (*str == '.')
		str++;
	while (ft_isdigit(*str))
	{
		power /= 10;
		fractional = fractional + (*str++ - '0') * power;
	}
	return ((i + fractional) * sign);
}
