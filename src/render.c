/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 11:13:53 by dperez-p          #+#    #+#             */
/*   Updated: 2025/10/23 14:09:54 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

/* Sets the complex numbers for the fractal */
static void	fractol_set(t_complex *z, t_complex *c, t_fractol *fractol)
{
	if (!ft_strncmp(fractol->tittle, "Julia", 5))
	{
		c->r = fractol->julia_r;
		c->i = fractol->julia_i;
	}
	else
	{
		c->r = z->r;
		c->i = z->i;
	}
}

/* Puts a pixel of a certain colour in the image */
static void	ft_pixel_put(int x, int y, t_fractol *fractol, int rgb)
{
	int	offset;

	offset = (y * fractol->img_line + x * (fractol->img_bpp / 8));
	*(unsigned int *)(fractol->image_addr + offset) = rgb;
}

/* Maps a number from one range to another */
static void	get_complex_map(int x, int y, t_fractol *fractol)
{
	t_complex	z;
	t_complex	c;
	int			i;
	int			colour;

	i = 0;
	z.r = (map((t_map_coords){x, -2, +2, 0, WIDTH})
			* fractol->zoom) + fractol->shift_r;
	z.i = (map((t_map_coords){y, +2, -2, 0, HEIGHT})
			* fractol->zoom) + fractol->shift_i;
	fractol_set(&z, &c, fractol);
	while (i < fractol->iterations)
	{
		z = sum_complex(square_complex(z), c);
		if ((z.r * z.r) + (z.i * z.i)
			> fractol->hypotenuse)
		{
			colour = blend_colours(BLACK, fractol->current_colour,
					(double)i / fractol->iterations);
			ft_pixel_put(x, y, fractol, colour);
			return ;
		}
		i++;
	}
	ft_pixel_put(x, y, fractol, BLACK);
}

/* Renders the fractal on the window */
void	fractol_render(t_fractol *fractol)
{
	int	x;
	int	y;

	y = -1;
	while (++y < HEIGHT)
	{
		x = -1;
		while (++x < WIDTH)
			get_complex_map(x, y, fractol);
	}
	mlx_put_image_to_window(fractol->mlx_connection, fractol->window,
		fractol->image, 0, 0);
}
