#include "header.h"

void show_message(int line, const char *message)
{
    mvprintw(MARGIN_TOP + line, MARGIN_LEFT, "%s", message);
    clrtoeol();
    mvprintw(MARGIN_TOP + line + 1, MARGIN_LEFT, "Press any key to continue");
    refresh();
    getch();
}

static void display_back(Global_t *global, int highlight)
{
    if (highlight == global->sound_displayed)
        attron(A_REVERSE);
    mvprintw(MARGIN_TOP + global->sound_displayed, MARGIN_LEFT, "Back");
    if (highlight == global->sound_displayed)
        attroff(A_REVERSE);
    refresh();
}

static void print_cut(int y, int x, const char *str)
{
    if (x < COLS)
        mvaddnstr(y, x, str, COLS - x - 1);
}

static void draw_line(Global_t *global, int i)
{
    int y = MARGIN_TOP + global->sound_displayed;

    mvprintw(y, MARGIN_LEFT, "- ");
    print_cut(y, MARGIN_LEFT + 2, global->sounds[i].name);
    print_cut(y, MARGIN_LEFT + MAX_NAME + 2, global->sounds[i].type);
    print_cut(y, MARGIN_LEFT + MAX_NAME + MAX_TYPE + 3, global->sounds[i].path);
}

void draw_submenu(const char *title, Global_t *global, int highlight)
{
    int len = strlen(global->search);

    global->sound_displayed = 0;
    clear();
    mvprintw(0, MARGIN_LEFT, "%s", title);
    attron(A_DIM);
    mvprintw(1, MARGIN_LEFT, "Enter: select  s: search  q: back");
    attroff(A_DIM);
    for (int i = 0; i < global->nb_sound; i++) {
        if (len != 0 && strncmp(global->sounds[i].name, global->search, len))
            continue;
        if (global->sound_displayed == highlight) {
            attron(A_REVERSE);
            global->selected = global->sounds[i];
        }
        draw_line(global, i);
        if (global->sound_displayed == highlight)
            attroff(A_REVERSE);
        global->sound_displayed++;
    }
    display_back(global, highlight);
}
