#include "header.h"

static void display_searching(Global_t *global, int highlight,
    const char *title)
{
    draw_submenu(title, global, highlight);
    mvprintw(MARGIN_TOP_SEARCH, MARGIN_LEFT, "%s%s", SEARCH_LABEL,
        global->search);
    refresh();
}

int search_program(Global_t *global, int *highlight, const char *title)
{
    int index = strlen(global->search);
    int ch = 0;

    *highlight = -1;
    curs_set(1);
    while (!IS_ENTER(ch)) {
        if (IS_BACKSPACE(ch) && index > 0) {
            index--;
            global->search[index] = '\0';
        }
        if (index < MAX_NAME - 1 && ch >= 32 && ch <= 126) {
            global->search[index] = ch;
            index++;
            global->search[index] = '\0';
        }
        if (ch == KEY_UP || ch == KEY_DOWN)
            break;
        display_searching(global, *highlight, title);
        ch = getch();
    }
    curs_set(0);
    draw_submenu(title, global, 0);
    return ch == KEY_UP ? global->sound_displayed : 0;
}
