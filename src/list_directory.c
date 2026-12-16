#include "my_ls.h"

/*
** list_dir: prints the content of one directory.
** Reads every entry with readdir, skipping those starting with '.' unless
** show_all is set. Entries are stored in an array that starts at 16 slots
** and doubles when full. lstat gets each entry's modification time.
** The array is then sorted, printed and freed.
** Returns 0 on success, 1 if an error happened.
*/
int list_dir(char *path, int show_all, int by_time){
    int status = 0;
    int count = 0;
    int capacity = 0;
    t_file *files = NULL;
    struct dirent *entry;
    DIR *dp = opendir(path);
    if (!dp) {
        printf("Error opening directory\n");
        return 1;
    }
    while ((entry = readdir(dp)) != NULL) {
        if (!show_all && entry->d_name[0] == '.'){
            continue;
        }

        if (count == capacity) {
            int capacatity_second = (capacity == 0) ? 16 : capacity * 2;
            t_file *tmp = malloc(capacatity_second * sizeof(t_file));
            if (!tmp) {
                printf("malloc failed\n");
                status = 1;
                break;
            }
            for(int k = 0; k < count; k++){
                tmp[k] = files[k];
            }
            free(files);
            files = tmp;
            capacity = capacatity_second;
        }

        char full[1024];
        int len_path = my_strlen(path);
        struct stat sb;

        my_strcpy(full, path);
        full[len_path] = '/';
        my_strcpy(full + len_path + 1, entry->d_name);

        if (lstat(full, &sb) == -1) {
            printf("lstat failed\n");
            status = 1;
            break;
        }

        files[count].name = malloc(my_strlen(entry->d_name) + 1);
        if (!files[count].name) {
            printf("malloc failed\n");
            status = 1;
            break;
        }
        my_strcpy(files[count].name, entry->d_name);
        files[count].mtime = sb.st_mtim;
        count++;
    }
    sort_files(files, count, by_time);
    for (int i = 0; i < count; i++){
        printf("%s\n", files[i].name);
    }
    closedir(dp);
    for (int i = 0; i < count; i++){
        free(files[i].name);
    }
    free(files);
    return status;
}