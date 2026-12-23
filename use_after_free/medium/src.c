#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define ROLE_MAGIC 0x000207D0

typedef struct {
    char name[16]; /* 0..15 */
    int role;      /* 16..19 */
    int age;       /* 20..23 */
} Person;

typedef struct {
    char model[8];   /* 0..7 */
    uint16_t speed;  /* 8..9 */
    uint16_t power;  /* 10..11 */
    char vin[4];     /* 12..15 */
    uint16_t year;   /* 16..17 */
    uint16_t trim;   /* 18..19 */
    int mileage;     /* 20..23 */
} Car;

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

    Person *person = malloc(sizeof(Person));
    if (person == NULL)
        return 1;

    strcpy(person->name, "Alex");
    person->role = 0;
    person->age = 21;

    Car *car = NULL;

    puts("=== Use-After-Free: medium ===");

    while (1) {
        puts("\n1. Показать профиль");
        puts("2. Удалить профиль");
        puts("3. Купить машину");
        puts("4. Получить флаг");
        puts("0. Выход");
        printf("> ");

        int choice = read_int();

        if (choice == 1) {
            printf("name: %.16s\n", person->name);
            printf("role: 0x%08x\n", (unsigned)person->role);
            printf("age: %d\n", person->age);
        } else if (choice == 2) {
            free(person);
            puts("Профиль удалён.");
        } else if (choice == 3) {
            if (car != NULL) {
                puts("Машина уже есть.");
                continue;
            }

            Car *new_car = malloc(sizeof(Car));
            if (new_car == NULL)
                return 1;
            memset(new_car, 0, sizeof(Car));

            printf("model (до 7 символов): ");
            read_line(new_car->model, sizeof(new_car->model));

            printf("year (1900..2100): ");
            int year = read_int();
            if (year < 1900 || year > 2100) {
                puts("Недопустимый год.");
                free(new_car);
                continue;
            }

            printf("trim (1..4): ");
            int trim = read_int();
            if (trim < 1 || trim > 4) {
                puts("Недопустимая комплектация.");
                free(new_car);
                continue;
            }

            new_car->year = (uint16_t)year;
            new_car->trim = (uint16_t)trim;
            car = new_car;
            puts("Машина куплена.");
        } else if (choice == 4) {
            if (person->role == ROLE_MAGIC) {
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
