#include "header.h"

static void display_question(int line, const char *label, const char *str)
{
    mvprintw(MARGIN_TOP + line, MARGIN_LEFT,
        "%s (press Enter to keep '%s'):", label, str);
}

static int ask_path(Global_t *global, char **absolute_path)
{
    char path[MAX_PATH] = "";

    display_question(3, "New sound file path", global->selected.path);
    input_ncurses(path, MAX_PATH, 4);
    *absolute_path = NULL;
    if (path[0] == '\0')
        return TRUE;
    *absolute_path = get_absolute_path(path);
    if (*absolute_path)
        return TRUE;
    show_message(6, "File not found");
    return FALSE;
}

static void enter_function(Global_t *global)
{
    char name[MAX_NAME] = "";
    char type[MAX_TYPE] = "";
    char *absolute_path = NULL;
    int id = find_sound(global, global->selected.name);
    const char *error;

    clear();
    mvprintw(0, MARGIN_LEFT, "Update '%s'", global->selected.name);
    display_question(0, "New sound name", global->selected.name);
    input_ncurses(name, MAX_NAME, 1);
    if (!ask_path(global, &absolute_path))
        return;
    display_question(6, "New sound category", global->selected.type);
    input_ncurses(type, MAX_TYPE, 7);
    error = command_upd(id, &(NewSound_t) {name, absolute_path, type},
        global);
    free(absolute_path);
    if (error)
        show_message(9, error);
    else
        show_message(9, "Sound updated");
}

void handle_update_sound(Global_t *global)
{
    int id = 0;
    int ch = 0;

    global->search[0] = '\0';

    while (ch != 'q') {
        if (id == global->sound_displayed && IS_ENTER(ch))
            return;
        if (ch == KEY_UP)
            id = (id > 0 ? id - 1 : global->sound_displayed);
        if (ch == KEY_DOWN)
            id = (id < global->sound_displayed ? id + 1 : 0);
        if (IS_ENTER(ch))
            enter_function(global);
        if (ch == 's')
            id = search_program(global, &id, "Select a sound to update");
        draw_submenu("Select a sound to update", global, id);
        ch = getch();
    }
}
