/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clock.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:48:07 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 12:22:56 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

long	current_time_us(void)
{
	struct timeval	now;

	if (gettimeofday(&now, NULL) < 0)
		return (0);
	return (now.tv_sec * 1000000L + now.tv_usec);
}

int	engine_tick(t_engine *engine)
{
	long	now;
	double	elapsed;

	now = current_time_us();
	if (now == 0 || now - engine->last_tick < FRAME_US)
		return (0);
	elapsed = (now - engine->last_tick) / 1000000.0;
	if (elapsed > 0.05)
		elapsed = 0.05;
	engine->last_tick = now;
	rotate_camera(engine, elapsed);
	move_camera(engine, elapsed);
	render_frame(engine);
	return (0);
}
