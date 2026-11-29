#ifndef _ESCAPE_H
#define _ESCAPE_H

typedef enum {
    CURSOR_UP = 'A',
    CURSOR_DOWN = 'B',
    CURSOR_FORWARD = 'C',
    CURSOR_BACK = 'D',
    CURSOR_NEXT_LINE = 'E',
    CURSOR_PREVIOUS_LINE = 'F',
    CURSOR_HORISONTAL_ABS = 'G',
    CURSOR_POSITION = 'H',
    ERASE_DATA = 'J',
    ERASE_LINE = 'K',
    // SCROLL_UP = 'S',
    // SCROLL_DOWN = 'T',
    SELECT_GRAPHIC_RENDITION = 'm',
    SAVE_CURSOR_POSITION = 's',
    RESTORE_CURSOR_POSITION = 'u',
} EscapeMode;

#endif /* _ESCAPE_H */