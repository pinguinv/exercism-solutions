#include "pig_latin.h"
#include <stdint.h>

static const char VOWELS[] = "aeiou";
static const char SUFFIX[] = "ay";
static const uint8_t VOWELS_COUNT = 5;
static const uint8_t MAX_WORD_COUNT = 16;
static const uint8_t MAX_WORD_LEN = 32;
static const uint8_t MAX_RESULT_LEN = 64;

static bool is_vowel(char c) {
  for (uint8_t i = 0; i < VOWELS_COUNT; i++)
    if (VOWELS[i] == c)
      return true;
  return false;
}

static bool first_rule(const char *word, char *result_ptr, uint8_t word_len) {
  if (is_vowel(word[0]) || strncmp(word, "xr", 2) == 0 ||
      strncmp(word, "yt", 2) == 0) {
    memcpy(result_ptr, word, word_len);
    memcpy(result_ptr + word_len, SUFFIX, 2);
    return true;
  }

  return false;
}

static bool second_rule(const char *word, char *result_ptr, uint8_t word_len) {
  if (!is_vowel(word[0])) {
    uint8_t vowel_idx = 1;
    while (word[vowel_idx] && !is_vowel(word[vowel_idx]))
      vowel_idx++;

    memset(result_ptr, '-', word_len);

    // copy consonants to the end of the word
    memcpy(result_ptr + word_len - vowel_idx, word, vowel_idx);

    // copy part after the vowel with the vowel
    memcpy(result_ptr, word + vowel_idx, word_len - vowel_idx);

    memcpy(result_ptr + word_len, SUFFIX, 2);
    return true;
  }

  return false;
}

static bool third_rule(const char *word, char *result_ptr, uint8_t word_len) {
  uint8_t qu_idx = 0;
  bool is_qu_in_word = false;
  for (; qu_idx < word_len - 1; qu_idx++)
    if (strncmp(word + qu_idx, "qu", 2) == 0) {
      is_qu_in_word = true;
      break;
    }

  if (!is_qu_in_word)
    return false;

  uint8_t first_vowel_idx = 0;
  while (word[first_vowel_idx] && !is_vowel(word[first_vowel_idx]))
    first_vowel_idx++;

  if (first_vowel_idx < qu_idx)
    return false;

  memset(result_ptr, '-', word_len);

  uint8_t qu_part_len = qu_idx + 2;

  // copy "...qu" part
  memcpy(result_ptr + word_len - qu_part_len, word, qu_part_len);

  // copy part after the "qu"
  memcpy(result_ptr, word + (qu_part_len), word_len - qu_part_len);

  memcpy(result_ptr + word_len, SUFFIX, 2);

  return true;
}

static bool fourth_rule(const char *word, char *result_ptr, uint8_t word_len) {
  uint8_t first_y_idx = 0;
  while (word[first_y_idx] && word[first_y_idx] != 'y')
    first_y_idx++;

  if (first_y_idx == 0 || first_y_idx >= word_len)
    return false;

  uint8_t first_vowel_idx = 0;
  while (word[first_vowel_idx] && !is_vowel(word[first_vowel_idx]))
    first_vowel_idx++;

  if (first_y_idx > first_vowel_idx)
    return false;

  memset(result_ptr, '-', word_len);

  // move the consonants preceding the `"y"`to the end of the word
  memcpy(result_ptr + word_len - first_y_idx, word, first_y_idx);

  memcpy(result_ptr, word + first_y_idx, word_len - first_y_idx);

  memcpy(result_ptr + word_len, SUFFIX, 2);

  return true;
}

static uint8_t get_words(const char *phrase, char **result_dest) {
  uint8_t phrase_len = strlen(phrase);

  if (phrase_len == 0)
    return 0;

  uint8_t word_count = 0;
  uint8_t word_start = 0, i = 0;

  while (i <= phrase_len) {
    if (phrase[i] == ' ' || phrase[i] == 0) {
      memcpy(result_dest[word_count], phrase + word_start, i - word_start);

      word_start = i + 1;
      word_count++;
    }

    i++;
  }

  return word_count;
}

char *translate(const char *phrase) {
  uint8_t phrase_len = strlen(phrase);
  char *result = calloc(MAX_RESULT_LEN, 1);

  if (!phrase_len)
    return result;

  char **words = malloc(MAX_WORD_COUNT * sizeof(char **));
  for (size_t i = 0; i < MAX_WORD_COUNT; i++) {
    words[i] = calloc(MAX_WORD_LEN, sizeof(char *));
  }

  uint8_t word_count = get_words(phrase, words);

  char *word;
  uint8_t word_len = 0, next_word_idx = 0;

  for (uint8_t word_idx = 0; word_idx < word_count; word_idx++) {
    word = words[word_idx];
    word_len = strlen(word);

    if (first_rule(word, result + next_word_idx, word_len)) {
      next_word_idx = strlen(result);
      result[next_word_idx++] = ' ';
      continue;
    }

    if (third_rule(word, result + next_word_idx, word_len)) {
      next_word_idx = strlen(result);
      result[next_word_idx++] = ' ';
      continue;
    }

    if (!is_vowel(word[0])) {
      if (fourth_rule(word, result + next_word_idx, word_len)) {
        next_word_idx = strlen(result);
        result[next_word_idx++] = ' ';
        continue;
      }

      if (second_rule(word, result + next_word_idx, word_len)) {
        next_word_idx = strlen(result);
        result[next_word_idx++] = ' ';
        continue;
      }
    }
  }

  for (size_t i = 0; i < MAX_WORD_COUNT; i++) {
    free(words[i]);
  }

  free(words);
  words = NULL;

  result[next_word_idx - 1] = 0;

  return result;
}
