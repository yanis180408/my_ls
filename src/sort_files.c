#include "my_ls.h"

/*
** sort_files: sorts the array in place with an insertion sort.
** Each element is moved left until the one before it should come first,
** according to compare.
*/
void sort_files(t_file *files, int count, int by_time){
    for (int i = 1; i < count; i++) {
        t_file key = files[i];
        int j = i - 1;
        while (j >= 0 && compare(&files[j], &key, by_time) > 0) {
            files[j + 1] = files[j];
            j--;
        }
        files[j + 1] = key;
    }
}