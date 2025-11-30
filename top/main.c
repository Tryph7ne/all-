/*
** EPITECH PROJECT, 2025
** main
** File description:
** main
*/

#include "include/top.h"
#include <ncurses.h>

void display_second_line(void)
{
    printw("    ");
    printw("PID USER    PR  NI     VIRT");
    printw("    RES     SHR S  %%CPU  %%MEM     TIME+ COMMAND\n");
    attroff(A_STANDOUT);
    printw(" ");
    display_process(1);
}

void display_head(void)
{
    time_t uptimes = time(NULL);
    char *upt = ctime(&uptimes);
    char t[9];

    strncpy(t, upt + 11, 8);
    t[9] = '\0';
    printw("top - %s up, %d user, load average: ", t, user());
    average();
    process();
    status();
    display_cpu();
    display_mem();
    printw("\n");
    attron(A_STANDOUT);
    display_second_line();
}

int main(int ac, char **av)
{
    initscr();
    noecho();
    curs_set(false);
    timeout(0);
    while (1) {
        clear();
        display_head();
        refresh();
        if (getch() == 'q')
            break;
        napms(3000);
    }
    endwin();
    return 0;
}