/*
** EPITECH PROJECT, 2025
** my_top
** File description:
** display_cpu
*/

#include "../include/top.h"

static int read_cpu(cpu_t *c)
{
    FILE *f = fopen("/proc/stat", "r");
    if (!f)
        return (-1);
    fscanf(f, "cpu %llu %llu %llu %llu %llu %llu %llu %llu",
        &c->user, &c->nice, &c->system, &c->idle,
        &c->iowait, &c->irq, &c->softirq, &c->steal);
    fclose(f);
    return (0);
}

void display_cpu(void)
{
    cpu_t a;
    cpu_t b;
    unsigned long long diff[8], total = 0;
    if (read_cpu(&a) < 0)
        return;
    usleep(100000);
    if (read_cpu(&b) < 0)
        return;
    unsigned long long *pa = (unsigned long long *)&a;
    unsigned long long *pb = (unsigned long long *)&b;

    for (int i = 0; i < 8; i++) {
        diff[i] = pb[i] - pa[i];
        total += diff[i];
    }
    printw("%%Cpu(s): %5.1f us, %5.1f sy, %5.1f ni, %5.1f id, "
        "%5.1f wa, %5.1f hi, %5.1f si, %5.1f st\n",
        diff[0]*100.0/total, diff[2]*100.0/total, diff[1]*100.0/total,
        diff[3]*100.0/total, diff[4]*100.0/total,
        diff[5]*100.0/total, diff[6]*100.0/total, diff[7]*100.0/total);
}

void check(mem_t *m, FILE *fp)
{
    char line[256];

    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "MemTotal: %ld kB", &m->mem_total);
        sscanf(line, "MemFree: %ld kB", &m->mem_free);
        sscanf(line, "MemAvailable: %ld kB", &m->mem_available);
        sscanf(line, "Buffers: %ld kB", &m->buffers);
        sscanf(line, "Cached: %ld kB", &m->cached);
        sscanf(line, "SwapTotal: %ld kB", &m->swap_total);
        sscanf(line, "SwapFree: %ld kB", &m->swap_free);
    }
}

void check2(men_t n)
{
    printw("MiB Mem: %7.1f total, %7.1f free, %7.1f used, %7.1f buff/cache\n",
        n.total, n.free, n.used, n.buff_cache);
    printw("MiB Swap: %7.1f total, %7.1f free, %7.1f used. %7.1f avail Mem\n",
        n.swap, n.free_swap, n.swap_used, n.avail);
}

int display_mem(void)
{
    mem_t m = {0};
    men_t n = {0};
    FILE *fp = fopen("/proc/meminfo", "r");

    if (!fp) {
        return 84;
    }
    check(&m, fp);
    fclose(fp);
    n.total = m.mem_total / 1024.0;
    n.free = m.mem_free / 1024.0;
    n.used = n.total - n.free - (m.buffers + m.cached) / 1024.0;
    n.buff_cache = (m.buffers + m.cached) / 1024.0;
    n.swap = m.swap_total / 1024.0;
    n.swap_used = (m.swap_total - m.swap_free) / 1024.0;
    n.free_swap = m.swap_free / 1024.0;
    n.avail = m.mem_available / 1024.0;
    check2(n);
    return 0;
}