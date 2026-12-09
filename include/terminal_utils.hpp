#pragma once
#include <termios.h>
#include <unistd.h>
#include <iostream>

void disableRawMode();

void enableRawMode();

void hideCursor();

void showCursor();

struct AlternateScreen {
    AlternateScreen();

    ~AlternateScreen();
};