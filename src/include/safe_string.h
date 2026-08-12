#ifndef SAFE_STR_H
#define SAFE_STR_H

#include <stddef.h>

typedef struct {
  char *data;
  size_t len;
} safe_Str;

/*

* Return convention:
*
* int functions:
* ```
    0  = success
  ```
* ```
   -1  = error
  ```
*
* Functions returning safe_Str *:
* ```
    NULL = error
  ```
*
* All safe_Str objects are heap allocated.
  */

/* ============================================================

* Creation / destruction
* ============================================================ */

/* Create a string from a null-terminated C string. */
safe_Str *str_init(const char *initial);

/* Create an empty string. */
safe_Str *str_new(void);

/* Create a new string that is the concatenation of a and b. */
safe_Str *str_concat(const safe_Str *a, const char *b);

/* Create a new string from a C string and another safe_Str. */
safe_Str *str_concat_str(const char *a, const safe_Str *b);

/* Free the string and all memory owned by it. */
void safe_clean(safe_Str *str);

/* ============================================================

* Basic information
* ============================================================ */

/* Get number of characters, excluding '\0'. */
size_t str_len(const safe_Str *str);

/* Check whether string is empty. */
int str_empty(const safe_Str *str);

/* Get null-terminated C string. */
const char *str_cstr(const safe_Str *str);

/* ============================================================

* Mutation
* ============================================================ */

/* Append a null-terminated C string in-place. */
int str_append(safe_Str *str, const char *suffix);

/* Append another safe_Str in-place. */
int str_append_str(safe_Str *str, const safe_Str *suffix);

/* Append one character. */
int str_push(safe_Str *str, char c);

/* Remove the last character. */
int str_pop(safe_Str *str);

/* Clear the string and release its allocated memory. */
void str_clear(safe_Str *str);

/* Remove n characters starting at position pos. */
int str_remove(safe_Str *str, size_t pos, size_t n);

/* Insert a C string at position pos. */
int str_insert(safe_Str *str, size_t pos, const char *text);

/* ============================================================

* Copying
* ============================================================ */

/* Create an independent copy of a safe_Str. */
safe_Str *str_copy(const safe_Str *str);

/* Create a copy of the first n characters. */
safe_Str *str_substr(const safe_Str *str, size_t pos, size_t n);

/* ============================================================

* Comparison
* ============================================================ */

/* Same semantics as strcmp(). */
int str_cmp(const safe_Str *a, const safe_Str *b);

/* Compare safe_Str with a C string. */
int str_cmp_cstr(const safe_Str *a, const char *b);

/* Case-insensitive comparison. */
int str_case_cmp(const safe_Str *a, const safe_Str *b);

/* ============================================================

* Searching
* ============================================================ */

/* Find first occurrence of character. */
size_t str_find_char(const safe_Str *str, char c);

/* Find last occurrence of character. */
size_t str_find_last_char(const safe_Str *str, char c);

/* Find substring. */
size_t str_find(const safe_Str *str, const char *needle);

/* Find substring starting at position pos. */
size_t str_find_from(const safe_Str *str, const char *needle, size_t pos);

/* Check whether string starts with prefix. */
int str_starts_with(const safe_Str *str, const char *prefix);

/* Check whether string ends with suffix. */
int str_ends_with(const safe_Str *str, const char *suffix);

/* Check whether string contains substring. */
int str_contains(const safe_Str *str, const char *needle);

/* ============================================================

* Replacement
* ============================================================ */

/* Replace first occurrence of old with new. */
int str_replace(safe_Str *str, const char *old, const char *new_text);

/* Replace all occurrences of old with new. */
int str_replace_all(safe_Str *str, const char *old, const char *new_text);

/* ============================================================

* Trimming
* ============================================================ */

/* Remove whitespace from both ends. */
int str_trim(safe_Str *str);

/* Remove whitespace from beginning. */
int str_trim_left(safe_Str *str);

/* Remove whitespace from end. */
int str_trim_right(safe_Str *str);

/* Trim a specific set of characters. */
int str_trim_chars(safe_Str *str, const char *chars);

/* ============================================================

* Case conversion
* ============================================================ */

/* Convert string to lowercase in-place. */
int str_lower(safe_Str *str);

/* Convert string to uppercase in-place. */
int str_upper(safe_Str *str);

/* Return a lowercase copy. */
safe_Str *str_lower_copy(const safe_Str *str);

/* Return an uppercase copy. */
safe_Str *str_upper_copy(const safe_Str *str);

/* ============================================================

* Character / content checks
* ============================================================ */

/* Check whether every character is alphabetic. */
int str_is_alpha(const safe_Str *str);

/* Check whether every character is a digit. */
int str_is_digit(const safe_Str *str);

/* Check whether every character is alphanumeric. */
int str_is_al_num(const safe_Str *str);

/* Check whether every character is whitespace. */
int str_is_space(const safe_Str *str);

/* Check whether string contains only ASCII characters. */
int str_is_ascii(const safe_Str *str);

/* ============================================================

* Utility
* ============================================================ */

/* Reverse string in-place. */
int str_reverse(safe_Str *str);

/* Count occurrences of a character. */
size_t str_count_char(const safe_Str *str, char c);

/* Count occurrences of a substring. */
size_t str_count(const safe_Str *str, const char *needle);

/* Get character at index. */
int str_at(const safe_Str *str, size_t index, char *out);

/* Set character at index. */
int str_set(safe_Str *str, size_t index, char c);

#endif
