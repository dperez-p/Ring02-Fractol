/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 10:52:12 by dperez-p          #+#    #+#             */
/*   Updated: 2025/10/21 17:36:07 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	events_init(t_fractol *fractol)
{
	mlx_hook(fractol->window, KeyPress, KeyPressMask, handle_key, fractol);
	mlx_hook(fractol->window, ButtonPress, ButtonPressMask,
		handle_mouse, fractol);
	mlx_hook(fractol->window, DestroyNotify, NoEventMask,
		clean_exit, fractol);
}

/* Initializes the data for the fractal */
static void	data_init(t_fractol *fractol)
{
	fractol->hypotenuse = 4;
	fractol->iterations = 100;
	fractol->shift_r = 0.0;
	fractol->shift_i = 0.0;
	fractol->zoom = 1.0;
}

/* Creates the window for the fractal */
static void	create_window(t_fractol *fractol)
{
	fractol->window = mlx_new_window(fractol->mlx_connection, WIDTH, HEIGHT,
			fractol->tittle);
	if (!fractol->window)
	{
		mlx_destroy_display(fractol->mlx_connection);
		free(fractol->mlx_connection);
		malloc_error();
	}
}

/* Creates the image for the fractal */
static void	create_image(t_fractol *fractol)
{
	fractol->image = mlx_new_image(fractol->mlx_connection, WIDTH, HEIGHT);
	if (!fractol->image)
	{
		mlx_destroy_window(fractol->mlx_connection, fractol->window);
		mlx_destroy_display(fractol->mlx_connection);
		free(fractol->mlx_connection);
		malloc_error();
	}
	fractol->image_addr = mlx_get_data_addr(fractol->image,
			&fractol->img_bpp,
			&fractol->img_line,
			&fractol->img_endian);
}

/* Initializes the fractol structure */
void	fractol_init(t_fractol *fractol)
{
	fractol->mlx_connection = mlx_init();
	if (!fractol->mlx_connection)
		malloc_error();
	create_window(fractol);
	create_image(fractol);
	events_init(fractol);
	data_init(fractol);
	fractol->current_colour = WHITE;
}
