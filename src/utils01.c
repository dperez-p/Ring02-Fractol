/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils01.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 15:49:58 by dperez-p          #+#    #+#             */
/*   Updated: 2025/10/23 15:39:05 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

/* Display instructions for using the program */
void	instructions(void)
{
	ft_printf("\nWelcome to the fract-ol program!\n");
	ft_printf("Here are some instructions to help you get started:\n");
	ft_printf("Press W, A, S, D or arrows to move the view.\n");
	ft_printf("To zoom in: Scroll mouse wheel up.\n");
	ft_printf("To zoom out: Scroll mouse wheel down.\n");
	ft_printf("Press '+' to increase iterations.\n");
	ft_printf("Press '-' to decrease iterations.\n");
	ft_printf("Press 'Space' to change the color scheme of the fractal.\n");
	ft_printf("To rotate Julia: Mouse left or right click.\n");
	ft_printf("Press 'ESC' to exit the program.\n");
	ft_printf("Try: <./fractal julia -0.4 +0.6>\n");
	ft_printf("Or: <./fractol julia -0.835 - 0.2321>\n");
	ft_printf("\nAttempting to maximize zoom in/out will lose to the abyss!\n");
}

/* Handle memory allocation errors */
void	malloc_error(void)
{
	perror("Error allocating memory");
	exit(EXIT_FAILURE);
}

/* Zoom in on the fractal centered around the mouse position */
void	zoom_in(t_fractol *fractol, double mouse_r, double mouse_i)
{
	double	zoom_factor;

	zoom_factor = 0.95;
	fractol->shift_r += (mouse_r - fractol->shift_r) * (1 - zoom_factor);
	fractol->shift_i += (mouse_i - fractol->shift_i) * (1 - zoom_factor);
	fractol->zoom *= zoom_factor;
}

/* Zoom out from the fractal centered around the mouse position */
void	zoom_out(t_fractol *fractol, double mouse_r, double mouse_i)
{
	double	zoom_factor;

	zoom_factor = 1.05;
	fractol->shift_r += (mouse_r - fractol->shift_r) * (1 - zoom_factor);
	fractol->shift_i += (mouse_i - fractol->shift_i) * (1 - zoom_factor);
	fractol->zoom *= zoom_factor;
}
