#ifndef HIGHSCORE_H_
#define HIGHSCORE_H_

int LoadHighScore(void);       // 0, если файла нет или он битый
int SaveHighScore(int score);  // 0 = успех, -1 = ошибка

#endif  // HIGHSCORE_H_