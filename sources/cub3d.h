/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tdaniel- <tdaniel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/09 22:47:42 by alexa             #+#    #+#             */
/*   Updated: 2026/02/09 08:39:20 by tdaniel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "../libs/libft/libft.h"
# include "../libs/minilibx-linux/mlx.h"
# include <X11/X.h>
# include <X11/keysym.h>
# include <errno.h>
# include <fcntl.h>
# include <math.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/stat.h>
# include <sys/time.h>
# include <sys/types.h>
# include <unistd.h>

# ifndef BONUS
#  define BONUS 1
# endif

/*
DEFINES FOR WINDOW
*/
# define WIN_WIDTH 640
# define WIN_HEIGHT 480
# define TEX_SIZE 64
# define ANIMATION_SPEED 300

/*
DEFINES FOR PLAYER
*/
# define ROT_SPEED 0.02
# define MOVE_SPEED 0.05

/*
DEFINES FOR MINIMAP AND BONUS
*/
# define DOOR_USE_DISTANCE 2
# define MINIMAP_TILE_SIZE 8
# define MINIMAP_MARGIN 10
# define MINIMAP_BORDER_THICKNESS 3
# define WALL_GREY 0x00333333
# define FLOOR_LIGHT_GREY 0x00777777
# define OUT_OF_BOUNDS_BLACK 0x00000000
# define WHITE_OUTLINE 0x00FFFFFF
# define PLAYER_GREEN 0x0000FF00
# define DOOR_RED 0x00990000
# define DOOR_OPEN 0x00FF0000

/*
KEYCODES
*/
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_E 101
# define KEY_LEFT 65361
# define KEY_RIGHT 65363

typedef enum e_returns
{
	SUCCESS = 0,
	FAILURE = 1,
	ERROR = 1
}				t_returns;

typedef enum e_parse_errors
{
	NO_NULL = 10,
	SO_NULL = 11,
	WE_NULL = 12,
	EA_NULL = 13,
	F_NULL = 14,
	C_NULL = 15,
	NO_OPEN = 16,
	SO_OPEN = 17,
	WE_OPEN = 18,
	EA_OPEN = 19,
	F_FORMAT = 20,
	C_FORMAT = 21,
	NO_EXTENSION = 22,
	SO_EXTENSION = 23,
	WE_EXTENSION = 24,
	EA_EXTENSION = 25,
	NO_COUNT = 26,
	SO_COUNT = 27,
	WE_COUNT = 28,
	EA_COUNT = 29,
	F_COUNT = 30,
	C_COUNT = 31
}				t_parse_errors;

/*//////////////////////////////////////////////
/////////////////  STRUCTS  ////////////////////
//////////////////////////////////////////////*/
/* escape norm for drawer */
typedef struct s_drawer
{
	int			x;
	int			y;
	int			height;
	int			width;
}				t_drawer;

typedef struct s_keys
{
	int			w;
	int			a;
	int			s;
	int			d;
	int			e;
	int			left;
	int			right;
}				t_keys;

typedef struct s_ray
{
	double		camera_x;
	double		ray_dir_x;
	double		ray_dir_y;
	int			map_x;
	int			map_y;
	double		delta_x;
	double		delta_y;
	double		side_x;
	double		side_y;
	int			step_x;
	int			step_y;
	int			hit;
	int			side;
	double		perp_dist;
}				t_ray;

typedef struct s_slice
{
	int			line_h;
	int			draw_start;
	int			draw_end;
	double		wall_x;
	int			tex_x;
	double		tex_step;
	double		tex_pos;
}				t_slice;

/*
char	*mlx_get_data_addr(void *img_ptr,
int *bits_per_pixel, int *size_line, int *endian)
need all for mlx calls
*/
typedef struct s_img
{
	void		*img;
	char		*addr;
	int			bpp;
	int			line_len;
	int			endian;
	int			width;
	int			height;
}				t_img;

