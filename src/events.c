/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 12:34:55 by dperez-p          #+#    #+#             */
/*   Updated: 2025/10/23 15:45:56 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

/*Clean fractol and exit*/
int	clean_exit(t_fractol *fractol)
{
	if (fractol->image)
		mlx_destroy_image(fractol->mlx_connection, fractol->image);
	if (fractol->window)
		mlx_destroy_window(fractol->mlx_connection, fractol->window);
	if (fractol->mlx_connection)
	{
		mlx_destroy_display(fractol->mlx_connection);
		free(fractol->mlx_connection);
	}
	exit(EXIT_SUCCESS);
}

int	handle_key(int keysym, t_fractol *fractol)
{
	if (keysym == XK_Escape)
		clean_exit(fractol);
	else if (keysym == XK_Left || keysym == XK_a)
		fractol->shift_r += 0.1 * fractol->zoom;
	else if (keysym == XK_Right || keysym == XK_d)
		fractol->shift_r -= 0.1 * fractol->zoom;
	else if (keysym == XK_Up || keysym == XK_w)
		fractol->shift_i -= 0.1 * fractol->zoom;
	else if (keysym == XK_Down || keysym == XK_s)
		fractol->shift_i += 0.1 * fractol->zoom;
	else if (keysym == XK_KP_Add)
		fractol->iterations += 30;
	else if (keysym == XK_KP_Subtract)
		fractol->iterations -= 30;
	else if (keysym == XK_space)
		colour_shift(fractol);
	fractol_render(fractol);
	return (0);
}

/* Updates the Julia set parameters based on mouse clicks */
static int	julia_track(int button, int x, int y, t_fractol *fractol)
{
	if (button == Button1 || button == Button3)
	{
		fractol->julia_r = (map((t_map_coords){x, -2, +2, 0, WIDTH})
				* fractol->zoom) + fractol->shift_r;
		fractol->julia_i = (map((t_map_coords){y, +2, -2, 0, HEIGHT})
				* fractol->zoom) + fractol->shift_i;
		fractol_render(fractol);
	}
	return (0);
}

/* Handles mouse events for zooming and Julia set adjustments */
int	handle_mouse(int button, int x, int y, t_fractol *fractol)
{
	double	mouse_r;
	double	mouse_i;

	mouse_r = (map((t_map_coords){x, -2, +2, 0, WIDTH})
			* fractol->zoom) + fractol->shift_r;
	mouse_i = (map((t_map_coords){y, +2, -2, 0, HEIGHT})
			* fractol->zoom) + fractol->shift_i;
	if (!ft_strncmp(fractol->tittle, "Julia", 5))
		julia_track(button, x, y, fractol);
	if (button == Button4)
		zoom_in(fractol, mouse_r, mouse_i);
	else if (button == Button5)
		zoom_out(fractol, mouse_r, mouse_i);
	fractol_render(fractol);
	return (0);
}
