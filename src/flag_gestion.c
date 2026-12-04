#include "header.h"

static int print_usage(FILE *stream, int code)
{
    fprintf(stream, "Usage: sbtty [option]\n\n"
        "Without option, opens the soundboard in the terminal.\n\nOptions:\n"
        "\t-h, --help\t\t\t\t\tShow this help message\n"
        "\t-a, --add [name] [path] *type*\t\t\tAdd a sound\n"
        "\t-u, --update [old_name] [name] [path] [type]\tUpdate a sound\n"
        "\t-d, --delete [name]\t\t\t\tDelete a sound\n"
        "\t-p, --play [name]\t\t\t\tPlay a sound\n"
        "\n[arg]: mandatory argument\n*arg*: optional argument\n"
        "With --update, pass \"\" to keep the current value.\n");
    return code;
}

static int fail(const char *error, const char *arg)
{
    if (arg)
        fprintf(stderr, "sbtty: %s: %s\n", error, arg);
    else
        fprintf(stderr, "sbtty: %s\n", error);
    return ERROR;
}

static int flag_a(int ac, char **av, Global_t *global)
{
    char *absolute_path;
    const char *type = (ac == 5 ? av[4] : "");
    const char *error;

    if (ac != 4 && ac != 5)
        return print_usage(stderr, ERROR);
    absolute_path = get_absolute_path(av[3]);
    if (!absolute_path)
        return fail("File not found", av[3]);
    error = command_add(av[2], absolute_path, type, global);
    if (!error)
        printf("Sound '%s' added with path '%s' in '%s' category\n", av[2],
            absolute_path, type);
    free(absolute_path);
    return error ? fail(error, NULL) : NOERROR;
}

static int flag_u(int ac, char **av, Global_t *global)
{
    int id;
    char *absolute_path = NULL;
    NewSound_t new_values = {NULL, NULL, NULL};
    const char *error;

    if (ac != 6)
        return print_usage(stderr, ERROR);
    id = find_sound(global, av[2]);
    if (id == -1)
        return fail("Sound not found", av[2]);
    if (av[4][0] != '\0') {
        absolute_path = get_absolute_path(av[4]);
        if (!absolute_path)
            return fail("File not found", av[4]);
    }
    new_values = (NewSound_t) {av[3], absolute_path, av[5]};
    error = command_upd(id, &new_values, global);
    free(absolute_path);
    if (error)
        return fail(error, NULL);
    printf("Sound '%s' updated with path '%s' in '%s' category\n",
        global->sounds[id].name, global->sounds[id].path,
        global->sounds[id].type);
    return NOERROR;
}

static int flag_d(int ac, char **av, Global_t *global)
{
    const char *error;

    if (ac != 3)
        return print_usage(stderr, ERROR);
    error = command_del(find_sound(global, av[2]), global);
    if (error)
        return fail(error, av[2]);
    printf("Sound '%s' deleted\n", av[2]);
    return NOERROR;
}

static int flag_p(int ac, char **av, Global_t *global)
{
    int id;

    if (ac != 3)
        return print_usage(stderr, ERROR);
    id = find_sound(global, av[2]);
    if (id == -1)
        return fail("Sound not found", av[2]);
    return play_sound(global->sounds[id].path, FALSE);
}

int flag_gestion(int ac, char **av, Global_t *global)
{
    if (strcmp(av[1], "-h") == 0 || strcmp(av[1], "--help") == 0)
        return print_usage(stdout, NOERROR);
    if (strcmp(av[1], "-a") == 0 || strcmp(av[1], "--add") == 0)
        return flag_a(ac, av, global);
    if (strcmp(av[1], "-u") == 0 || strcmp(av[1], "--update") == 0)
        return flag_u(ac, av, global);
    if (strcmp(av[1], "-d") == 0 || strcmp(av[1], "--delete") == 0)
        return flag_d(ac, av, global);
    if (strcmp(av[1], "-p") == 0 || strcmp(av[1], "--play") == 0)
        return flag_p(ac, av, global);
    fprintf(stderr, "sbtty: unknown option '%s'\n\n", av[1]);
    return print_usage(stderr, ERROR);
}
