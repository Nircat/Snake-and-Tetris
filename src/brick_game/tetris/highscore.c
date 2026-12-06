#include "highscore.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SCORE_FILE_NAME ".brickgame_tetris_score"

static int GetScorePath(char* buf, size_t size) {
#ifdef SCORE_FILE
  int n = snprintf(buf, size, "%s", SCORE_FILE);
#else
  const char* home = getenv("HOME");
  int n;
  if (home && *home) {
    n = snprintf(buf, size, "%s/%s", home, SCORE_FILE_NAME);
  } else {
    n = snprintf(buf, size, "%s", SCORE_FILE_NAME);
  }
#endif
  return (n > 0 && (size_t)n < size) ? 0 : -1;
}

int LoadHighScore(void) {
  char path[512];
  int score = 0;
  if (GetScorePath(path, sizeof(path)) != 0) return 0;

  FILE* f = fopen(path, "r");
  if (!f) return 0;
  if (fscanf(f, "%d", &score) != 1 || score < 0) score = 0;
  fclose(f);
  return score;
}

int SaveHighScore(int score) {
  char path[512];
  if (GetScorePath(path, sizeof(path)) != 0) return -1;

  FILE* f = fopen(path, "w");
  if (!f) return -1;
  int rc = (fprintf(f, "%d\n", score) > 0) ? 0 : -1;
  if (fclose(f) != 0) rc = -1;
  return rc;
}