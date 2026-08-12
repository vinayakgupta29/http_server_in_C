#include "include/safe_string.h"

#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/*

* ============================================================
* Internal helpers
* ============================================================
  */

static int size_add(size_t a, size_t b, size_t *out) {
  if (out == NULL) {
    return -1;
  }

  if (b > SIZE_MAX - a) {
    return -1;
  }

  *out = a + b;

  return 0;
}

static int valid_str(const safe_Str *str) {
  if (str == NULL) {
    return -1;
  }

  if (str->data == NULL && str->len != 0) {
    return -1;
  }

  if (str->data != NULL && str->data[str->len] != '\0') {
    return -1;
  }

  return 0;
}

static int valid_cstr(const char *str) {
  if (str == NULL) {
    return -1;
  }

  return 0;
}

static int allocate_string(safe_Str **out, size_t len) {
  safe_Str *str;

  if (out == NULL) {
    return -1;
  }

  *out = NULL;

  if (len == SIZE_MAX) {
    return -1;
  }

  str = malloc(sizeof(*str));

  if (str == NULL) {
    return -1;
  }

  str->data = malloc(len + 1);

  if (str->data == NULL) {
    free(str);
    return -1;
  }

  str->len = len;
  str->data[len] = '\0';

  *out = str;

  return 0;
}

/*

* ============================================================
* Creation / destruction
* ============================================================
  */

safe_Str *str_init(const char *initial) {
  safe_Str *str;
  size_t len;

  if (valid_cstr(initial) != 0) {
    return NULL;
  }

  len = strlen(initial);

  if (allocate_string(&str, len) != 0) {
    return NULL;
  }

  if (len != 0) {
    memcpy(str->data, initial, len);
  }

  str->data[len] = '\0';

  return str;
}

safe_Str *str_new(void) {
  safe_Str *str;

  if (allocate_string(&str, 0) != 0) {
    return NULL;
  }

  return str;
}

safe_Str *str_init_n(const char *data, size_t n) {
  safe_Str *str;

  if (data == NULL && n != 0) {
    return NULL;
  }

  if (allocate_string(&str, n) != 0) {
    return NULL;
  }

  if (n != 0) {
    memcpy(str->data, data, n);
  }

  str->data[n] = '\0';

  return str;
}

safe_Str *str_concat(const safe_Str *a, const char *b) {
  safe_Str *result;
  size_t b_len;
  size_t total_len;

  if (valid_str(a) != 0) {
    return NULL;
  }

  if (valid_cstr(b) != 0) {
    return NULL;
  }

  b_len = strlen(b);

  if (size_add(a->len, b_len, &total_len) != 0) {
    return NULL;
  }

  if (allocate_string(&result, total_len) != 0) {
    return NULL;
  }

  if (a->len != 0) {
    memcpy(result->data, a->data, a->len);
  }

  if (b_len != 0) {
    memcpy(result->data + a->len, b, b_len);
  }

  result->data[total_len] = '\0';

  return result;
}

safe_Str *str_concat_str(const char *a, const safe_Str *b) {
  safe_Str *result;
  size_t a_len;
  size_t total_len;

  if (valid_cstr(a) != 0) {
    return NULL;
  }

  if (valid_str(b) != 0) {
    return NULL;
  }

  a_len = strlen(a);

  if (size_add(a_len, b->len, &total_len) != 0) {
    return NULL;
  }

  if (allocate_string(&result, total_len) != 0) {
    return NULL;
  }

  if (a_len != 0) {
    memcpy(result->data, a, a_len);
  }

  if (b->len != 0) {
    memcpy(result->data + a_len, b->data, b->len);
  }

  result->data[total_len] = '\0';

  return result;
}

void safe_clean(safe_Str *str) {
  if (str == NULL) {
    return;
  }

  free(str->data);

  str->data = NULL;
  str->len = 0;

  free(str);
}

/*

* ============================================================
* Basic information
* ============================================================
  */

size_t str_len(const safe_Str *str) {
  if (valid_str(str) != 0) {
    return 0;
  }

  return str->len;
}

int str_empty(const safe_Str *str) {
  if (valid_str(str) != 0) {
    return -1;
  }

  return str->len == 0;
}

const char *str_cstr(const safe_Str *str) {
  if (valid_str(str) != 0) {
    return NULL;
  }

  return str->data;
}

/*

* ============================================================
* Mutation
* ============================================================
  */

