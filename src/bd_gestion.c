#include "header.h"

// One sound per line: name,path,type
// ',' and '\' inside a value are escaped with a '\'.

static int read_field(const char **line, char *dest, size_t size)
{
    size_t len = 0;
    const char *str = *line;

    while (*str != '\0' && *str != ',' && *str != '\n') {
        if (*str == '\\' && str[1] != '\0' && str[1] != '\n')
            str++;
        if (len + 1 >= size)
            return FALSE;
        dest[len] = *str;
        len++;
        str++;
    }
    dest[len] = '\0';
    *line = (*str == ',' ? str + 1 : str);
    return TRUE;
}

static int parse_line(const char *line, Sound_t *sound)
{
    memset(sound, 0, sizeof(*sound));
    if (!read_field(&line, sound->name, MAX_NAME)
        || !read_field(&line, sound->path, MAX_PATH)
        || !read_field(&line, sound->type, MAX_TYPE))
        return FALSE;
    return sound->name[0] != '\0' && sound->path[0] != '\0';
}

void read_sounds(Global_t *global)
{
    FILE *file = fopen(global->sounds_file_path, "r");
    char *line = NULL;
    size_t size = 0;

    if (!file)
        return;
    while (getline(&line, &size, file) != -1) {
        if (global->nb_sound >= MAX_SOUNDS) {
            fprintf(stderr, "sbtty: only the first %d sounds are loaded\n",
                MAX_SOUNDS);
            break;
        }
        if (parse_line(line, &global->sounds[global->nb_sound]))
            global->nb_sound++;
    }
    free(line);
    fclose(file);
}

static void write_field(FILE *file, const char *str)
{
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ',' || str[i] == '\\')
            fputc('\\', file);
        fputc(str[i], file);
    }
}

int write_sounds(Global_t *global)
{
    FILE *file = fopen(global->sounds_file_path, "w");

    if (!file)
        return ERROR;
    for (int i = 0; i < global->nb_sound; i++) {
        write_field(file, global->sounds[i].name);
        fputc(',', file);
        write_field(file, global->sounds[i].path);
        fputc(',', file);
        write_field(file, global->sounds[i].type);
        fputc('\n', file);
    }
    return fclose(file) == 0 ? NOERROR : ERROR;
}
