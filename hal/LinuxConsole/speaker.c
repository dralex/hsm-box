/* -----------------------------------------------------------------------------
 * The Game Timer Box
 * -----------------------------------------------------------------------------
 *
 * The HAL on the Linux console: the speaker prints its notes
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

#include "speaker.h"

void box_speaker_init(void)
{
}

void box_speaker_power(unsigned index, int on)
{
	if (index < cyb_speaker_count) {
		printf("SPEAKER %s %s\n", cyb_speaker_ids[index], on ? "on" : "off");
	}
}

/* the rests are silent */
void box_speaker_tone(unsigned index, unsigned period_us, unsigned ms)
{
	if (index < cyb_speaker_count && period_us != 0) {
		printf("SPEAKER %s %u us %u ms\n", cyb_speaker_ids[index], period_us, ms);
	}
}
