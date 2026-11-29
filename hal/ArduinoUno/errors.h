/* -----------------------------------------------------------------------------
 * The Game Timer Box
 * -----------------------------------------------------------------------------
 * 
 * The HAL on Arduino Uno: the errors of the dispatcher shown, the box stopped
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

#ifndef BOX_ERRORS_HEADER
#define BOX_ERRORS_HEADER

#ifdef __cplusplus
extern "C" {
#endif

/* An error of the dispatcher: the error screen, the red LED, the box stops */
void hal_errors_init(void);
/* The loop action: both LEDs blink after an error */
void hal_errors_blink(void);

#ifdef __cplusplus
}
#endif

#endif
