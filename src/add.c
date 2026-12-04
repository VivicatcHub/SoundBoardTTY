#include "header.h"

static void remove_last_char(char *buffer, size_t *pos)
{
    while (*pos > 0) {
        (*pos)--;
        if (((unsigned char) buffer[*pos] & 0xC0) != 0x80)
            break;
    }
    buffer[*pos] = '\0';
}

void input_ncurses(char *buffer, size_t size, int begin)
{
    size_t pos = 0;
    int ch;

    buffer[0] = '\0';
    curs_set(1);
    move(MARGIN_TOP + begin, MARGIN_LEFT);
    for (ch = getch(); !IS_ENTER(ch); ch = getch()) {
        if (IS_BACKSPACE(ch))
            remove_last_char(buffer, &pos);
        if (ch >= 32 && ch <= 255 && ch != 127 && pos < size - 1) {
            buffer[pos] = ch;
            pos++;
            buffer[pos] = '\0';
        }
        mvprintw(MARGIN_TOP + begin, MARGIN_LEFT, "%s", buffer);
        clrtoeol();
        refresh();
    }
    curs_set(0);
}

static void handle_add_sound_type(Global_t *global, char *name,
    char *absolute_path)
{
    char type[MAX_TYPE] = "";
    const char *error;

    mvprintw(MARGIN_TOP + 6, MARGIN_LEFT, "Sound category (optional):");
    input_ncurses(type, sizeof(type), 7);
    error = command_add(name, absolute_path, type, global);
    if (error)
        show_message(9, error);
    else
        show_message(9, "Sound added");
}

void handle_add_sound(Global_t *global)
{
    char name[MAX_NAME] = "";
    char path[MAX_PATH] = "";
    char *absolute_path;

    clear();
    mvprintw(0, MARGIN_LEFT, "Add a sound");
    mvprintw(MARGIN_TOP, MARGIN_LEFT, "Sound name:");
    input_ncurses(name, sizeof(name), 1);
    if (name[0] == '\0') {
        show_message(3, "Can't add a sound with no name");
        return;
    }
    mvprintw(MARGIN_TOP + 3, MARGIN_LEFT, "Sound file path:");
    input_ncurses(path, sizeof(path), 4);
    absolute_path = get_absolute_path(path);
    if (!absolute_path) {
        show_message(6, "File not found");
        return;
    }
    handle_add_sound_type(global, name, absolute_path);
    free(absolute_path);
}