// struct for validation of dupes in NO...
typedef struct s_flags
{
	int			no_count;
	int			so_count;
	int			we_count;
	int			ea_count;
	int			f_count;
	int			c_count;
	int			elements_count;
	int			player_count;
}				t_flags;

// map_copy; // for later flood fill
typedef struct s_map
{
	char		**map;
	char		**map_copy;
	int			map_height;
	int			map_width;
}				t_map;

typedef struct s_textures
{
	char		*north;
	char		*south;
	char		*east;
	char		*west;
	char		*floor_hex;
	char		*ceiling_hex;
	int			floor_color;
	int			ceiling_color;
	t_img		no_tex;
	t_img		so_tex;
	t_img		we_tex;
	t_img		ea_tex;
	t_img		door_tex;
	t_img		door_tex2;
}				t_textures;

/*
start_x / start_y → where you are
dir_x / dir_y → where you look - component of view direction
plane_x / plane_y → how wide you see
move_speed → how fast you walk per frame
rot_speed → how fast you turn per frame (radians)

plane 	// Camera plane: perpendicular to dir vector
	// Controls field of view (≈ 0.66 for ~66° FOV)
*/
typedef struct s_player
{
	double		start_x;
	double		start_y;
	double		current_x;
	double		current_y;
	char		start_direction;
	double		dir_x;
	double		dir_y;
	double		plane_x;
	double		plane_y;
	double		move_speed;
	double		rot_speed;
}				t_player;

typedef struct s_game
{
	void		*mlx;
	void		*window;
	int			window_height;
	int			window_width;
	t_flags		flags;
	t_map		map;
	t_player	player;
	t_textures	textures;
	t_img		frame;
	t_keys		keys;
	t_drawer	draw;
}				t_game;

/////////////  door and etc bonus   ////////////////
int				check_map_chars_bonus(t_game *game);
void			enable_key_for_door(t_game *game);
void			attempt_use_door(t_game *game);
void			toggle_door(t_game *game, int x, int y);
bool			is_player_is_in_tile(t_game *game, int x, int y);

/////////////   minimap utils    ////////////////
int				is_floor_tile(char c);
void			tile_drawer(t_img *img, t_game *game, int color);

/////////////   minimap   ////////////////////
void			draw_minimap(t_game *game);
void			draw_minimap_border(t_game *game);
void			draw_minimap_tiles(t_game *game);
void			tiles_color_picker(t_game *game, char tile, int x, int y);
void			draw_minimap_player(t_game *game);

/////////////   raycast    ////////////////////
void			cast_and_draw_walls(t_game *game);
void			cast_one_column(t_game *game, int x);
t_img			*choose_tex_with_doors(t_game *game, t_ray *ray);
t_img			*choose_wall_texture(t_game *game, t_ray *ray);

/////////////   raycast textures  ////////////////////
void			calc_texture_x(t_game *game, t_ray *ray, t_img *tex,
					t_slice *s);
void			draw_textured_column(t_game *game, t_img *tex, t_slice *s,
					int x);
unsigned int	get_tex_pixel(t_img *tex, int x, int y);
bool			is_wall_tile(t_game *game, int x, int y);
long			get_time_ms(void);

/////////////   raycast utils  ////////////////////
void			init_ray_for_column(t_game *game, t_ray *ray, int x);
void			init_ray_steps(t_game *game, t_ray *ray);
void			run_dda_until_wall(t_game *game, t_ray *ray);
void			calc_perp_distance(t_game *game, t_ray *ray);
void			calc_wall_slice(t_game *game, t_ray *ray, t_slice *s);

/////////////   update player   ////////////////////
void			update_player(t_game *game);
bool			is_walkable(t_game *game, int possible_x, int possible_y);
void			attempt_move(t_game *game, double new_x, double new_y);
void			rotate_player(t_game *game, double angle);
void			movements_a_d_and_rotate(t_game *game);

////////////////   game render  //////////////
int				game_render(t_game *game);
void			draw_background(t_game *game);
void			put_pixel(t_img *img, int x, int y, int color);
int				init_frame(t_game *game);

