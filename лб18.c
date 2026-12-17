#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <locale.h>

// =========================================================================
// ЗАДАНИЕ 1: Работа с точками на плоскости
// =========================================================================

// 1. Объявление структуры координатной точки
struct point {
    float x;
    float y;
    char name;
};

typedef struct point Point;

// 2. Отображение точки в отдельной функции
void put_point(Point z) {
    printf("point %c (%.1f, %.1f)\n", z.name, z.x, z.y);
}

// 3. Вычисление декартова расстояния между двумя точками
float dist(Point z, Point w) {
    return sqrtf((w.x - z.x) * (w.x - z.x) + (w.y - z.y) * (w.y - z.y));
}

// 4. Получение новой точки — середины отрезка между двумя точками
Point midpoint(Point z, Point w) {
    Point m;
    m.x = (z.x + w.x) / 2.0f;
    m.y = (z.y + w.y) / 2.0f;
    m.name = 'M';
    return m;
}

// 5*. Определение координатной четверти, к которой относится точка
int get_quadrant(Point z) {
    if (z.x > 0 && z.y > 0) return 1;
    if (z.x < 0 && z.y > 0) return 2;
    if (z.x < 0 && z.y < 0) return 3;
    if (z.x > 0 && z.y < 0) return 4;
    return 0; // на осях или в начале координат
}

// =========================================================================
// ЗАДАНИЕ 2: Текущее время + центрирование (п. 2.3)
// =========================================================================

// Вывод сообщения в центре строки экрана (80 символов) в рамке из '*'
void print_centered_window(const char* msg) {
    const int WIDTH = 80;
    const int BOX_W = 60; // ширина окна (по условию прямоугольное окно из *)
    const int INNER_W = BOX_W - 4;

    // Центрирование внутреннего текста (вариант 4 / общий вывод)
    char line[128];
    snprintf(line, sizeof(line), "%s", msg);
    int len = (int)strlen(line);

    // Если текст длиннее внутренней области — обрезаем для вывода
    if (len > INNER_W) {
        line[INNER_W] = '\0';
        len = INNER_W;
    }

    int left_pad = (INNER_W - len) / 2;
    int right_pad = INNER_W - len - left_pad;
    int outer_pad = (WIDTH - BOX_W) / 2;

    // Верхняя граница окна
    for (int i = 0; i < outer_pad; i++) putchar('*');
    putchar('*');
    for (int i = 0; i < BOX_W - 2; i++) putchar('*');
    putchar('*');
    for (int i = 0; i < outer_pad; i++) putchar('*');
    putchar('\n');

    // Строка с сообщением
    for (int i = 0; i < outer_pad; i++) putchar('*');
    putchar('*');
    putchar(' ');
    for (int i = 0; i < left_pad; i++) putchar('*');
    printf("%s", line);
    for (int i = 0; i < right_pad; i++) putchar('*');
    putchar(' ');
    putchar('*');
    for (int i = 0; i < outer_pad; i++) putchar('*');
    putchar('\n');

    // Нижняя граница окна
    for (int i = 0; i < outer_pad; i++) putchar('*');
    putchar('*');
    for (int i = 0; i < BOX_W - 2; i++) putchar('*');
    putchar('*');
    for (int i = 0; i < outer_pad; i++) putchar('*');
    putchar('\n');
}

int main(void) {
    setlocale(LC_ALL, "");

    // =====================================================================
    // ЗАДАНИЕ 1
    // =====================================================================
    puts("================ ЗАДАНИЕ 1: Точки на плоскости ================");

    Point b, a;
    a = (Point){ 1.f, 2.f, 'A' }; // инициализация структуры
    b.name = 'B'; b.x = 5.f; b.y = -3.f; // инициализация полей

    put_point(a);
    put_point(b);

    printf("Расстояние между A и B: %.3f\n", dist(a, b));

    Point mid = midpoint(a, b);
    printf("Середина отрезка AB: ");
    put_point(mid);

    printf("Точка A в %d четверти\n", get_quadrant(a));
    printf("Точка B в %d четверти\n", get_quadrant(b));

    // Ввод двух точек пользователем для вычисления средней (п. 4)
    Point p1, p2;
    puts("\nВведите первую точку (x y имя), например: 2.5 -1.5 C:");
    scanf("%f %f %c", &p1.x, &p1.y, &p1.name);
    puts("Введите вторую точку (x y имя), например: -4 3.5 D:");
    scanf("%f %f %c", &p2.x, &p2.y, &p2.name);

    Point user_mid = midpoint(p1, p2);
    printf("Средняя точка введенных точек: ");
    put_point(user_mid);

    // =====================================================================
    // ЗАДАНИЕ 2: Вывод текущего времени (localtime, struct tm, sprintf)
    // =====================================================================
    puts("\n================ ЗАДАНИЕ 2: Текущее время ================");

    time_t t;
    struct tm* mytime;
    t = time(NULL);
    mytime = localtime(&t);

    const char* weekdays[] = {
        "воскресенье", "понедельник", "вторник", "среда",
        "четверг", "пятница", "суббота"
    };

    char time_str[128];
    char full_str[128];
    char pair_str[128];

    // Формирование строки через sprintf
    sprintf(time_str, "Текущее время: %02d:%02d:%02d",
        mytime->tm_hour, mytime->tm_min, mytime->tm_sec);

    sprintf(full_str, "Дата: %02d.%02d.%04d (%s)",
        mytime->tm_mday, mytime->tm_mon + 1, mytime->tm_year + 1900,
        weekdays[mytime->tm_wday]);

    // Вариант 4 по времени: с начала суток / первой пары прошло h часов m минут
    sprintf(pair_str, "С начала суток прошло: %d ч %d мин",
        mytime->tm_hour, mytime->tm_min);

    puts(time_str);
    puts(full_str);
    puts(pair_str);

    // Задание 2.3: вывод в центре экрана (80 символов) в прямоугольном окне
    puts("\n--- Задание 2.3: Окно по центру экрана (80 символов) ---");
    print_centered_window(time_str);
    print_centered_window(full_str);
    print_centered_window(pair_str);

    return 0;
}