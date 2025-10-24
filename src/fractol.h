/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/28 10:50:56 by dperez-p          #+#    #+#             */
/*   Updated: 2025/10/23 17:32:06 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include "../Libft_Complete/ft_libft/libft.h"
# include "../Libft_Complete/ft_printf/ft_printf.h"
# include "../Libft_Complete/ft_get_next_line/get_next_line.h"
# include "../minilibx-linux/mlx.h"
# include <math.h>
# include <X11/keysym.h>
# include <X11/X.h>

/*Window dimension*/
# define WIDTH	1000
# define HEIGHT	1000

/* Colours */
# define BLACK			0x000000
# define WHITE			0xFFFFFF
# define GREEN			0x00FF00
# define BLUE			0x0000FF
# define MAGENTA		0xFF00FF
# define LIME			0xCCFF00
# define ORANGE			0xFF6600
# define PURPLE			0x9932CC
# define AQUA			0x33CCCC
# define PINK			0xFF66B2
# define ELECTRIC		0x0066FF
# define LIGHTENING		0x00CCFF
# define LAVA			0xFF3300
# define YELLOW			0xFFFF00
# define PASTELYELLOW	0xFFFF99
# define PASTELPINK		0xFFB6C1

/*Data struct to render the image*/
typedef struct s_fractol
{
	char	*tittle;
	void	*mlx_connection;
	void	*window;
	void	*image;
	char	*image_addr;
	int		img_bpp;
	int		img_line;
	int		img_endian;
	double	cmplx_r;
	double	cmplx_i;
	double	hypotenuse;
	int		iterations;
	double	shift_r;
	double	shift_i;
	double	zoom;
	int		current_colour;
	double	julia_r;
	double	julia_i;
}	t_fractol;

/*Data struct to scale a map*/
typedef struct s_map_coords
{
	double	unscaled_num;
	double	new_min;
	double	new_max;
	double	old_min;
	double	old_max;
}	t_map_coords;

/*Complex number struct*/
typedef struct s_complex
{
	double	r;
	double	i;
}	t_complex;

/* Complex operations prototypes */
t_complex	square_complex(t_complex z);
t_complex	sum_complex(t_complex z1, t_complex z2);

/*Initialization*/
void		fractol_init(t_fractol *fract);

/*Render*/
void		fractol_render(t_fractol *fract);
int			blend_colours(int colour1, int colour2, double t);
void		colour_shift(t_fractol *fract);

/* Events */
int			handle_key(int keysym, t_fractol *fractol);
int			handle_mouse(int button, int x, int y, t_fractol *fractol);
int			clean_exit(t_fractol *fractol);
void		instructions(void);

/* Utility functions */
double		map(t_map_coords coords);
double		atod(char *str);
void		malloc_error(void);
void		zoom_in(t_fractol *fractol, double mouse_r, double mouse_i);
void		zoom_out(t_fractol *fractol, double mouse_r, double mouse_i);

#endif