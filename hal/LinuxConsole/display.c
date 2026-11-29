/* -----------------------------------------------------------------------------
 * The Game Timer Box
 * -----------------------------------------------------------------------------
 * 
 * The HAL on the Linux console: Display functions, printed
 *
 * Copyright (C) 2026 Alexey Fedoseev <aleksey@fedoseev.net>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 3 of the License, or (at your option) any later version.
 * 
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see https://www.gnu.org/licenses/
 *
 * ----------------------------------------------------------------------------- */

#include <stdio.h>

#include "cyb_timer.h"
#include "display.h"

#define MS_IN_SECOND 1000UL

void hal_display_init(void)
{
}

void hal_display_setup(int seconds)
{
	printf("hal_display_setup(%d)\n", seconds);
}

void hal_display_game_start(void)
{
	printf("hal_display_game_start()\n");
}

void hal_display_game(int red, int green, int player)
{
	printf("hal_display_game(%d, %d, %d) left %lu s\n", red, green, player,
	       hal_timer_left() / MS_IN_SECOND);
}

void hal_display_final_start(void)
{
	printf("hal_display_final_start()\n");
}

void hal_display_final(int red, int green)
{
	printf("hal_display_final(%d, %d)\n", red, green);
}

void hal_display_error(const char *text)
{
	printf("hal_display_error(\"%s\")\n", text);
}
