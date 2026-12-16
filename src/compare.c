#include "my_ls.h"

/*
** compare: decides the order of two files.
** With by_time, the most recently modified comes first (seconds, then
** nanoseconds). Without it, or if the times are equal, files are ordered
** by name. A negative result means a goes before b.
*/
int compare(const t_file *a, const t_file *b, int by_time){
    if (by_time) {
        if (a->mtime.tv_sec != b->mtime.tv_sec)
            return (a->mtime.tv_sec > b->mtime.tv_sec) ? -1 : 1;
        if (a->mtime.tv_nsec != b->mtime.tv_nsec)
            return (a->mtime.tv_nsec > b->mtime.tv_nsec) ? -1 : 1;
    }
    return my_strcmp(a->name, b->name);
}