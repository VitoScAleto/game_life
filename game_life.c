#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>

#define HEIGHT 80
#define WIDHT 25

char current[WIDHT][HEIGHT];
    char next[WIDHT][HEIGHT];


int count_neighbors(int y, int x) {
    int count = 0;
    
    // Проверяем все 8 соседей
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;  // пропускаем саму клетку
            
            int ny = y + i;
            int nx = x + j;
            
            // Проверяем границы (тороидальное поле)
            if (ny < 0) ny = WIDHT - 1;
            if (ny >= WIDHT) ny = 0;
            if (nx < 0) nx = HEIGHT  - 1;
            if (nx >= HEIGHT ) nx = 0;
            
            if (current[ny][nx] == 'o') count++;
        }
    }
    
    return count;
}

void next_generation() {
    for (int i = 0; i < WIDHT; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int neighbors = count_neighbors(i, j);
           
            if (current[i][j]) {  // если клетка жива
                next[i][j] = (neighbors == 2 || neighbors == 3) ? 'o' : ' ';
            } else {  // если клетка мертва
                next[i][j] = (neighbors == 3) ? 'o' : ' ';
            }
        }
    }
    
    // Копируем next в current
    for (int i = 0; i < WIDHT; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            current[i][j] = next[i][j];
        }
    }
}
void draw_field(WINDOW *win) {
    werase(win);
    box(win, 0, 0);
    
    
    // Отрисовка клеток
    for (int i = 0; i < WIDHT; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (current[i][j] == 'o') {
                mvwaddch(win, i+1, j+1, 'o');  // живая клетка
            } else {
                mvwaddch(win, i+1, j+1, ' ');  // мертвая клетка
            }
        }
    }
    
    
}
void init_glider() {
    // Очищаем поле пробелами
    for (int i = 0; i < WIDHT; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            current[i][j] = ' ';
        }
    }
    
    // НАСТОЯЩИЙ ГЛАЙДЕР (движется вниз-вправо)
    int center_y = WIDHT / 2;
    int center_x = HEIGHT / 2;
    
    // Координаты глайдера (относительно центра)
    current[center_y - 1][center_x]     = 'o';  // верх
    current[center_y][center_x + 1]     = 'o';  // середина справа
    current[center_y + 1][center_x - 1] = 'o';  // низ слева
    current[center_y + 1][center_x]     = 'o';  // низ центр
    current[center_y + 1][center_x + 1] = 'o';  // низ справа
    
    // ИЛИ более читаемая версия:
    /*
    int y = center_y;
    int x = center_x;
    
    current[y-1][x]   = '#';  //  .
    current[y][x+1]   = '#';  //   .
    current[y+1][x-1] = '#';  // # # #
    current[y+1][x]   = '#';
    current[y+1][x+1] = '#';
    */
}
int main() {
    
    // Инициализация ncurses (минимум)
    initscr();          // инициализация
    cbreak();           // отключить буферизацию
    noecho();           // не показывать вводимые символы
    curs_set(0);        // скрыть курсор
    
    // Создаем простое окно
     WINDOW *win = newwin(WIDHT + 2, HEIGHT + 2, 1, 1);
    
    // Настройки скорости
    int speed = 1000000;    // 100ms задержка
    int running = 1;
   
    init_glider();
    // Основной цикл
    while (running) {
        // Очищаем окно
        werase(win);
        
        
        draw_field(win);
        
      
        
        // Обновляем экран
        wrefresh(win);
        
     
        
        // Проверяем нажатия клавиш (неблокирующе)
        nodelay(stdscr, TRUE);
        int ch = getch();
        
        if (ch != ERR) {
            if (ch == 'a' || ch == 'A') {
                if (speed > 30000) speed -= 20000;  // ускорить
            } else if (ch == 'z' || ch == 'Z') {
                if (speed < 500000) speed += 20000; // замедлить
            } else if (ch == ' ' || ch == 'q' || ch == 27) {
                running = 0;  // выход
            }
        }
        next_generation();
        // ЗАДЕРЖКА - используем ncurses только для этого
        usleep(speed);
    }
    
    // Завершение
    delwin(win);
    endwin();
    return 0;
}