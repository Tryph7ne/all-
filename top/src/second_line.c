/*
** EPITECH PROJECT, 2025
** head
** File description:
** head
*/

#include "../include/top.h"

void check_type_task(char state, state_t *t)
{
    if (state == 'S' || state == 'I' || state == 'D')
        (t->s)++;
    if (state == 'R')
        (t->r)++;
    if (state == 'T')
        (t->t)++;
    if (state == 'Z')
        (t->z)++;
}

void get_status(state_t *t, FILE *file)
{
    char state;
    char line[500];

    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "State:  %c", &state) == 1) {
            check_type_task(state, t);
        }
    }
}

void close_n_disp(FILE *file, DIR *dir, state_t t)
{
    fclose(file);
    closedir(dir);
    printw("%d running,   %d sleeping,   ", t.r, t.s);
    printw("%d stopped,   %d zombie\n", t.t, t.z);
}

int status(void)
{
    DIR *dir;
    char *path = ("/proc");
    struct dirent *dirp;
    char paths[50];
    FILE *file;
    state_t t = {0, 0, 0, 0};

    dir = opendir(path);
    if (dir == NULL)
        exit(84);
    dirp = readdir(dir);
    while (dirp != NULL) {
        if (atoi(dirp->d_name) > 0) {
            snprintf(paths, 60, "/proc/%d/status", atoi(dirp->d_name));
            file = fopen(paths, "r");
            get_status(&t, file);
        }
        dirp = readdir(dir);
    }
    close_n_disp(file, dir, t);
}