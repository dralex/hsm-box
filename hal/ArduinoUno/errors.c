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

#include <Arduino.h>
#include <stddef.h>

#include "constants.h"
#include "display.h"
#include "errors.h"
#include "light.h"
#include "sm.h"

#define BLINK_PERIOD 1000UL

/* The texts of the CYB_ERR_* codes of the dispatcher */
static const char *const error_texts[] = {"unknown", "too deep", "nested dispatch",
                                          "no true branch"};
#define ERROR_TEXTS (sizeof(error_texts) / sizeof(error_texts[0]))

static int failed;
static unsigned long blink_start;

static void on_error(CybHsm *const me, int code)
{
	(void)(me);
	hal_display_error(error_texts[code > 0 && (size_t)code < ERROR_TEXTS ? code : 0]);
	hal_led_light(PLAYER_RED, 1);
	hal_led_light(PLAYER_GREEN, 0);
	// the box stops: the timer and the buttons dispatch nothing more
	the_sm_finished = 1;
	failed = 1;
	blink_start = millis();
}

void hal_errors_init(void)
{
	failed = 0;
	CybHsm_on_error = &on_error;
}

void hal_errors_blink(void)
{
	if (failed && millis() - blink_start >= BLINK_PERIOD) {
		blink_start += BLINK_PERIOD;
		hal_led_toggle(PLAYER_RED);
		hal_led_toggle(PLAYER_GREEN);
	}
}
