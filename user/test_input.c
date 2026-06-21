#include "kernel/types.h"
#include "user/user.h"

// Переменная для хранения текущего состояния рандома (сид)
unsigned long next_random = 1;

// Функция, которая генерирует следующее случайное число
int
rand(void)
{
  // Классическая формула LCG (используется в glibc / POSIX)
  next_random = next_random * 1103515245 + 12345;
  return (unsigned int)(next_random / 65536) % 32768;
}

// Функция для установки начального значения (зерна) рандома
void
srand(unsigned int seed)
{
  next_random = seed;
}

// Вспомогательная функция для получения числа в диапазоне [min, max]
int
rand_range(int min, int max)
{
  return min + (rand() % (max - min + 1));
}




int SIZE_X, SIZE_Y;

int coord_x, coord_y;

unsigned char last_dir;

int apple_x, apple_y;

int score = 0;

void move_right()
{
  coord_x += 1;
}
void move_top()
{
  coord_y -= 1;
}
void move_left()
{
  coord_x -= 1;
}
void move_down()
{
  coord_y += 1;
}


int
main(void)
{
  SIZE_X = 20;
  SIZE_Y = 10;

  coord_x = SIZE_X / 2;
  coord_y = SIZE_Y / 2;

  last_dir = 'd';

  char lines[SIZE_Y][SIZE_X];

  typedef void (*KeyHandler)(void);
  KeyHandler handlers[256] = {0};

  handlers['d'] = move_right;
  handlers['w'] = move_top;
  handlers['a'] = move_left;
  handlers['s'] = move_down;

  for (int i = 0; i < SIZE_X; i++) {
    lines[0][i] = '#';
    lines[SIZE_Y - 1][i] = '#';
  }

  for (int i = 1; i < SIZE_Y - 1; i++) {
    lines[i][0] = '#';
    lines[i][SIZE_X - 1] = '#';

    for (int j = 1; j < SIZE_X - 1; j++) {
      lines[i][j] = ' ';
    }
  }
  
  printf("Press any key to start...\n");
  unsigned int seed = 0;
  setraw(1);
 
  while (1) {
    int k = getch();
    if (k != -1) break;
    seed++;
    pause(1);
  }

  srand(seed);
  int key = -1;

  apple_x = rand_range(1, SIZE_X - 2);
  apple_y = rand_range(1, SIZE_Y - 2);
  while (apple_x == coord_x && apple_y == coord_y)
  {
    apple_x = rand_range(1, SIZE_X - 2);
    apple_y = rand_range(1, SIZE_Y - 2);
  }
  

  while (1) {
    while ((key = getch()) != -1) {
      if (key == 'w' || key == 'a' || key == 's' || key == 'd') {
        last_dir = key;
      }

      if (key == 'q') {
        setraw(0);
        exit(0);
      }
    }
    
    handlers[last_dir]();

    
    lines[apple_y][apple_x] = '@';

    lines[coord_y][coord_x] = '$';

    if (coord_x == apple_x && coord_y == apple_y) {
      score += 1;
      apple_x = rand_range(1, SIZE_X - 2);
      apple_y = rand_range(1, SIZE_Y - 2);
      while (apple_x == coord_x && apple_y == coord_y)
      {
        apple_x = rand_range(1, SIZE_X - 2);
        apple_y = rand_range(1, SIZE_Y - 2);
      }
      lines[apple_y][apple_x] = '@';
    }

    for (int i = 0; i < SIZE_Y; i++) {
      for (int j = 0; j < SIZE_X; j++) {
        printf("%c", lines[i][j]);
      }
      printf("\n");
    }
    printf("score:%d\n", score);

    if (coord_x == 0 || coord_x == SIZE_X - 1 || coord_y == 0 || coord_y == SIZE_Y - 1) {
      printf("you lose\n");
      setraw(0);
      exit(0);
    }

    lines[coord_y][coord_x] = ' ';
    
    pause(7);
  }
  
  setraw(0);
  exit(0);
}