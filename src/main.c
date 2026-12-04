#include "header.h"

static void set_color(int i, int highlight, int on)
{
    int pair = (i == ADD_SOUND ? 2 : (i == DEL_SOUND ? 3 : 4));

    if (on) {
        if (i == highlight)
            attron(A_REVERSE);
        attron(COLOR_PAIR(pair));
        return;
    }
    if (i == highlight)
        attroff(A_REVERSE);
    attroff(COLOR_PAIR(pair));
}

void draw_menu(int highlight)
{
    const char *choices[MAX_LINES] = {"Play a sound", "", "Add a sound",
        "Update a sound", "Delete a sound", "", "Volume", "Help", "Quit"};

    mvprintw(1, MARGIN_LEFT, "SoundBoardTTY");
    for (int i = 0; i < MAX_LINES; i++) {
        set_color(i, highlight, TRUE);
        mvprintw(MARGIN_TOP + i, MARGIN_LEFT, "%s", choices[i]);
        set_color(i, highlight, FALSE);
    }
    refresh();
}

static void print_help(void)
{
    const char *lines[] = {"Keys:",
        "  Up / Down   Move in the menus",
        "  Enter       Select",
        "  s           Search a sound by name (in a sound list)",
        "  q           Go back / quit",
        "  Left / Right  Change the volume (in the volume menu)", "",
        "Command line: sbtty --help", "",
        "Sounds are saved in ~/" SOUNDS_FILE, NULL};

    clear();
    mvprintw(0, MARGIN_LEFT, "Help");
    for (int i = 0; lines[i]; i++)
        mvprintw(MARGIN_TOP + i, MARGIN_LEFT, "%s", lines[i]);
    refresh();
    getch();
}

static int call_functions(Global_t *global, int highlight)
{
    switch (highlight) {
        case PLAY_SOUND:
            handle_play_sound(global);
            break;
        case ADD_SOUND:
            handle_add_sound(global);
            break;
        case UPD_SOUND:
            handle_update_sound(global);
            break;
        case DEL_SOUND:
            handle_delete_sound(global);
            break;
        case VOLUME:
            handle_volume();
            break;
        case HELP:
            print_help();
            break;
        case QUIT:
            return FALSE;
    }
    return TRUE;
}

static int key_gestion(int ch, Global_t *global, int *hl)
{
    switch (ch) {
        case KEY_UP:
            *hl = (*hl > 0 ? *hl - 1 : MAX_LINES - 1);
            *hl = ((*hl == 1 || *hl == 5) ? *hl - 1 : *hl);
            break;
        case KEY_DOWN:
            *hl = (*hl < MAX_LINES - 1 ? *hl + 1 : 0);
            *hl = ((*hl == 1 || *hl == 5) ? *hl + 1 : *hl);
            break;
        case 'q':
            return FALSE;
        default:
            if (IS_ENTER(ch))
                return call_functions(global, *hl);
    }
    return TRUE;
}

static void launch_ncurses(Global_t *global)
{
    int highlight = 0;

    initscr();
    start_color();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_RED, COLOR_BLACK);
    init_pair(4, COLOR_WHITE, COLOR_BLACK);
    do {
        clear();
        draw_menu(highlight);
    } while (key_gestion(getch(), global, &highlight));
    endwin();
}

int main(int ac, char **av)
{
    static Global_t global = {0};
    const char *home = getenv("HOME");

    setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "C");
    snprintf(global.sounds_file_path, sizeof(global.sounds_file_path),
        "%s/%s", home ? home : ".", SOUNDS_FILE);
    read_sounds(&global);
    if (ac == 1) {
        launch_ncurses(&global);
        return NOERROR;
    }
    return flag_gestion(ac, av, &global);
}
