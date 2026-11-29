/* -----------------------------------------------------------------------------
 * The Game Timer Box
 * -----------------------------------------------------------------------------
 * 
 * The HAL: Display functions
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

#ifndef BOX_DISPLAY_HEADER
#define BOX_DISPLAY_HEADER

#ifdef __cplusplus
extern "C" {
#endif

void hal_display_init(void);
/* The setup screen: the game time */
void hal_display_setup(int seconds);
/* The screen of the start, shown while the start melody plays */
void hal_display_game_start(void);
/* The game screen: the time left, the times of the players, the active one */
void hal_display_game(int red, int green, int player);
/* The screen of the end, shown while the final melody plays */
void hal_display_final_start(void);
/* The final screen: the winner and the times */
void hal_display_final(int red, int green);
/* The error screen: the text on the second line */
void hal_display_error(const char *text);

#ifdef __cplusplus
}
#endif

#endif
