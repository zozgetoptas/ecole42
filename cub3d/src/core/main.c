/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:48:02 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:22:23 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_engine	engine;

	engine_reset(&engine);
	if (argc != 2)
		return (print_error("usage: ./cub3D <scene.cub>"));
	if (!has_cub_extension(argv[1]))
		return (print_error("scene filename must end with .cub"));
	if (!parse_manifest(&engine, argv[1]))
		return (engine_fail(&engine, engine.error));
	if (!graphics_start(&engine))
		return (engine_fail(&engine, engine.error));
	bind_events(&engine);
	render_frame(&engine);
	engine.last_tick = current_time_us();
	mlx_loop(engine.mlx);
	engine_release(&engine);
	return (0);
}
