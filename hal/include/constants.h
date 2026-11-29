/* -----------------------------------------------------------------------------
 * The Game Timer Box
 * -----------------------------------------------------------------------------
 * 
 * The players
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

#ifndef BOX_CONSTANTS_HEADER
#define BOX_CONSTANTS_HEADER

#define PLAYER_NONE   (-1)
#define PLAYER_RED    0
#define PLAYER_GREEN  1

/* The game times of the setup, s: 1, 3, 5 minutes, then 5-minute steps below an hour */
#define SETUP_TIME_MIN      (1 * 60)
#define SETUP_TIME_SHORT    (3 * 60)
#define SETUP_TIME_DEFAULT  (5 * 60)
#define SETUP_TIME_STEP     (5 * 60)
#define SETUP_TIME_LIMIT    (60 * 60)

#endif
