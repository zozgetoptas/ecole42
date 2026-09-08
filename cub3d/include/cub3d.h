/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:47:26 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 13:37:53 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stddef.h>
# include <sys/time.h>
# include "../minilibx-linux/mlx.h"

# define VIEW_WIDTH 960
# define VIEW_HEIGHT 600
# define TEX_NORTH 0
# define TEX_SOUTH 1
# define TEX_WEST 2
# define TEX_EAST 3
# define FLOOR_COLOR 0
# define CEILING_COLOR 1
# define KEY_ESCAPE 65307
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define EVENT_KEY_PRESS 2
# define EVENT_KEY_RELEASE 3
# define EVENT_FOCUS_OUT 10
# define EVENT_DESTROY 17
# define MASK_KEY_PRESS 1L
# define MASK_KEY_RELEASE 2L
# define MASK_FOCUS_CHANGE 2097152L
# define MOVE_SPEED 3.0
# define ROTATE_SPEED 1.8
# define FRAME_US 16000

typedef struct s_blob
{
	char	*data;
	size_t	length;
	size_t	capacity;
}	t_blob;

typedef struct s_lines
{
	char	**values;
	int		count;
}	t_lines;

typedef struct s_scene
{
	char	*texture_path[4];
	int		color[2];
	int		color_ready[2];
	char	**grid;
	int		width;
	int		height;
}	t_scene;

typedef struct s_camera
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_camera;

typedef struct s_image
{
	void	*handle;
	char	*pixels;
	int		bits_per_pixel;
	int		line_size;
	int		endian;
	int		width;
	int		height;
}	t_image;

typedef struct s_keys
{
	int	forward;
	int	backward;
	int	left;
	int	right;
	int	turn_left;
	int	turn_right;
}	t_keys;

typedef struct s_vec2
{
	double	x;
	double	y;
}	t_vec2;

typedef struct s_beam
{
	double	dir_x;
	double	dir_y;
	double	delta_x;
	double	delta_y;
	double	side_x;
	double	side_y;
	double	distance;
	double	wall_x;
	int		cell_x;
	int		cell_y;
	int		step_x;
	int		step_y;
	int		side;
	int		face;
}	t_beam;

typedef struct s_slice
{
	int		top;
	int		bottom;
	int		texture_x;
	double	texture_step;
	double	texture_pos;
}	t_slice;

typedef struct s_engine
{
	void		*mlx;
	void		*window;
	t_image		frame;
	t_image		wall[4];
	t_scene		scene;
	t_camera	camera;
	t_keys		keys;
	long		last_tick;
	const char	*error;
}	t_engine;

typedef struct s_parser
{
	t_engine	*engine;
	t_lines		lines;
	int			map_start;
	int			players;
}	t_parser;

size_t	ft_strlen(const char *text);
int		ft_strncmp(const char *left, const char *right, size_t length);
char	*ft_strdup(const char *text);
char	*ft_strndup(const char *text, size_t length);
int		ft_is_space(char value);
char	*ft_skip_space(char *text);
void	ft_bzero(void *memory, size_t length);
void	ft_memcpy(void *target, const void *source, size_t length);
void	free_string_array(char **values, int count);
int		print_error(const char *message);
int		has_cub_extension(const char *path);
void	blob_reset(t_blob *blob);
void	blob_release(t_blob *blob);
int		blob_append(t_blob *blob, const char *data, size_t length);
int		lines_from_blob(t_parser *parser, const t_blob *blob);

void	engine_reset(t_engine *engine);
void	scene_release(t_scene *scene);
void	graphics_release(t_engine *engine);
void	engine_release(t_engine *engine);
int		engine_fail(t_engine *engine, const char *message);
int		engine_close(t_engine *engine);

int		document_load(t_parser *parser, const char *path);
void	document_free(t_lines *lines);
int		parse_manifest(t_engine *engine, const char *path);
int		parse_directives(t_parser *parser);
int		parse_texture(t_parser *parser, int slot, char *text);
int		parse_color(t_parser *parser, int slot, char *text);
int		map_line_candidate(const char *line);
int		map_symbol(char value);
int		map_build(t_parser *parser);
int		map_validate(t_parser *parser);
void	camera_place(t_camera *camera, int x, int y, char direction);

char	map_at(const t_scene *scene, int x, int y);
int		graphics_start(t_engine *engine);
int		image_create(t_engine *engine, t_image *image, int width, int height);
int		texture_load(t_engine *engine, t_image *image, char *path);
void	image_put_pixel(t_image *image, int x, int y, int color);
int		image_get_pixel(const t_image *image, int x, int y);

void	beam_prepare(t_engine *engine, t_beam *beam, int column);
void	beam_set_steps(t_engine *engine, t_beam *beam);
void	beam_walk(t_engine *engine, t_beam *beam);
void	beam_finish(t_engine *engine, t_beam *beam);
void	slice_prepare(t_beam *beam, t_slice *slice, t_image *texture);
int		wall_tone(int color, double distance);
void	draw_wall_column(t_engine *engine, t_beam *beam, int column);
void	paint_background(t_engine *engine);
void	draw_feature_overlay(t_engine *engine);
void	render_frame(t_engine *engine);
int		render_expose(t_engine *engine);

int		key_press(int keycode, t_engine *engine);
int		key_release(int keycode, t_engine *engine);
int		movement_allowed(const t_scene *scene, double x, double y);
void	move_camera(t_engine *engine, double elapsed);
void	rotate_camera(t_engine *engine, double elapsed);
long	current_time_us(void);
int		engine_tick(t_engine *engine);
void	bind_events(t_engine *engine);

#endif
