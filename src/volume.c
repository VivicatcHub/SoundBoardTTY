#include "header.h"

// The volume menu drives ALSA through `amixer` (package alsa-utils).

static int has_amixer(void)
{
    return system("command -v amixer >/dev/null 2>&1") == 0;
}

static int get_volume(void)
{
    FILE *fp = popen("amixer get Master 2>/dev/null"
        " | grep -o '[0-9]*%' | head -n1 | tr -d '%'", "r");
    char buffer[64];
    int volume = -1;

    if (fp == NULL)
        return -1;
    if (fgets(buffer, sizeof(buffer), fp) != NULL && buffer[0] != '\n')
        volume = atoi(buffer);
    pclose(fp);
    return volume;
}

static void draw_volume_menu(int highlight)
{
    int volume = get_volume();
    char volume_text[32] = "Volume: unknown";
    const char *choices[3] = {"[-]", volume_text, "[+]"};

    if (volume >= 0)
        snprintf(volume_text, sizeof(volume_text), "Volume: %d%%", volume);
    clear();
    mvprintw(0, MARGIN_LEFT, "Volume");
    for (int i = 0; i < 3; i++) {
        if (i == highlight)
            attron(A_REVERSE);
        mvprintw(MARGIN_TOP + i, MARGIN_LEFT, "%s", choices[i]);
        if (i == highlight)
            attroff(A_REVERSE);
    }
    refresh();
}

static void set_volume(const char *cmd)
{
    if (system(cmd) != 0)
        return;
}

void handle_volume(void)
{
    int highlight = 1;
    int ch = 0;

    if (!has_amixer()) {
        clear();
        show_message(0, "amixer not found: install alsa-utils to change "
            "the volume");
        return;
    }
    while (ch != 'q' && !(highlight == 1 && IS_ENTER(ch))) {
        if (ch == KEY_UP && highlight > 0)
            highlight--;
        if (ch == KEY_DOWN && highlight < 2)
            highlight++;
        if (ch == KEY_LEFT || (highlight == 0 && IS_ENTER(ch)))
            set_volume("amixer -q set Master 2%- >/dev/null 2>&1");
        if (ch == KEY_RIGHT || (highlight == 2 && IS_ENTER(ch)))
            set_volume("amixer -q set Master 2%+ >/dev/null 2>&1");
        draw_volume_menu(highlight);
        ch = getch();
    }
}
