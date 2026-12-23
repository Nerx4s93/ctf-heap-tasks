#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_SLOTS 32
#define ROLE_MAGIC 0x000207D0

typedef struct {
    char model[8];   /* 0..7 */
    uint16_t year;   /* 8..9 */
    uint16_t trim;   /* 10..11 */
    int mileage;     /* 12..15 */
} Car;

typedef struct {
    char name[8]; /* 0..7 */
    int role;     /* 8..11 */
    int age;      /* 12..15 */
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

    puts("=== Double Free: medium ===");

    while (1) {
        puts("\n1. Добавить машину");
        puts("2. Освободить машину");
        puts("3. Настроить машину (year, trim)");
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
            if (slot < 0 || slot >= MAX_SLOTS || cars[slot] == NULL || !in_use[slot]) {
                puts("Неверный слот.");
                continue;
            }

            printf("year (1900..2100): ");
            int year = read_int();
            if (year < 1900 || year > 2100) {
                puts("Недопустимый год.");
                continue;
            }

            printf("trim (1..4): ");
            int trim = read_int();
            if (trim < 1 || trim > 4) {
                puts("Недопустимая комплектация.");
                continue;
            }

            cars[slot]->year = (uint16_t)year;
            cars[slot]->trim = (uint16_t)trim;
            puts("Машина настроена.");
        } else if (choice == 4) {
            if (person != NULL) {
                puts("Персонаж уже создан.");
                continue;
            }
            person = malloc(sizeof(Person));
            if (person == NULL)
                return 1;
            memcpy(person->name, "Alex", 5);
            person->role = 0;
            person->age = 21;
            puts("Персонаж создан.");
        } else if (choice == 5) {
            if (person == NULL) {
                puts("Персонажа нет.");
            } else {
                printf("name: %.8s\n", person->name);
                printf("role: 0x%08x\n", (unsigned)person->role);
                printf("age: %d\n", person->age);
            }
        } else if (choice == 6) {
            if (person != NULL && person->role == ROLE_MAGIC) {
                puts("Доступ разрешён!");
                give_flag();
            } else {
                puts("Отказано: role не совпадает с магическим значением.");
            }
        } else if (choice == 0) {
            break;
        } else {
            puts("Неверный пункт.");
        }
    }

    return 0;
}
