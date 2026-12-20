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

#define BRANCH_MID "\xE2\x94\x9C\xE2\x94\x80\xE2\x94\x80"
#define BRANCH_PIPE "\xE2\x94\x82"

int depth = 0;

void print_entry(char * entry, char is_dir)
{
    for (int i =0;i<depth;i++)
        printf("%s   ", BRANCH_PIPE);
    printf("%s", BRANCH_MID);

    if (is_dir)
    {
        printf(FMT_BLUE("%s\n"), entry);
    }
    else
    {
        printf("%s\n", entry);
    }
}

int search_dir(char *dir_name)
{
    DIR* dirp = opendir(dir_name);
    if (dirp == NULL)
    {
        perror("opendir");
        return -1;
    }

    struct dirent * entry;
    while ((entry = readdir(dirp)) != NULL)
    {
        char * entry_name = entry->d_name;
        if (strcmp(entry_name, "..") == 0) continue;
        if (strcmp(entry_name, ".") == 0) continue;

        if (entry->d_type == DT_DIR)
        {
            print_entry(entry_name, 1);
            depth++;

            char subdir[strlen(entry_name) + strlen(dir_name) + 2];
            sprintf(subdir, "%s/%s", dir_name ,entry_name);
            search_dir(subdir);
        }
        else
            print_entry(entry_name, 0);

    }

    depth--;
    closedir(dirp);
    return 0;
}

int main(int argc, char **argv)
{
    char *dir = ".";
    if (argc > 1)
        dir = argv[1];

    printf("%s\n", dir);
    search_dir(dir);
    return 0;
}
