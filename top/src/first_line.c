/*
** EPITECH PROJECT, 2025
** head
** File description:
** head
*/

#include "../include/top.h"

int user(void)
{
    int count = 0;
    struct utmp *user;

    setutent();
    user = getutent();
    while (user != NULL) {
        if (user->ut_type == USER_PROCESS) {
            count++;
        }
        user = getutent();
    }
    endutent();
    return count;
}

int average(void)
{
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    FILE *file = fopen("/proc/loadavg", "r");
    if (file == NULL) {
        exit(84);
        perror("can't fopen file");
    }
    fscanf(file, "%lf %lf %lf", &x, &y, &z);
    printw("%.2f, %.2f, %.2f", x, y, z);
    fclose(file);
    return 0;
}

int process(void)
{
    char *path = ("/proc");
    struct dirent *dirp;
    DIR *dir;
    int i = 0;

    dir  = opendir(path);
    if (dir == NULL) {
        perror("can't open dir");
        exit(84);
    }
    dirp = readdir(dir);
    while (dirp != NULL) {
        if (atoi(dirp->d_name) > 0) {
            i++;
        }
        dirp = readdir(dir);
    }
    closedir(dir);
    printw("\nTasks: %d total,   ", i);
}

