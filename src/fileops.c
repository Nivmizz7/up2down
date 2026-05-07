#include "fileops.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

file_result_t transform_file(const char *filepath,
                              void (*transform_fn)(char *, size_t)) {
    // Check if file exists and is a regular file
    struct stat st;
    if (stat(filepath, &st) != 0) {
        if (errno == ENOENT) {
            return FILEOPS_ERROR_FILE_NOT_FOUND;
        } else if (errno == EACCES) {
            return FILEOPS_ERROR_PERMISSION_DENIED;
        } else {
            return FILEOPS_ERROR_STAT_FAILED;
        }
    }

    // Ensure it's a regular file, not a directory
    if (!S_ISREG(st.st_mode)) {
        return FILEOPS_ERROR_NOT_REGULAR_FILE;
    }

    // Handle empty files
    if (st.st_size == 0) {
        return FILEOPS_OK;
    }

    // Open file for reading
    FILE *fp = fopen(filepath, "r");
    if (fp == NULL) {
        if (errno == EACCES) {
            return FILEOPS_ERROR_PERMISSION_DENIED;
        }
        return FILEOPS_ERROR_READ_FAILED;
    }

    // Allocate buffer for file content
    char *buffer = (char *)malloc(st.st_size);
    if (buffer == NULL) {
        fclose(fp);
        return FILEOPS_ERROR_MEMORY;
    }

    // Read file content
    size_t bytes_read = fread(buffer, 1, st.st_size, fp);
    fclose(fp);

    if (bytes_read != (size_t)st.st_size) {
        free(buffer);
        return FILEOPS_ERROR_READ_FAILED;
    }

    // Apply transformation
    transform_fn(buffer, bytes_read);

    // Open file for writing (truncate existing content)
    fp = fopen(filepath, "w");
    if (fp == NULL) {
        free(buffer);
        if (errno == EACCES) {
            return FILEOPS_ERROR_PERMISSION_DENIED;
        }
        return FILEOPS_ERROR_WRITE_FAILED;
    }

    // Write transformed content
    size_t bytes_written = fwrite(buffer, 1, bytes_read, fp);
    fclose(fp);

    free(buffer);

    if (bytes_written != bytes_read) {
        return FILEOPS_ERROR_WRITE_FAILED;
    }

    // Restore file permissions
    if (chmod(filepath, st.st_mode & (S_IRWXU | S_IRWXG | S_IRWXO)) != 0) {
        return FILEOPS_ERROR_WRITE_FAILED;
    }

    return FILEOPS_OK;
}

const char *fileops_strerror(file_result_t result) {
    switch (result) {
        case FILEOPS_OK:
            return "Success";
        case FILEOPS_ERROR_FILE_NOT_FOUND:
            return "File not found";
        case FILEOPS_ERROR_NOT_REGULAR_FILE:
            return "Not a regular file (is it a directory?)";
        case FILEOPS_ERROR_PERMISSION_DENIED:
            return "Permission denied";
        case FILEOPS_ERROR_READ_FAILED:
            return "Failed to read file";
        case FILEOPS_ERROR_WRITE_FAILED:
            return "Failed to write file";
        case FILEOPS_ERROR_MEMORY:
            return "Memory allocation failed";
        case FILEOPS_ERROR_STAT_FAILED:
            return "Failed to stat file";
        default:
            return "Unknown error";
    }
}
