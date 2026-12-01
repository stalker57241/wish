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

void cursor_up(char** psequence);
void cursor_down(char** psequence);
void cursor_forward(char** psequence);
void cursor_back(char** psequence);
void cursor_next_line(char** psequence);
void cursor_previous_line(char** psequence);
void cursor_horizontal_abs(char** psequence);
void cursor_position(char** psequence);
void erase_data(char** psequence);
void erase_line(char** psequence);
void select_graphic_rendition(char** psequence);
void save_cursor_position(char** psequence);
void restore_cursor_position(char** psequence);

#endif /* _ESCAPE_H */