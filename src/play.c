#include "header.h"
#include <mpv/client.h>

static int wait_end(mpv_handle *mpv)
{
    mpv_event *event;
    mpv_event_end_file *end;

    while (TRUE) {
        event = mpv_wait_event(mpv, -1);
        if (event->event_id == MPV_EVENT_SHUTDOWN)
            return NOERROR;
        if (event->event_id != MPV_EVENT_END_FILE)
            continue;
        end = event->data;
        return end->reason == MPV_END_FILE_REASON_ERROR ? ERROR : NOERROR;
    }
}

static int launch_sound(mpv_handle *mpv, const char *file_path,
    int is_ncurses)
{
    const char *cmd[] = {"loadfile", file_path, "replace", NULL};

    mpv_command_string(mpv, "stop");
    mpv_set_property_string(mpv, "video", "no");
    if (mpv_command(mpv, cmd) < 0) {
        if (!is_ncurses)
            fprintf(stderr, "sbtty: can't play the file %s\n", file_path);
        return ERROR;
    }
    if (is_ncurses)
        return NOERROR;
    if (wait_end(mpv) == ERROR) {
        fprintf(stderr, "sbtty: can't play the file %s\n", file_path);
        return ERROR;
    }
    return NOERROR;
}

int play_sound(const char *file_path, int is_ncurses)
{
    static mpv_handle *mpv = NULL;

    if (!mpv) {
        mpv = mpv_create();
        if (!mpv) {
            fprintf(stderr, "sbtty: can't create the mpv player\n");
            return ERROR;
        }
        if (mpv_initialize(mpv) < 0) {
            fprintf(stderr, "sbtty: can't initialize the mpv player\n");
            mpv_destroy(mpv);
            mpv = NULL;
            return ERROR;
        }
    }
    return launch_sound(mpv, file_path, is_ncurses);
}

static void key_gestion(int ch, int *highlight, Global_t *global)
{
    switch (ch) {
        case KEY_UP:
            *highlight =
                (*highlight > 0 ? *highlight - 1 : global->sound_displayed);
            break;
        case KEY_DOWN:
            *highlight =
                (*highlight < global->sound_displayed ? *highlight + 1 : 0);
            break;
        case 's':
            *highlight =
                search_program(global, highlight, "Select a sound to play");
            break;
        default:
            if (IS_ENTER(ch) && play_sound(global->selected.path, TRUE))
                show_message(global->sound_displayed + 2,
                    "Can't play this file");
    }
}

void handle_play_sound(Global_t *global)
{
    int highlight = 0;
    int ch = 0;

    global->search[0] = '\0';

    if (global->nb_sound == 0) {
        clear();
        show_message(0, "No sound yet: add one from the menu or with "
            "'sbtty --add'");
        return;
    }
    while (ch != 'q') {
        if (IS_ENTER(ch) && highlight == global->sound_displayed)
            return;
        key_gestion(ch, &highlight, global);
        draw_submenu("Select a sound to play", global, highlight);
        ch = getch();
    }
}