int str_append(safe_Str *str, const char *suffix) {
  size_t suffix_len;
  size_t new_len;
  char *new_data;

  if (valid_str(str) != 0) {
    return -1;
  }

  if (valid_cstr(suffix) != 0) {
    return -1;
  }

  suffix_len = strlen(suffix);

  if (size_add(str->len, suffix_len, &new_len) != 0) {
    return -1;
  }

  if (new_len == str->len) {
    return 0;
  }

  new_data = realloc(str->data, new_len + 1);

  if (new_data == NULL) {
    return -1;
  }

  str->data = new_data;

  /*
   * memmove is intentional.
   * It is safe even if suffix refers to memory inside str->data.
   */
  memmove(str->data + str->len, suffix, suffix_len);

  str->len = new_len;
  str->data[new_len] = '\0';

  return 0;
}

int str_append_str(safe_Str *str, const safe_Str *suffix) {
  size_t new_len;
  char *new_data;

  if (valid_str(str) != 0) {
    return -1;
  }

  if (valid_str(suffix) != 0) {
    return -1;
  }

  if (size_add(str->len, suffix->len, &new_len) != 0) {
    return -1;
  }

  if (suffix->len == 0) {
    return 0;
  }

  new_data = realloc(str->data, new_len + 1);

  if (new_data == NULL) {
    return -1;
  }

  /*
   * If str == suffix, realloc may have moved the buffer,
   * but both are still pointing to the same safe_Str object.
   */
  str->data = new_data;

  memmove(str->data + str->len, str->data, suffix->len);

  str->len = new_len;
  str->data[new_len] = '\0';

  return 0;
}

int str_push(safe_Str *str, char c) {
  size_t new_len;
  char *new_data;

  if (valid_str(str) != 0) {
    return -1;
  }

  if (size_add(str->len, 1, &new_len) != 0) {
    return -1;
  }

  new_data = realloc(str->data, new_len + 1);

  if (new_data == NULL) {
    return -1;
  }

  new_data[str->len] = c;
  new_data[new_len] = '\0';

  str->data = new_data;
  str->len = new_len;

  return 0;
}

int str_pop(safe_Str *str) {
  size_t new_len;
  char *new_data;

  if (valid_str(str) != 0) {
    return -1;
  }

  if (str->len == 0) {
    return -1;
  }

  new_len = str->len - 1;

  new_data = realloc(str->data, new_len + 1);

  if (new_data == NULL) {
    return -1;
  }

  new_data[new_len] = '\0';

  str->data = new_data;
  str->len = new_len;

  return 0;
}

void str_clear(safe_Str *str) {
  if (str == NULL) {
    return;
  }

  free(str->data);

  str->data = NULL;
  str->len = 0;
}

int str_remove(safe_Str *str, size_t pos, size_t n) {
  size_t end;
  size_t new_len;
  char *new_data;

  if (valid_str(str) != 0) {
    return -1;
  }

  if (pos > str->len) {
    return -1;
  }

  if (n > str->len - pos) {
    return -1;
  }

  if (n == 0) {
    return 0;
  }

  end = pos + n;
  new_len = str->len - n;

  memmove(str->data + pos, str->data + end, str->len - end + 1);

  new_data = realloc(str->data, new_len + 1);

  if (new_data != NULL) {
    str->data = new_data;
  }

  str->len = new_len;
  str->data[new_len] = '\0';

  return 0;
}

int str_insert(safe_Str *str, size_t pos, const char *text) {
  size_t text_len;
  size_t new_len;
  char *new_data;

  if (valid_str(str) != 0) {
    return -1;
  }

  if (valid_cstr(text) != 0) {
    return -1;
  }

  if (pos > str->len) {
    return -1;
  }

  text_len = strlen(text);

  if (size_add(str->len, text_len, &new_len) != 0) {
    return -1;
  }

  if (text_len == 0) {
    return 0;
  }

  /*
   * NOTE:
   * The public API should not pass str->data as `text`.
   * For arbitrary aliases, an external temporary buffer would
   * be required to guarantee correctness.
   */
  new_data = realloc(str->data, new_len + 1);

  if (new_data == NULL) {
    return -1;
  }

  str->data = new_data;

  memmove(str->data + pos + text_len, str->data + pos, str->len - pos + 1);

  memmove(str->data + pos, text, text_len);

  str->len = new_len;

  return 0;
}

