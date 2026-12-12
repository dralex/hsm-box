/* -----------------------------------------------------------------------------
 * The Game Timer Box
 * -----------------------------------------------------------------------------
 *
 * The HAL on Arduino Uno: Buttons functions, the KEY_* events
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

#include "buttons.h"
#include "cyb_config.h"
#include "sm.h"

/* The pins of the buttons, set by the diagram, and their events */
static const struct {
	uint8_t pin;
	CybSignal signal;
} buttons[] = {{BOX_PIN_BUTTON_RED, KEY_RED_SIG}, {BOX_PIN_BUTTON_GREEN, KEY_GREEN_SIG},
               {BOX_PIN_BUTTON_OK, KEY_OK_SIG}, {BOX_PIN_BUTTON_LEFT, KEY_LEFT_SIG},
               {BOX_PIN_BUTTON_RIGHT, KEY_RIGHT_SIG}};
#define BUTTONS (sizeof(buttons) / sizeof(buttons[0]))

static int button_states[BUTTONS];
static uint32_t button_times[BUTTONS];

void hal_buttons_init(void)
{
	for (size_t i = 0; i < BUTTONS; i++) {
		pinMode(buttons[i].pin, INPUT);
		button_times[i] = 0;
		button_states[i] = 0;
	}
}

void hal_buttons_scan(void)
{
	uint32_t ms = millis();
	for (size_t i = 0; i < BUTTONS; i++) {
		int state = digitalRead(buttons[i].pin) == HIGH;
		// A change counts when the previous one is older than the bounce
		if (state != button_states[i] && ms - button_times[i] >= BOX_BUTTON_DEBOUNCE_MS) {
			button_states[i] = state;
			button_times[i] = ms;
			if (state && !the_sm_finished) {
				SIGNAL_DISPATCH(&the_sm, buttons[i].signal);
			}
		}
	}
}
