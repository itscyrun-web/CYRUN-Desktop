#include <3ds.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef enum {
    APP_DESKTOP = 0,
    APP_NOTEPAD,
    APP_CALCULATOR,
    APP_ABOUT
} AppScreen;

static PrintConsole topScreen;
static PrintConsole bottomScreen;
static AppScreen currentApp = APP_DESKTOP;
static bool startMenuOpen = false;
static char noteText[256] = "Your notes will appear here.";

static void drawTop(void) {
    consoleSelect(&topScreen);
    consoleClear();
    printf("\x1b[1;1HCYRUN DESKTOP");
    printf("\x1b[3;1H--------------------------------");
    printf("\x1b[5;1HWelcome to your 2DS XL desktop!");
    printf("\x1b[7;1HBuild 0.1 - First boot");
    printf("\x1b[9;1HTouch the icons on the lower screen.");
    printf("\x1b[11;1HPress START to exit.");
    printf("\x1b[26;1H CYRUN DESKTOP  |  3DS HOMEbrew");
}

static void drawDesktop(void) {
    consoleSelect(&bottomScreen);
    consoleClear();
    printf("\x1b[1;1H+--------------------------------+");
    printf("\x1b[2;1H|          MY DESKTOP             |");
    printf("\x1b[3;1H+--------------------------------+");
    printf("\x1b[5;2H[ NOTEPAD ]");
    printf("\x1b[6;2HWrite a note");
    printf("\x1b[5;22H[ CALC ]");
    printf("\x1b[6;22HCalculator");
    printf("\x1b[9;2H[ ABOUT ]");
    printf("\x1b[10;2HSystem info");
    printf("\x1b[24;1H+--------------------------------+");
    printf("\x1b[25;1H[ START ]                      v");
    if (startMenuOpen) {
        printf("\x1b[16;2H+----------------------+");
        printf("\x1b[17;2H|       START MENU     |");
        printf("\x1b[18;2H| 1. Notepad           |");
        printf("\x1b[19;2H| 2. Calculator        |");
        printf("\x1b[20;2H| 3. About             |");
        printf("\x1b[21;2H+----------------------+");
    }
}

static void showNotepad(void) {
    SwkbdState keyboard;
    SwkbdButton button = SWKBD_BUTTON_NONE;
    char input[256];
    strncpy(input, noteText, sizeof(input) - 1);
    input[sizeof(input) - 1] = '\0';

    swkbdInit(&keyboard, SWKBD_TYPE_NORMAL, 2, sizeof(input) - 1);
    swkbdSetHintText(&keyboard, "Type a note...");
    button = swkbdInputText(&keyboard, input, sizeof(input));
    if (button == SWKBD_BUTTON_CONFIRM) {
        strncpy(noteText, input, sizeof(noteText) - 1);
        noteText[sizeof(noteText) - 1] = '\0';
    }
    swkbdExit();
}

static void showCalculator(void) {
    SwkbdState keyboard;
    char first[32] = "12";
    char second[32] = "3";
    double a, b;
    consoleSelect(&bottomScreen);
    consoleClear();
    printf("CYRUN CALCULATOR\n\n");
    printf("Enter first number with the keyboard.\n");
    swkbdInit(&keyboard, SWKBD_TYPE_NUMPAD, 2, 15);
    if (swkbdInputText(&keyboard, first, sizeof(first)) != SWKBD_BUTTON_CONFIRM) {
        swkbdExit();
        currentApp = APP_DESKTOP;
        return;
    }
    printf("Enter second number.\n");
    if (swkbdInputText(&keyboard, second, sizeof(second)) != SWKBD_BUTTON_CONFIRM) {
        swkbdExit();
        currentApp = APP_DESKTOP;
        return;
    }
    swkbdExit();
    a = strtod(first, NULL);
    b = strtod(second, NULL);
    consoleSelect(&bottomScreen);
    consoleClear();
    printf("CYRUN CALCULATOR\n\n");
    printf("%.4g + %.4g = %.4g\n\n", a, b, a + b);
    printf("Tap anywhere to return.");
}

static void drawNotepad(void) {
    consoleSelect(&bottomScreen);
    consoleClear();
    printf("CYRUN NOTEPAD\n");
    printf("--------------------------------\n");
    printf("%s\n\n", noteText);
    printf("Tap the lower screen to edit.\n");
    printf("Press B to return to desktop.");
}

static void drawAbout(void) {
    consoleSelect(&bottomScreen);
    consoleClear();
    printf("ABOUT CYRUN DESKTOP\n");
    printf("--------------------------------\n");
    printf("Version: 0.1 First boot\n");
    printf("Device: Nintendo 3DS family\n");
    printf("Designed for: New Nintendo 2DS XL\n\n");
    printf("A mini desktop experience made\n");
    printf("especially for your handheld.\n\n");
    printf("Press B to return.");
}

int main(void) {
    gfxInitDefault();
    consoleInit(GFX_TOP, &topScreen);
    consoleInit(GFX_BOTTOM, &bottomScreen);
    hidSetRepeatParameters(20, 5);

    while (aptMainLoop()) {
        hidScanInput();
        u32 keys = hidKeysDown();
        touchPosition touch;
        bool touched = (hidKeysHeld() & KEY_TOUCH) != 0;

        if (keys & KEY_START) break;

        if (currentApp == APP_DESKTOP) {
            if (touched) {
                hidTouchRead(&touch);
                if (touch.py >= 195 && touch.px < 100) {
                    startMenuOpen = !startMenuOpen;
                } else if (startMenuOpen && touch.py >= 128 && touch.py < 176) {
                    int choice = (touch.py - 128) / 16;
                    startMenuOpen = false;
                    if (choice == 0) currentApp = APP_NOTEPAD;
                    else if (choice == 1) currentApp = APP_CALCULATOR;
                    else currentApp = APP_ABOUT;
                } else if (!startMenuOpen && touch.py < 90) {
                    if (touch.px < 155) currentApp = APP_NOTEPAD;
                    else currentApp = APP_CALCULATOR;
                } else if (!startMenuOpen && touch.py >= 90 && touch.py < 155 && touch.px < 155) {
                    currentApp = APP_ABOUT;
                }
            }
            drawTop();
            drawDesktop();
        } else {
            drawTop();
            if (currentApp == APP_NOTEPAD) {
                drawNotepad();
                if (touched) showNotepad();
                if (keys & KEY_B) currentApp = APP_DESKTOP;
            } else if (currentApp == APP_CALCULATOR) {
                showCalculator();
                currentApp = APP_DESKTOP;
            } else if (currentApp == APP_ABOUT) {
                drawAbout();
                if (keys & KEY_B) currentApp = APP_DESKTOP;
            }
        }

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    gfxExit();
    return 0;
}
