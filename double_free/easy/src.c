#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_SLOTS 32

typedef struct {
    char name[37];
} Car;

typedef struct {
    bool is_admin;
    char name[32];
    int age;
} Person;

static Car *cars[MAX_SLOTS];
static bool in_use[MAX_SLOTS];
static Person *person = NULL;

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

static int find_free_slot(void) {
    for (int i = 0; i < MAX_SLOTS; i++) {
        if (cars[i] == NULL)
            return i;
    }
    return -1;
}

static void give_flag(void) {
    system("cat flag.txt");
}

int main(void) {
    setbuf(stdout, NULL);

    puts("=== Double Free: easy ===");

    while (1) {
        puts("\n1. Добавить машину");
        puts("2. Освободить машину");
        puts("3. Переименовать машину");
        puts("4. Создать персонажа");
        puts("5. Показать персонажа");
        puts("6. Получить флаг");
        puts("0. Выход");
        printf("> ");

        int choice = read_int();

        if (choice == 1) {
            int slot = find_free_slot();
            if (slot < 0) {
                puts("Слоты закончились.");
                continue;
            }
            cars[slot] = malloc(sizeof(Car));
            if (cars[slot] == NULL)
                return 1;
            memset(cars[slot], 0, sizeof(Car));
            in_use[slot] = true;
            printf("Машина добавлена в слот %d.\n", slot);
        } else if (choice == 2) {
            printf("Номер слота: ");
            int slot = read_int();
            if (slot < 0 || slot >= MAX_SLOTS || cars[slot] == NULL) {
                puts("Неверный слот.");
                continue;
            }
            free(cars[slot]);
            in_use[slot] = false;
            puts("Машина освобождена.");
        } else if (choice == 3) {
            printf("Номер слота: ");
            int slot = read_int();
            if (slot < 0 || slot >= MAX_SLOTS || cars[slot] == NULL) {
                puts("Неверный слот.");
                continue;
            }
            if (!in_use[slot]) {
                puts("Слот освобождён, низя редактировать.");
                continue;
            }
            printf("Новое имя (до 36 символов): ");
            read_line(cars[slot]->name, sizeof(Car));
            puts("Имя изменено.");
        } else if (choice == 4) {
            if (person != NULL) {
                puts("Персонаж уже создан.");
                continue;
            }
            person = malloc(sizeof(Person));
            if (person == NULL)
                return 1;
            person->is_admin = false;
            strcpy(person->name, "Alex");
            person->age = 21;
            puts("Персонаж создан.");
        } else if (choice == 5) {
            if (person == NULL) {
                puts("Персонажа нет.");
            } else {
                printf("is_admin: %s\n", person->is_admin ? "true" : "false");
                printf("name: %.32s\n", person->name);
                printf("age: %d\n", person->age);
            }
        } else if (choice == 6) {
            if (person != NULL && person->is_admin) {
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
