/* -----------------------------------------------------------------------------
 * The Game Timer Box
 * -----------------------------------------------------------------------------
 *
 * The speaker driver: a square wave on a pin, the amplifier powered by another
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

#ifndef BOX_SPEAKER_HEADER
#define BOX_SPEAKER_HEADER

#ifdef __cplusplus
extern "C" {
#endif

/* An instance (cyb_parts.c) */
typedef struct {
    int pin;
    int powerPin;
} BoxSpeakerConfig;

extern const BoxSpeakerConfig cyb_speaker_config[];
extern const char *const cyb_speaker_ids[];
extern const unsigned cyb_speaker_count;

void box_speaker_init(void);
/* the amplifier powered: on waits for it to start */
void box_speaker_power(unsigned index, int on);
/* a square wave of period_us for ms, the period 0 a rest; blocks */
void box_speaker_tone(unsigned index, unsigned period_us, unsigned ms);

#ifdef __cplusplus
}
#endif

#endif
