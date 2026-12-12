/* -----------------------------------------------------------------------------
 * The Game Timer Box
 * -----------------------------------------------------------------------------
 *
 * The HAL on Arduino Uno: Audio functions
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

#include "audio.h"
#include "cyb_config.h"

#define START_DELAY     100

static const int notes_tab[] = {1911, 1702, 1516, 1431, 1275, 1136, 1012}; // BASS C-B
#define NOTES (sizeof(notes_tab) / sizeof(notes_tab[0]))

#define REST   -1
#define NOTE_C 0
#define NOTE_D 1
#define NOTE_E 2
#define NOTE_F 3
#define NOTE_G 4
#define NOTE_A 5
#define NOTE_B 6

// The pairs: a note, its length
static const int start_melody[] = {NOTE_C, 100, NOTE_G, 100, NOTE_A, 100,
                                   NOTE_G, 100, NOTE_A, 100, NOTE_B, 100};
static const int final_melody[] = {NOTE_E, 100, NOTE_F, 100, NOTE_F, 100,
                                   NOTE_E, 100, NOTE_G, 100, NOTE_C, 100};

static void play_note(size_t note_index, int length)
{
	for (int i = 0; i < length; i++) {
		digitalWrite(BOX_PIN_AUDIO, HIGH);
		delayMicroseconds(notes_tab[note_index]);
		digitalWrite(BOX_PIN_AUDIO, LOW);
		delayMicroseconds(notes_tab[note_index]);
	}
}

static void play_melody(const int* melody, size_t melody_size)
{
	for (size_t i = 0; i + 1 < melody_size; i += 2) {
		int note_index = melody[i];
		int note_length = melody[i + 1];
		if (note_index >= 0 && (size_t)note_index < NOTES) {
			play_note((size_t)note_index, note_length);
		} else {
			delay(note_length);
		}
		delay(note_length);
	}
}

static void power(int on)
{
	digitalWrite(BOX_PIN_AUDIO_POWER, on ? HIGH : LOW);
	if (on) {
		delay(START_DELAY);
	}
}

void hal_audio_init(void)
{
	pinMode(BOX_PIN_AUDIO, OUTPUT);
	pinMode(BOX_PIN_AUDIO_POWER, OUTPUT);
	digitalWrite(BOX_PIN_AUDIO, LOW);
}

void hal_audio_play_start(void)
{
	power(1);
	play_melody(start_melody, sizeof(start_melody) / sizeof(start_melody[0]));
	power(0);
}

void hal_audio_play_final(void)
{
	power(1);
	play_melody(final_melody, sizeof(final_melody) / sizeof(final_melody[0]));
	power(0);
}