/*

* ============================================================
* Copying
* ============================================================
  */

safe_Str *str_copy(const safe_Str *str) {
  safe_Str *copy;

  if (valid_str(str) != 0) {
    return NULL;
  }

  if (allocate_string(&copy, str->len) != 0) {
    return NULL;
  }

  if (str->len != 0) {
    memcpy(copy->data, str->data, str->len);
  }

  copy->data[str->len] = '\0';

  return copy;
}

safe_Str *str_substr(const safe_Str *str, size_t pos, size_t n) {
  safe_Str *result;

  if (valid_str(str) != 0) {
    return NULL;
  }

  if (pos > str->len) {
    return NULL;
  }

  if (n > str->len - pos) {
    return NULL;
  }

  if (allocate_string(&result, n) != 0) {
    return NULL;
  }

  if (n != 0) {
    memcpy(result->data, str->data + pos, n);
  }

  result->data[n] = '\0';

  return result;
}

/*

* ============================================================
* Comparison
* ============================================================
  */

int str_cmp(const safe_Str *a, const safe_Str *b) {
  size_t common;
  int result;

  if (valid_str(a) != 0) {
    return -1;
  }

  if (valid_str(b) != 0) {
    return 1;
  }

  common = a->len < b->len ? a->len : b->len;

  result = memcmp(a->data, b->data, common);

  if (result != 0) {
    return result < 0 ? -1 : 1;
  }

  if (a->len < b->len) {
    return -1;
  }

  if (a->len > b->len) {
    return 1;
  }

  return 0;
}

int str_cmp_cstr(const safe_Str *a, const char *b) {
  size_t b_len;
  size_t common;
  int result;

  if (valid_str(a) != 0) {
    return -1;
  }

  if (valid_cstr(b) != 0) {
    return 1;
  }

  b_len = strlen(b);
  common = a->len < b_len ? a->len : b_len;

  result = memcmp(a->data, b, common);

  if (result != 0) {
    return result < 0 ? -1 : 1;
  }

  if (a->len < b_len) {
    return -1;
  }

  if (a->len > b_len) {
    return 1;
  }

  return 0;
}

int str_case_cmp(const safe_Str *a, const safe_Str *b) {
  size_t i;
  size_t common;
  unsigned char ca;
  unsigned char cb;

  if (valid_str(a) != 0) {
    return -1;
  }

  if (valid_str(b) != 0) {
    return 1;
  }

  common = a->len < b->len ? a->len : b->len;

  for (i = 0; i < common; ++i) {
    ca = (unsigned char)a->data[i];
    cb = (unsigned char)b->data[i];

    ca = (unsigned char)tolower(ca);
    cb = (unsigned char)tolower(cb);

    if (ca < cb) {
      return -1;
    }

    if (ca > cb) {
      return 1;
    }
  }

  if (a->len < b->len) {
    return -1;
  }

  if (a->len > b->len) {
    return 1;
  }

  return 0;
}

/*

* ============================================================
* Searching
* ============================================================
  */

size_t str_find_char(const safe_Str *str, char c) {
  size_t i;

  if (valid_str(str) != 0) {
    return SIZE_MAX;
  }

  for (i = 0; i < str->len; ++i) {
    if (str->data[i] == c) {
      return i;
    }
  }

  return SIZE_MAX;
}

size_t str_find_last_char(const safe_Str *str, char c) {
  size_t i;

  if (valid_str(str) != 0) {
    return SIZE_MAX;
  }

  i = str->len;

  while (i != 0) {
    --i;

    if (str->data[i] == c) {
      return i;
    }
  }

  return SIZE_MAX;
}

size_t str_find(const safe_Str *str, const char *needle) {
  size_t needle_len;
  size_t i;

  if (valid_str(str) != 0) {
    return SIZE_MAX;
  }

  if (valid_cstr(needle) != 0) {
    return SIZE_MAX;
  }

  needle_len = strlen(needle);

  if (needle_len == 0) {
    return 0;
  }

  if (needle_len > str->len) {
    return SIZE_MAX;
  }

  for (i = 0; i <= str->len - needle_len; ++i) {
    if (memcmp(str->data + i, needle, needle_len) == 0) {
      return i;
    }
  }

  return SIZE_MAX;
}

