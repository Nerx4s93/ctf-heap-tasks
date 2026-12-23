#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    char name[8];
} Car;

typedef struct {
    bool is_admin;
    char name[32];
    int age;
} Person;

static void read_line(char *buf, size_t size) {
    size_t i = 0;
    char c;

    while (i + 1 < size && read(0, &c, 1) == 1) {
        if (c == '\n')
            break;
        buf[i++] = c;
    }
    buf[i] = '\0';
}

static int read_int(void) {
    char buf[32];
    read_line(buf, sizeof(buf));
    return atoi(buf);
}

static void give_flag(void) {
    system("cat flag.txt");
}

int main(void) {
    setbuf(stdout, NULL);

    Car *car = malloc(sizeof(Car));
    Person *person = malloc(sizeof(Person));
    if (car == NULL || person == NULL)
        return 1;

    memset(car, 0, sizeof(Car));
    person->is_admin = false;
    strcpy(person->name, "Alex");
    person->age = 21;

    puts("=== Heap Overflow: easy ===");

    while (1) {
        puts("\n1. Показать профиль");
        puts("2. Ввести имя машины");
        puts("3. Получить флаг");
        puts("0. Выход");
        printf("> ");

        int choice = read_int();

        if (choice == 1) {
            printf("is_admin: %s\n", person->is_admin ? "true" : "false");
            printf("name: %.32s\n", person->name);
            printf("age: %d\n", person->age);
        } else if (choice == 2) {
            printf("Имя машины: ");
            read_line(car->name, 0x100);
            puts("Сохранено.");
        } else if (choice == 3) {
            if (person->is_admin) {
                puts("Доступ разрешён!");
                give_flag();
            } else {
                puts("Отказано: вы не администратор.");
            }
        } else if (choice == 0) {
            break;
        } else {
            puts("Неверный пункт.");
        }
    }

    return 0;
}
