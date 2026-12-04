#include "header.h"

static void enter_delete_sound(Global_t *global)
{
    const char *error =
        command_del(find_sound(global, global->selected.name), global);

    show_message(global->sound_displayed + 2, error ? error : "Sound deleted");
}

void handle_delete_sound(Global_t *global)
{
    int id = 0;
    int ch = 0;

    global->search[0] = '\0';

    while (ch != 'q') {
        if (IS_ENTER(ch)) {
            if (id != global->sound_displayed)
                enter_delete_sound(global);
            return;
        }
        if (ch == KEY_UP)
            id = (id > 0 ? id - 1 : global->sound_displayed);
        if (ch == KEY_DOWN)
            id = (id < global->sound_displayed ? id + 1 : 0);
        if (ch == 's')
            id = search_program(global, &id, "Select a sound to delete");
        draw_submenu("Select a sound to delete", global, id);
        ch = getch();
    }
}