size_t str_find_from(const safe_Str *str, const char *needle, size_t pos) {
  size_t needle_len;
  size_t i;

  if (valid_str(str) != 0) {
    return SIZE_MAX;
  }

  if (valid_cstr(needle) != 0) {
    return SIZE_MAX;
  }

  if (pos > str->len) {
    return SIZE_MAX;
  }

  needle_len = strlen(needle);

  if (needle_len == 0) {
    return pos;
  }

  if (needle_len > str->len - pos) {
    return SIZE_MAX;
  }

  for (i = pos; i <= str->len - needle_len; ++i) {
    if (memcmp(str->data + i, needle, needle_len) == 0) {
      return i;
    }
  }

  return SIZE_MAX;
}

int str_starts_with(const safe_Str *str, const char *prefix) {
  size_t prefix_len;

  if (valid_str(str) != 0) {
    return -1;
  }

  if (valid_cstr(prefix) != 0) {
    return -1;
  }

  prefix_len = strlen(prefix);

  if (prefix_len > str->len) {
    return 0;
  }

  return memcmp(str->data, prefix, prefix_len) == 0;
}

int str_ends_with(const safe_Str *str, const char *suffix) {
  size_t suffix_len;

  if (valid_str(str) != 0) {
    return -1;
  }

  if (valid_cstr(suffix) != 0) {
    return -1;
  }

  suffix_len = strlen(suffix);

  if (suffix_len > str->len) {
    return 0;
  }

  return memcmp(str->data + str->len - suffix_len, suffix, suffix_len) == 0;
}

int str_contains(const safe_Str *str, const char *needle) {
  return str_find(str, needle) != SIZE_MAX;
}

/*

* ============================================================
* Replacement
* ============================================================
  */

int str_replace(safe_Str *str, const char *old, const char *new_text) {
  size_t old_len;
  size_t new_text_len;
  size_t pos;
  size_t new_len;
  size_t tail_len;
  char *new_data;

  if (valid_str(str) != 0) {
    return -1;
  }

  if (valid_cstr(old) != 0) {
    return -1;
  }

  if (valid_cstr(new_text) != 0) {
    return -1;
  }

  old_len = strlen(old);
  new_text_len = strlen(new_text);

  if (old_len == 0) {
    return -1;
  }

  pos = str_find(str, old);

  if (pos == SIZE_MAX) {
    return 0;
  }

  if (new_text_len >= old_len) {
    size_t increase = new_text_len - old_len;

    if (size_add(str->len, increase, &new_len) != 0) {
      return -1;
    }
  } else {
    new_len = str->len - (old_len - new_text_len);
  }

  new_data = realloc(str->data, new_len + 1);

  if (new_data == NULL) {
    return -1;
  }

  str->data = new_data;

  tail_len = str->len - pos - old_len;

  if (new_text_len != old_len) {
    memmove(str->data + pos + new_text_len, str->data + pos + old_len,
            tail_len);
  }

  if (new_text_len != 0) {
    memcpy(str->data + pos, new_text, new_text_len);
  }

  str->len = new_len;
  str->data[new_len] = '\0';

  return 0;
}

int str_replace_all(safe_Str *str, const char *old, const char *new_text) {
  size_t old_len;
  size_t new_text_len;
  size_t count;
  size_t pos;
  size_t i;
  size_t new_len;
  char *new_data;

  if (valid_str(str) != 0) {
    return -1;
  }

  if (valid_cstr(old) != 0) {
    return -1;
  }

  if (valid_cstr(new_text) != 0) {
    return -1;
  }

  old_len = strlen(old);
  new_text_len = strlen(new_text);

  if (old_len == 0) {
    return -1;
  }

  count = str_count(str, old);

  if (count == 0) {
    return 0;
  }

  if (new_text_len >= old_len) {
    size_t difference = new_text_len - old_len;
    size_t increase;

    if (difference != 0 && count > SIZE_MAX / difference) {
      return -1;
    }

    increase = count * difference;

    if (size_add(str->len, increase, &new_len) != 0) {
      return -1;
    }
  } else {
    size_t difference = old_len - new_text_len;
    size_t decrease;

    if (difference != 0 && count > str->len / difference) {
      return -1;
    }

    decrease = count * difference;

    if (decrease > str->len) {
      return -1;
    }

    new_len = str->len - decrease;
  }

  new_data = realloc(str->data, new_len + 1);

  if (new_data == NULL) {
    return -1;
  }

  str->data = new_data;

  /*
   * Replacement where new text is smaller or equal:
   * process from the beginning.
   */
  if (new_text_len <= old_len) {
    size_t read_pos = 0;
    size_t write_pos = 0;

    while (read_pos < str->len) {
      if (read_pos <= str->len - old_len &&
          memcmp(str->data + read_pos, old, old_len) == 0) {

        if (new_text_len != 0) {
          memmove(str->data + write_pos, new_text, new_text_len);
        }

        write_pos += new_text_len;
        read_pos += old_len;
        continue;
      }

      str->data[write_pos++] = str->data[read_pos++];
    }

    str->len = new_len;
    str->data[new_len] = '\0';

    return 0;
  }

  /*
   * Replacement where new text is larger:
   * process from the end so we never overwrite unread data.
   */
  pos = str->len;
  i = new_len;

  str->data[new_len] = '\0';

  while (pos != 0) {
    if (pos >= old_len &&
        memcmp(str->data + pos - old_len, old, old_len) == 0) {

      pos -= old_len;
      i -= new_text_len;

      memmove(str->data + i, new_text, new_text_len);

      continue;
    }

    --pos;
    --i;

    str->data[i] = str->data[pos];
  }

  str->len = new_len;

  return 0;
}

