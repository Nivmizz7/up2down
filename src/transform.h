#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <stddef.h>

/**
 * Transform a character to uppercase.
 * Returns the uppercase version of the character, or the character unchanged
 * if it's not a lowercase letter.
 */
int char_to_upper(int c);

/**
 * Transform a character to lowercase.
 * Returns the lowercase version of the character, or the character unchanged
 * if it's not an uppercase letter.
 */
int char_to_lower(int c);

/**
 * Transform a buffer in-place to uppercase.
 * All lowercase ASCII letters are converted to uppercase.
 * Non-letter characters are unchanged.
 */
void buffer_to_upper(char *buffer, size_t size);

/**
 * Transform a buffer in-place to lowercase.
 * All uppercase ASCII letters are converted to lowercase.
 * Non-letter characters are unchanged.
 */
void buffer_to_lower(char *buffer, size_t size);

#endif // TRANSFORM_H
