#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>

// Структура (Вариант 4: 4 поля — фамилия, имя, отчество, номер зачётки/ID)
typedef struct {
    char last_name[32];     // Фамилия
    char first_name[32];    // Имя
    char middle_initial[8]; // Инициал/отчество
    unsigned long id;       // Номер зачётки / ID (4-е поле варианта)
} Student;

// Функция заполнения полей структуры с клавиатуры
void input_student(Student* s) {
    printf("Введите фамилию: ");
    scanf("%31s", s->last_name);
    printf("Введите имя: ");
    scanf("%31s", s->first_name);
    printf("Введите инициал (отчество): ");
    scanf("%7s", s->middle_initial);
    printf("Введите номер зачётки (ID): ");
    scanf("%lu", &s->id);
}

// Функция вывода структуры в требуемом формате:
// Dribble, Flossie M. — 302039823
void print_student(const Student* s) {
    printf("%s, %s %s — %lu\n",
        s->last_name, s->first_name, s->middle_initial, s->id);
}

int main(void) {
    setlocale(LC_ALL, "");

    puts("=== ЗАДАНИЕ 3 (Вариант 4): Структура Student ===");

    // 1. Создание и заполнение полей одной структуры с клавиатуры
    Student user_student;
    puts("\n--- Ручной ввод данных студента ---");
    input_student(&user_student);
    puts("Результат:");
    print_student(&user_student);

    // 2. Инициализация массива из 5 структур (по примеру из задания)
    puts("\n--- Массив из 5 структур (инициализация) ---");
    Student group[5] = {
        { "Dribble",  "Flossie", "M.", 302039823UL },
        { "Ivanov",   "Petr",    "A.", 302039824UL },
        { "Petrova",  "Anna",    "S.", 302039825UL },
        { "Sidorov",  "Ivan",    "V.", 302039826UL },
        { "Smirnova", "Olga",    "D.", 302039827UL }
    };

    for (int i = 0; i < 5; i++) {
        print_student(&group[i]);
    }

    return 0;
}