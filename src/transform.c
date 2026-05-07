#include "transform.h"
#include <ctype.h>

int char_to_upper(int c) {
    return toupper(c);
}

int char_to_lower(int c) {
    return tolower(c);
}

void buffer_to_upper(char *buffer, size_t size) {
    for (size_t i = 0; i < size; i++) {
        buffer[i] = (char)char_to_upper((unsigned char)buffer[i]);
    }
}

void buffer_to_lower(char *buffer, size_t size) {
    for (size_t i = 0; i < size; i++) {
        buffer[i] = (char)char_to_lower((unsigned char)buffer[i]);
    }
}
