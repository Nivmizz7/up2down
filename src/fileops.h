#ifndef FILEOPS_H
#define FILEOPS_H

#include <stddef.h>
#include <sys/stat.h>

/**
 * File operation result codes.
 */
typedef enum {
    FILEOPS_OK = 0,
    FILEOPS_ERROR_FILE_NOT_FOUND = 1,
    FILEOPS_ERROR_NOT_REGULAR_FILE = 2,
    FILEOPS_ERROR_PERMISSION_DENIED = 3,
    FILEOPS_ERROR_READ_FAILED = 4,
    FILEOPS_ERROR_WRITE_FAILED = 5,
    FILEOPS_ERROR_MEMORY = 6,
    FILEOPS_ERROR_STAT_FAILED = 7,
} file_result_t;

/**
 * Transform a file in-place using the provided transformation function.
 * Reads the entire file content, applies the transformation, and writes it back.
 * File permissions are preserved.
 * 
 * Returns FILEOPS_OK on success, or an error code on failure.
 */
file_result_t transform_file(const char *filepath,
                              void (*transform_fn)(char *, size_t));

/**
 * Get a human-readable error message for a file operation error code.
 */
const char *fileops_strerror(file_result_t result);

#endif // FILEOPS_H
