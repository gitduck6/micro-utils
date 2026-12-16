/*
 * Logic:
 * readfile() -> read all the files in the directories
 *      print(file)
 *      if file is directory
 *          readfile(file)
 */
#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <stdlib.h>

#define ANSI_BLUE "\033[1;34m"
#define ANSI_RESET "\033[0m"

#define FMT_BLUE(x) ANSI_BLUE x ANSI_RESET

void print_entry(char * entry, char is_dir)
{
    if (is_dir)
    {
        printf(FMT_BLUE("%s\n"), entry->d_name);
    }
    else
    {
        printf("%s\n", entry->d_name);
    }
}

int search_dir(char *name)
{
    DIR* dirp = opendir(name);
    if (dirp == NULL)
    {
        perror("opendir");
        exit(1);
        return -1;
    }

    struct dirent * entry;
    while ((entry = readdir(dirp)) != NULL)
    {
        if (strcmp(entry->d_name, "..") == 0) continue;
        if (strcmp(entry->d_name, ".") == 0) continue;

        printf(FMT_BLUE("%s\n"), entry->d_name);
        if (entry->d_type == DT_DIR)
        {
            char subdir[strlen(entry->d_name) + strlen(name) + 2];
            sprintf(subdir, "%s/%s", name ,entry->d_name);
            search_dir(subdir);
        }
    }

    closedir(dirp);
    return 0;
}

int main(int argc, char **argv)
{
    char *dir = ".";
    if (argc > 1)
        dir = argv[1];

    search_dir(dir);
    return 0;
}
