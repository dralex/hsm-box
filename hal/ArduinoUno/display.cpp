/* -----------------------------------------------------------------------------
 * The Game Timer Box
 * -----------------------------------------------------------------------------
 * 
 * The HAL on Arduino Uno: Display functions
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
#include <Wire.h>
#include <LCD_I2C.h>
#include <stdio.h>

#include "constants.h"
#include "cyb_timer.h"
#include "display.h"

#define LCD_DEVICE       0x27
#define LCD_COLUMNS      16
#define LCD_ROWS         2
#define MS_IN_SECOND     1000UL
#define SECONDS_COLUMN   11

enum Screen { SCREEN_NONE, SCREEN_SETUP, SCREEN_GAME_START, SCREEN_GAME, SCREEN_FINAL_START,
              SCREEN_FINAL, SCREEN_ERROR };

static LCD_I2C lcd(LCD_DEVICE, LCD_COLUMNS, LCD_ROWS);
static Screen screen = SCREEN_NONE;

static void time_to_buffer(char* buffer, size_t size, int sec)
{
	snprintf(buffer, size, "%02d:%02d", sec / 60, sec % 60);
}

// The screen is cleared when another one was shown; true then
static bool show(Screen next)
{
	if (screen == next) {
		return false;
	}
	screen = next;
	lcd.clear();
	return true;
}

void hal_display_init(void)
{
	lcd.begin();
	lcd.backlight();
	lcd.clear();
	lcd.print("Game Timer Box");
	screen = SCREEN_NONE;
}

void hal_display_setup(int seconds)
{
	char buffer[sizeof("mm:ss")];
	if (show(SCREEN_SETUP)) {
		lcd.setCursor(0, 1);
		lcd.print("Press 'OK'");
	}
	time_to_buffer(buffer, sizeof(buffer), seconds);
	lcd.setCursor(0, 0);
	lcd.print("SETUP  ");
	lcd.print(buffer);
	lcd.print(" min");
}

void hal_display_game_start(void)
{
	show(SCREEN_GAME_START);
	lcd.setCursor(0, 0);
	lcd.print("Starting MATCH..");
}

void hal_display_game(int red, int green, int player)
{
	char buffer[sizeof("mm:ss")];
	show(SCREEN_GAME);
	time_to_buffer(buffer, sizeof(buffer), (int)(hal_timer_left() / MS_IN_SECOND));
	lcd.setCursor(0, 0);
	lcd.print(player == PLAYER_RED ? "RED  " : "Red  ");
	lcd.print(buffer);
	lcd.print(player == PLAYER_GREEN ? " GREEN" : " Green");
	lcd.setCursor(0, 1);
	time_to_buffer(buffer, sizeof(buffer), red);
	lcd.print(buffer);
	lcd.setCursor(SECONDS_COLUMN, 1);
	time_to_buffer(buffer, sizeof(buffer), green);
	lcd.print(buffer);
}

void hal_display_final_start(void)
{
	show(SCREEN_FINAL_START);
	lcd.setCursor(0, 0);
	lcd.print("MATCH is OVER!!!");
}

void hal_display_final(int red, int green)
{
	char buffer[sizeof("mm:ss")];
	show(SCREEN_FINAL);
	lcd.setCursor(0, 0);
	if (red > green) {
		lcd.print("RED WON!!!");
	} else if (green > red) {
		lcd.print("GREEN WON!!!");
	} else {
		lcd.print("TIE!!!");
	}
	lcd.setCursor(0, 1);
	lcd.print("R");
	time_to_buffer(buffer, sizeof(buffer), red);
	lcd.print(buffer);
	lcd.print(" vs G");
	time_to_buffer(buffer, sizeof(buffer), green);
	lcd.print(buffer);
}

void hal_display_error(const char* text)
{
	// every error is shown anew
	screen = SCREEN_ERROR;
	lcd.clear();
	lcd.setCursor(0, 0);
	lcd.print("Error:");
	lcd.setCursor(0, 1);
	lcd.print(text);
}