/*

* ============================================================
* Trimming
* ============================================================
  */

static int is_trim_char(char c, const char *chars) {
  size_t i;

  if (chars == NULL) {
    return 0;
  }

  for (i = 0; chars[i] != '\0'; ++i) {
    if (c == chars[i]) {
      return 1;
    }
  }

  return 0;
}

int str_trim_left(safe_Str *str) {
  size_t start;
  size_t new_len;
  char *new_data;

  if (valid_str(str) != 0) {
    return -1;
  }

  start = 0;

  while (start < str->len && isspace((unsigned char)str->data[start])) {
    ++start;
  }

  if (start == 0) {
    return 0;
  }

  new_len = str->len - start;

  memmove(str->data, str->data + start, new_len + 1);

  new_data = realloc(str->data, new_len + 1);

  if (new_data != NULL) {
    str->data = new_data;
  }

  str->len = new_len;
  str->data[new_len] = '\0';

  return 0;
}

int str_trim_right(safe_Str *str) {
  size_t new_len;
  char *new_data;

  if (valid_str(str) != 0) {
    return -1;
  }

  new_len = str->len;

  while (new_len != 0 && isspace((unsigned char)str->data[new_len - 1])) {
    --new_len;
  }

  if (new_len == str->len) {
    return 0;
  }

  new_data = realloc(str->data, new_len + 1);

  if (new_data == NULL) {
    /*
     * The string is still valid. We deliberately don't
     * modify it when the shrink fails.
     */
    return -1;
  }

  new_data[new_len] = '\0';

  str->data = new_data;
  str->len = new_len;

  return 0;
}

int str_trim(safe_Str *str) {
  if (valid_str(str) != 0) {
    return -1;
  }

  if (str_trim_left(str) != 0) {
    return -1;
  }

  if (str_trim_right(str) != 0) {
    return -1;
  }

  return 0;
}

int str_trim_chars(safe_Str *str, const char *chars) {
  size_t start;
  size_t end;
  size_t new_len;
  char *new_data;

  if (valid_str(str) != 0) {
    return -1;
  }

  if (valid_cstr(chars) != 0) {
    return -1;
  }

  start = 0;
  end = str->len;

  while (start < end && is_trim_char(str->data[start], chars)) {
    ++start;
  }

  while (end > start && is_trim_char(str->data[end - 1], chars)) {
    --end;
  }

  if (start == 0 && end == str->len) {
    return 0;
  }

  new_len = end - start;

  if (new_len != 0) {
    memmove(str->data, str->data + start, new_len);
  }

  new_data = realloc(str->data, new_len + 1);

  if (new_data == NULL) {
    return -1;
  }

  new_data[new_len] = '\0';

  str->data = new_data;
  str->len = new_len;

  return 0;
}

/*

* ============================================================
* Case conversion
* ============================================================
  */

int str_lower(safe_Str *str) {
  size_t i;

  if (valid_str(str) != 0) {
    return -1;
  }

  for (i = 0; i < str->len; ++i) {
    str->data[i] = (char)tolower((unsigned char)str->data[i]);
  }

  return 0;
}

