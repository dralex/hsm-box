/* -----------------------------------------------------------------------------
 * The Game Timer Box
 * -----------------------------------------------------------------------------
 *
 * The HAL on Arduino Uno: the speaker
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

#include "speaker.h"

#define START_DELAY_MS  100
#define US_IN_MS        1000UL
#define HALVES          2

void box_speaker_init(void)
{
	for (unsigned i = 0; i < cyb_speaker_count; i++) {
		pinMode(cyb_speaker_config[i].pin, OUTPUT);
		pinMode(cyb_speaker_config[i].powerPin, OUTPUT);
		digitalWrite(cyb_speaker_config[i].pin, LOW);
		digitalWrite(cyb_speaker_config[i].powerPin, LOW);
	}
}

void box_speaker_power(unsigned index, int on)
{
	if (index >= cyb_speaker_count) {
		return;
	}
	digitalWrite(cyb_speaker_config[index].powerPin, on ? HIGH : LOW);
	if (on) {
		delay(START_DELAY_MS);
	}
}

void box_speaker_tone(unsigned index, unsigned period_us, unsigned ms)
{
	int pin;
	unsigned long cycles;
	if (index >= cyb_speaker_count) {
		return;
	}
	if (period_us == 0) {
		delay(ms);
		return;
	}
	pin = cyb_speaker_config[index].pin;
	cycles = (unsigned long)ms * US_IN_MS / period_us;
	for (unsigned long i = 0; i < cycles; i++) {
		digitalWrite(pin, HIGH);
		delayMicroseconds(period_us / HALVES);
		digitalWrite(pin, LOW);
		delayMicroseconds(period_us / HALVES);
	}
}
