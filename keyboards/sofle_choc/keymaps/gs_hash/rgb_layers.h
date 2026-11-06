#pragma once

// Named palette entries. RGB channels are scaled by the current RGB brightness.
enum led_color {
    LED_OFF = 0,
    LED_GREEN,
    LED_BLUE,
    LED_CYAN,
    LED_RED,
    LED_YELLOW,
    LED_MAGENTA,
    LED_WHITE,
};

static const uint8_t PROGMEM led_palette[][3] = {
    [LED_OFF]     = {  0,   0,   0},
    [LED_GREEN]   = {  0, 255,   0},
    [LED_BLUE]    = {  0,   0, 255},
    [LED_CYAN]    = {  0, 255, 255},
    [LED_RED]     = {255,   0,   0},
    [LED_YELLOW]  = {255, 255,   0},
    [LED_MAGENTA] = {255,   0, 255},
    [LED_WHITE]   = {255, 255, 255},
};

// Same LAYOUT positions as keymaps in keymap.c. Each layer is independent:
// LED_OFF means off, never inherit a color from a lower layer.
// Transparent/unused key positions start off; edit these maps to customize.
// The highest active layer wins: _FN1 > _SYM > _NAV > _BASE.
static const uint8_t PROGMEM layer_colors[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  ,    LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  ,
        LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  ,    LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  ,
        LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  ,    LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  ,
        LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_OFF    ,    LED_OFF    , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  ,
        LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  ,    LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN
    ),
    [_NAV] = LAYOUT(
        LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,    LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,
        LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,    LED_BLUE   , LED_BLUE   , LED_BLUE   , LED_BLUE   , LED_OFF    , LED_RED    ,
        LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,    LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_GREEN  , LED_OFF    , LED_OFF    ,
        LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,    LED_OFF    , LED_CYAN   , LED_CYAN   , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,
        LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,    LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF
    ),
    [_SYM] = LAYOUT(
        LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,    LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,
        LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_MAGENTA, LED_MAGENTA,    LED_YELLOW , LED_YELLOW , LED_YELLOW , LED_YELLOW , LED_YELLOW , LED_YELLOW ,
        LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_YELLOW , LED_YELLOW ,    LED_MAGENTA, LED_MAGENTA, LED_MAGENTA, LED_MAGENTA, LED_CYAN   , LED_CYAN   ,
        LED_WHITE  , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,    LED_OFF    , LED_MAGENTA, LED_MAGENTA, LED_MAGENTA, LED_MAGENTA, LED_YELLOW , LED_YELLOW ,
        LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,    LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF
    ),
    [_FN1] = LAYOUT(
        LED_RED    , LED_RED    , LED_RED    , LED_RED    , LED_RED    , LED_RED    ,    LED_RED    , LED_RED    , LED_RED    , LED_RED    , LED_RED    , LED_RED    ,
        LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,    LED_BLUE   , LED_BLUE   , LED_BLUE   , LED_OFF    , LED_OFF    , LED_OFF    ,
        LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,    LED_BLUE   , LED_BLUE   , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,
        LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,    LED_OFF    , LED_WHITE  , LED_OFF    , LED_YELLOW , LED_YELLOW , LED_OFF    , LED_OFF    ,
        LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    ,    LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF    , LED_OFF
    ),
};
