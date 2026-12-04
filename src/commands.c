#include "header.h"

int find_sound(Global_t *global, const char *name)
{
    for (int i = 0; i < global->nb_sound; i++)
        if (strcmp(global->sounds[i].name, name) == 0)
            return i;
    return -1;
}

static int has_control_char(const char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        if ((unsigned char) str[i] < 32)
            return TRUE;
    return FALSE;
}

static const char *check_values(const char *name, const char *path,
    const char *type)
{
    if (name && strlen(name) >= MAX_NAME)
        return "Name is too long (31 characters max)";
    if (path && strlen(path) >= MAX_PATH)
        return "Path is too long (127 characters max)";
    if (type && strlen(type) >= MAX_TYPE)
        return "Category is too long (31 characters max)";
    if ((name && has_control_char(name)) || (path && has_control_char(path))
        || (type && has_control_char(type)))
        return "Values can't contain control characters";
    return NULL;
}

const char *command_add(const char *name, const char *path, const char *type,
    Global_t *global)
{
    const char *error = check_values(name, path, type);

    if (error)
        return error;
    if (!name || name[0] == '\0')
        return "Can't add a sound with no name";
    if (!path || path[0] == '\0')
        return "File not found";
    if (find_sound(global, name) != -1)
        return "A sound with this name already exists";
    if (global->nb_sound >= MAX_SOUNDS)
        return "The sound list is full";
    snprintf(global->sounds[global->nb_sound].name, MAX_NAME, "%s", name);
    snprintf(global->sounds[global->nb_sound].path, MAX_PATH, "%s", path);
    snprintf(global->sounds[global->nb_sound].type, MAX_TYPE, "%s",
        type ? type : "");
    global->nb_sound++;
    return write_sounds(global) ? "Can't save the sound list" : NULL;
}

const char *command_upd(int id, NewSound_t *new_values, Global_t *global)
{
    const char *error = check_values(new_values->name, new_values->path,
        new_values->type);
    Sound_t *sound;

    if (id < 0 || id >= global->nb_sound)
        return "Sound not found";
    if (error)
        return error;
    if (new_values->name && new_values->name[0] != '\0'
        && find_sound(global, new_values->name) != -1
        && find_sound(global, new_values->name) != id)
        return "A sound with this name already exists";
    sound = &global->sounds[id];
    if (new_values->name && new_values->name[0] != '\0')
        snprintf(sound->name, MAX_NAME, "%s", new_values->name);
    if (new_values->path && new_values->path[0] != '\0')
        snprintf(sound->path, MAX_PATH, "%s", new_values->path);
    if (new_values->type && new_values->type[0] != '\0')
        snprintf(sound->type, MAX_TYPE, "%s", new_values->type);
    return write_sounds(global) ? "Can't save the sound list" : NULL;
}

const char *command_del(int id, Global_t *global)
{
    if (id < 0 || id >= global->nb_sound)
        return "Sound not found";
    global->nb_sound--;
    for (int i = id; i < global->nb_sound; i++)
        global->sounds[i] = global->sounds[i + 1];
    return write_sounds(global) ? "Can't save the sound list" : NULL;
}
