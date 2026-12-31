#define _POSIX_C_SOURCE 200809L

#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

static char *walk(const char *dir_path, const char *name) {
    DIR *dir = opendir(dir_path);

    if (dir == NULL) return NULL;

    struct dirent *entry;
    struct stat info;

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;

        size_t len = strlen(dir_path) + strlen(entry->d_name) + 2;
        char *path = malloc(len);

        if (path == NULL) {
            closedir(dir);
            return NULL;
        }

        snprintf(path, len, "%s/%s", dir_path, entry->d_name);

        if (lstat(path, &info) == 0) {
            if (S_ISREG(info.st_mode) && strcmp(entry->d_name, name) == 0) {
                closedir(dir);
                return path;
            }

            if (S_ISDIR(info.st_mode)) {
                char *result = walk(path, name);
                if (result != NULL) {
                    free(path);
                    closedir(dir);
                    return result;
                }
            }
        }

        free(path);
    }

    closedir(dir);

    return NULL;
}

char* get_file_path(const char *name) {
    struct stat info;

    // Check whether the argument is already a valid file path.
    if (stat(name, &info) == 0 && S_ISREG(info.st_mode)) return strdup(name);

    // Otherwise, recursively search the working directory.
    return walk(".", name);
}
