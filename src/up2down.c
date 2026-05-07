#include <stdio.h>
#include <stdlib.h>
#include "transform.h"
#include "fileops.h"

int main(int argc, char *argv[]) {
    // Check for correct number of arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        fprintf(stderr, "Transform all characters in <file> to uppercase.\n");
        return EXIT_FAILURE;
    }

    const char *filepath = argv[1];

    // Perform transformation
    file_result_t result = transform_file(filepath, buffer_to_upper);

    if (result != FILEOPS_OK) {
        fprintf(stderr, "Error: %s\n", fileops_strerror(result));
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