////////////////   input   //////////////
void			listen_for_input(t_game *game);
int				handle_key_press(int char_key_code, t_game *game);
int				handle_key_release(int char_key_code, t_game *game);
int				handle_close_button(t_game *game);
int				handle_mouse_move(int x, int y, t_game *game);

///////////   main   /////////////////
void			print_controls(void);

////////////  start_mlx_and_textures   //////////////////
void			start_mlx(t_game *game);
int				load_xpm_texture(t_game *game, t_img *tex, char *path);
void			start_textures(t_game *game);

//////////// cleanup utils /////////////////////
int				quit_game(t_game *game, int code);
void			free_everything(t_game *game);
void			free_lines(char **lines);
void			clean_mlx(t_game *game);

////////////// init structs 2 //////////////////
void			init_flags_struct(t_flags *flags);
void			init_img_struct(t_img *img);
void			init_draw_struct(t_drawer *draw);

////////////// init structs //////////////////
t_game			*setup_structs_orchestrator(void);
void			init_game_struct(t_game *game);
void			init_map_struct(t_map *map);
void			init_textures_struct(t_textures *textures);
void			init_player_struct(t_player *player);

///////////// parse elements /////////////////
int				parse_elements_and_map_start(t_game *game, char **lines,
					int *map_start);
int				check_lines_start(char **lines);
void			count_elements(t_game *game, char **ar);
int				check_elements_count(t_game *game);
int				find_map_start(char **lines);

///////////// parse textures rgb /////////////////
int				check_rgb_format(char *ar);
int				handle_f_and_c_rgb(t_game *game);
int				fill_rgb_values(char **split, int values[3]);
int				fill_colors_in_struct(t_game *game, int f[3], int c[3]);
char			*set_text_path_rgb(char *ar);

////////////// parse textures utils ///////////////
int				textures_errors(int error_code);
int				parser_errors(int error_code);
int				check_extension(char *path, char *extension);
int				is_player_start(char indx, char next);
int				is_map_last(t_game *game, char **ar, int map_start);

/////////////// parse map ///////////////
int				parse_map_and_player_pos(t_game *game, char **lines,
					int map_start);
int				find_map_end(char **lines, int map_start);
int				is_file_clean_after_map(char **lines, int map_end_index);
int				copy_map_to_struct(t_game *game, char **lines, int map_start);

/////////////// parse map normalize ///////////////
int				normalize_map(t_game *game);
void			replace_whitespace_with_walls(char **map);
int				get_biggest_width(char **map);
int				pad_map_to_rectangle(t_game *game);
char			*create_padded_row(int width);

/////////////// parse map utils ///////////////
char			*ft_strdup_no_newline(const char *str);
int				is_map_rectangle(char **map, int map_height, int map_width);
int				check_map_chars(t_game *game);
int				find_player_pos(t_game *game);
void			set_player(t_game *game, int x, int y, char start_dir);

/////////////// parse  map validate ///////////////
int				make_map_copy(t_game *game);
int				copy_map_into_copy(t_game *game);
int				flood_fill_check(char **map, t_game *game, int y, int x);
int				validate_map_closed(t_game *game);

/////////////// parse textures ///////////////
void			set_textures(t_game *game, char **ar);
char			*set_text_path(char *ar);
int				check_textures_strings(t_game *game);
int				check_textures_open(t_game *game);
int				are_files_xpm(t_game *game);

/////////// parsing and validation ////////////
void			parsing_and_validation_orchestrator(t_game *game,
					char *map_name);
bool			does_map_exist_and_extension(char *map_name);
int				parse_map_info(t_game *game, char **lines);
void			init_player_direction(t_game *game);
void			init_player_camera_plane(t_player *player);

/////////// read map file ////////////
char			**read_all_lines(t_game *game, char *map_name);
int				count_lines(char *map_name);
bool			fill_lines(char *map_name, char **lines);

/////////////////////////////////
#endif
