/*
** EPITECH PROJECT, 2025
** my_top
** File description:
** get_process_user
*/

#include "../include/top.h"

void get_process_cond(struct passwd *pw, uid_t uid, char *user)
{
    pw = getpwuid(uid);
    if (pw)
        snprintf(user, sizeof(user), "%s", pw->pw_name);
    else
        snprintf(user, sizeof(user), "%d", uid);
}

char *get_process_user(int pid)
{
    static char user[64];
    char path[64];
    FILE *fp;
    uid_t uid;
    struct passwd *pw;
    char buffer[256];

    snprintf(path, sizeof(path), "/proc/%d/status", pid);
    fp = fopen(path, "r");
    if (!fp)
        exit(84);
    while (fgets(buffer, sizeof(buffer), fp)) {
        if (strncmp(buffer, "Uid:", 4) == 0) {
            sscanf(buffer, "Uid:\t%d", &uid);
            break;
        }
    }
    fclose(fp);
    get_process_cond(pw, uid, user);
    return (user);
}

void display_process(int pid)
{
    printw("%-5d %-8s ...\n", pid, get_process_user(pid));
}


