#include "my_ls.h"

/*
** main: entry point of my_ls.
** Reads the arguments: those starting with '-' are options (-a shows hidden
** files, -t sorts by modification time, and they can be grouped like -at),
** the others are paths. With no path, the current directory "." is used.
** Each path is checked with stat and stored as either a file or a directory.
** Both groups are sorted, then files are printed first, followed by the
** content of each directory (with its name if several paths were given).
** Returns 0 on success, 1 if an error happened.
*/
int main(int argc, char **argv){
    int show_all = 0;
    int by_time = 0;
    int status = 0;
    int number_of_paths = 0;
    int number_directory = 0;
    int number_files = 0;
    char **paths = malloc(argc * sizeof(char *));

    if(!paths){
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        if (argv[i][0] != '-' || argv[i][1] == '\0'){
            paths[number_of_paths++] = argv[i];
            continue;
        }
        else{
            for (int j = 1; argv[i][j] != '\0'; j++) {
                if (argv[i][j] == 'a')
                    show_all = 1;
                else if (argv[i][j] == 't')
                    by_time = 1;
                else {
                    printf("Unknown option: -%c\n", argv[i][j]);
                    free(paths);
                    return 1;
                }
            }
        }
    }
    if (number_of_paths == 0){
        paths[number_of_paths++] = ".";
    }

    t_file *files = malloc(number_of_paths * sizeof(t_file));
    t_file *dirs = malloc(number_of_paths * sizeof(t_file));

    if(!files || !dirs){
        free(files);
        free(dirs);
        free(paths);
        return 1;
    }

    for(int u = 0; u < number_of_paths; u++){
        struct stat sb;
        if(stat(paths[u], &sb) == -1){
            printf("cannot access path\n");
            status = 1;
            continue;
        }
        if((sb.st_mode & 0170000) == 040000){
            dirs[number_directory].name = paths[u];
            dirs[number_directory].mtime = sb.st_mtim;
            number_directory++;
        }
        else{
            files[number_files].name = paths[u];
            files[number_files].mtime = sb.st_mtim;
            number_files++;
        }
    }

    sort_files(files, number_files, by_time);
    sort_files(dirs, number_directory, by_time);
    for (int i = 0; i < number_files; i++)
        printf("%s\n", files[i].name);
    for (int i = 0; i < number_directory; i++){
        if(number_files > 0 || i > 0){
            printf("\n");
        }

        if(number_of_paths > 1){
            printf("%s:\n", dirs[i].name);
        }

        if (list_dir(dirs[i].name, show_all, by_time) != 0){
            status = 1;
        }
    }
    free(files);
    free(dirs);
    free(paths);
    return status;
}