int str_upper(safe_Str *str) {
  size_t i;

  if (valid_str(str) != 0) {
    return -1;
  }

  for (i = 0; i < str->len; ++i) {
    str->data[i] = (char)toupper((unsigned char)str->data[i]);
  }

  return 0;
}

safe_Str *str_lower_copy(const safe_Str *str) {
  safe_Str *copy;

  copy = str_copy(str);

  if (copy == NULL) {
    return NULL;
  }

  if (str_lower(copy) != 0) {
    safe_clean(copy);
    return NULL;
  }

  return copy;
}

safe_Str *str_upper_copy(const safe_Str *str) {
  safe_Str *copy;

  copy = str_copy(str);

  if (copy == NULL) {
    return NULL;
  }

  if (str_upper(copy) != 0) {
    safe_clean(copy);
    return NULL;
  }

  return copy;
}

/*

* ============================================================
* Character / content checks
* ============================================================
  */

int str_is_alpha(const safe_Str *str) {
  size_t i;

  if (valid_str(str) != 0) {
    return -1;
  }

  for (i = 0; i < str->len; ++i) {
    if (!isalpha((unsigned char)str->data[i])) {
      return 0;
    }
  }

  return 1;
}

int str_is_digit(const safe_Str *str) {
  size_t i;

  if (valid_str(str) != 0) {
    return -1;
  }

  for (i = 0; i < str->len; ++i) {
    if (!isdigit((unsigned char)str->data[i])) {
      return 0;
    }
  }

  return 1;
}

int str_is_alnum(const safe_Str *str) {
  size_t i;

  if (valid_str(str) != 0) {
    return -1;
  }

  for (i = 0; i < str->len; ++i) {
    if (!isalnum((unsigned char)str->data[i])) {
      return 0;
    }
  }

  return 1;
}

int str_is_space(const safe_Str *str) {
  size_t i;

  if (valid_str(str) != 0) {
    return -1;
  }

  for (i = 0; i < str->len; ++i) {
    if (!isspace((unsigned char)str->data[i])) {
      return 0;
    }
  }

  return 1;
}

int str_is_ascii(const safe_Str *str) {
  size_t i;

  if (valid_str(str) != 0) {
    return -1;
  }

  for (i = 0; i < str->len; ++i) {
    if ((unsigned char)str->data[i] > 127) {
      return 0;
    }
  }

  return 1;
}

/*

* ============================================================
* Utility
* ============================================================
  */

int str_reverse(safe_Str *str) {
  size_t left;
  size_t right;
  char tmp;

  if (valid_str(str) != 0) {
    return -1;
  }

  if (str->len < 2) {
    return 0;
  }

  left = 0;
  right = str->len - 1;

  while (left < right) {
    tmp = str->data[left];
    str->data[left] = str->data[right];
    str->data[right] = tmp;

    ++left;
    --right;
  }

  return 0;
}

size_t str_count_char(const safe_Str *str, char c) {
  size_t i;
  size_t count;

  if (valid_str(str) != 0) {
    return 0;
  }

  count = 0;

  for (i = 0; i < str->len; ++i) {
    if (str->data[i] == c) {
      ++count;
    }
  }

  return count;
}

size_t str_count(const safe_Str *str, const char *needle) {
  size_t needle_len;
  size_t count;
  size_t pos;

  if (valid_str(str) != 0) {
    return 0;
  }

  if (valid_cstr(needle) != 0) {
    return 0;
  }

  needle_len = strlen(needle);

  if (needle_len == 0) {
    return 0;
  }

  count = 0;
  pos = 0;

  while (pos <= str->len - needle_len) {
    size_t found;

    found = str_find_from(str, needle, pos);

    if (found == SIZE_MAX) {
      break;
    }

    ++count;

    /*
     * Non-overlapping occurrences.
     */
    pos = found + needle_len;

    if (pos > str->len) {
      break;
    }
  }

  return count;
}

int str_at(const safe_Str *str, size_t index, char *out) {
  if (valid_str(str) != 0) {
    return -1;
  }

  if (out == NULL) {
    return -1;
  }

  if (index >= str->len) {
    return -1;
  }

  *out = str->data[index];

  return 0;
}

int str_set(safe_Str *str, size_t index, char c) {
  if (valid_str(str) != 0) {
    return -1;
  }

  if (index >= str->len) {
    return -1;
  }

  str->data[index] = c;

  return 0;
}
