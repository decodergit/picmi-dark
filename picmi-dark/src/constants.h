/*
    SPDX-FileCopyrightText: 2015 Jakob Gruber <jakob.gruber@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef CONSTANTS_H
#define CONSTANTS_H

/* picmi-dark: the cursor highlight is drawn on top of the cells, so that it
   stays visible on filled cells too. Because it now sits above the cells, it
   must stay transparent for the mouse: every decoration item refuses mouse
   buttons explicitly (setEnabled(false) alone is not enough — see
   PixmapItem's constructor), otherwise it eats the clicks of the cell below. */
const int ZVALUE_HIGHLIGHT = 8;
const int ZVALUE_CELLFRAME = 0;
const int ZVALUE_STREAKFRAME = 0;
const int ZVALUE_DIVIDER = 3;
const int ZVALUE_CELLITEM = 7;
const int ZVALUE_BANNER = 7;
const int ZVALUE_STREAKTEXT = 7;
const int SECTION_SIZE = 5;

/* picmi-dark: flat colour of the area around the board. It matches the
   "background" element of the bundled dark theme (themes/picmi.svg); the
   stock version painted a photo wallpaper there instead. */
const char THEME_BACKGROUND_COLOR[] = "#171a21";

/* picmi-dark: colour of text drawn on top of the board (the "PAUSED"
   banner). Light, so that it stays readable on the dark theme. */
const char THEME_TEXT_COLOR[] = "#dfe6f5";

#endif // CONSTANTS_H
