/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoptas <ztoptas@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 15:48:20 by ztoptas           #+#    #+#             */
/*   Updated: 2026/09/02 13:07:45 by ztoptas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	set_key(t_keys *keys, int keycode, int state)
{
	if (keycode == KEY_W || keycode == 'W')
		keys->forward = state;
	else if (keycode == KEY_S || keycode == 'S')
		keys->backward = state;
	else if (keycode == KEY_A || keycode == 'A')
		keys->left = state;
	else if (keycode == KEY_D || keycode == 'D')
		keys->right = state;
	else if (keycode == KEY_LEFT)
		keys->turn_left = state;
	else if (keycode == KEY_RIGHT)
		keys->turn_right = state;
}

int	key_press(int keycode, t_engine *engine)
{
	if (keycode == KEY_ESCAPE)
		return (engine_close(engine));
	set_key(&engine->keys, keycode, 1);
	return (0);
}

int	key_release(int keycode, t_engine *engine)
{
	set_key(&engine->keys, keycode, 0);
	return (0);
}
