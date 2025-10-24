/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 10:49:41 by dperez-p          #+#    #+#             */
/*   Updated: 2025/10/23 17:34:03 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

/* Check if the input is valid for the fractal */
static int	ft_isvalid(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		if (ft_isdigit(str[i]))
			return (1);
		i++;
	}
	return (0);
}

/* Output the correct input options */
static void	ft_end_program(void)
{
	ft_printf("Invalid input\n");
	ft_printf("Try:\n<./fractol mandelbrot> or\n<./fractol julia -0.4 +0.6>\n");
	ft_printf("or\n<./fractol julia -0.835 -0.2321>\n");
	exit(EXIT_FAILURE);
}

int	main(int argc, char **argv)
{
	t_fractol	fract;

	if ((argc == 2 && !ft_strncmp(argv[1], "mandelbrot",
				ft_strlen("mandelbrot") + 1)) || (argc == 4
			&& !ft_strncmp(argv[1], "julia", ft_strlen("julia") + 1)))
	{
		instructions();
		argv[1][0] = ft_toupper(argv[1][0]);
		fract.tittle = argv[1];
		if (!ft_strncmp(fract.tittle, "Julia", 5))
		{
			if (!ft_isvalid(argv[2]) || !ft_isvalid(argv[3]))
				ft_end_program();
			fract.julia_r = atod(argv[2]);
			fract.julia_i = atod(argv[3]);
		}
		fractol_init(&fract);
		fractol_render(&fract);
		mlx_loop(fract.mlx_connection);
		return (0);
	}
	ft_end_program();
}
