/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:48:14 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:23:07 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	clear_keys(t_engine *engine)
{
	ft_bzero(&engine->keys, sizeof(t_keys));
	return (0);
}

void	bind_events(t_engine *engine)
{
	mlx_hook(engine->window, EVENT_KEY_PRESS, MASK_KEY_PRESS,
		key_press, engine);
	mlx_hook(engine->window, EVENT_KEY_RELEASE, MASK_KEY_RELEASE,
		key_release, engine);
	mlx_hook(engine->window, EVENT_FOCUS_OUT, MASK_FOCUS_CHANGE,
		clear_keys, engine);
	mlx_hook(engine->window, EVENT_DESTROY, 0, engine_close, engine);
	mlx_expose_hook(engine->window, render_expose, engine);
	mlx_loop_hook(engine->mlx, engine_tick, engine);
}
