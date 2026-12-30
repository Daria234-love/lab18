#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <locale.h>


typedef struct point {
    float x;
    float y;
    char name;
} Point;

void put_point(Point z)
{
    printf("point %c (%.1f, %.1f)\n", z.name, z.x, z.y);
}


float dist(Point z, Point w)
{
    float dx = z.x - w.x;
    float dy = z.y - w.y;
    return sqrtf(dx * dx + dy * dy);
}


Point middle(Point z, Point w, char name)
{
    Point m;
    m.x = (z.x + w.x) / 2.0f;
    m.y = (z.y + w.y) / 2.0f;
    m.name = name;
    return m;
}


int quadrant(Point z)
{
    if (z.x > 0 && z.y > 0) return 1;
    if (z.x < 0 && z.y > 0) return 2;
    if (z.x < 0 && z.y < 0) return 3;
    if (z.x > 0 && z.y < 0) return 4;
    return 0;
}


void print_centered_box(const char *msg)
{
    const int width = 80;
    char line[81];
    int len = (int)strlen(msg);
    int left_pad = (width - len) / 2;
    if (left_pad < 0) left_pad = 0;

   
    for (int i = 0; i < width; i++) putchar('*');
    putchar('\n');

  
    memset(line, '*', width);
    line[width] = '\0';
    for (int i = 0; i < len && (left_pad + i) < width; i++)
    {
        line[left_pad + i] = msg[i];
    }
    puts(line);

  
    for (int i = 0; i < width; i++) putchar('*');
    putchar('\n');
}


typedef struct student {
    char surname[50];
    char name[50];
    char group[20];
    int birth_year;
    float avg_score;
} Student;

void print_student(Student s)
{
    printf("Студент: %s %s\n", s.surname, s.name);
    printf("Группа: %s\n", s.group);
    printf("Год рождения: %d\n", s.birth_year);
    printf("Средний балл: %.2f\n", s.avg_score);
}

int main(void)
{
    setlocale(LC_ALL, "RUS");


    printf("=== ЗАДАНИЕ 1 (структура Point) ===\n");
    Point b = { 1.0f, 2.0f, 'B' };
    Point a = { 5.0f, -2.0f, 'A' };

    put_point(b);
    put_point(a);

    printf("Расстояние между B и A = %.3f\n", dist(b, a));

    Point mid = middle(b, a, 'M');
    printf("Середина отрезка BA: ");
    put_point(mid);

    int q = quadrant(a);
    if (q != 0)
        printf("Точка A находится в %d-й координатной четверти.\n", q);
    else
        printf("Точка A лежит на координатной оси.\n");


    printf("\n=== ЗАДАНИЕ 2 (время и дата, struct tm) ===\n");
    struct tm *mytime;
    time_t t;
    char buf[128];

    t = time(NULL);
    mytime = localtime(&t);

    sprintf(buf, "Moskovskoe vremya %02d:%02d:%02d",
            mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
    puts(buf);

    const char *weekdays[] = {
        "Воскресенье", "Понедельник", "Вторник", "Среда",
        "Четверг", "Пятница", "Суббота"
    };
    sprintf(buf, "День недели: %s", weekdays[mytime->tm_wday]);


    printf("\nЗадание 2.3 (форматированный вывод по центру):\n");
    print_centered_box(buf);


    printf("\n=== ЗАДАНИЕ 3 (создание и вывод структуры) ===\n");
    Student st;
    strcpy(st.surname, "Иванов");
    strcpy(st.name, "Алексей");
    strcpy(st.group, "ИТ-21");
    st.birth_year = 2005;
    st.avg_score = 4.65f;

    print_student(st);

    return 0;
}