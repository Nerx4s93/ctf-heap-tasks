#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define ROLE_MAGIC 0x00010002

typedef struct {
    char name[16]; /* 0..15 */
    int role;      /* 16..19 */
    int age;       /* 20..23 */
} Person;

typedef struct {
    char plate[16]; /* 0..15 */
    uint16_t speed; /* 16..17 */
    uint16_t power; /* 18..19 */
    int year;       /* 20..23 */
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

    puts("=== Type Confusion: medium ===");

    while (1) {
        puts("\n1. Показать профиль");
        puts("2. Задать номер машины");
        puts("3. Настроить двигатель (speed, power)");
        puts("4. Получить флаг");
        puts("0. Выход");
        printf("> ");

        int choice = read_int();

        if (choice == 1) {
            printf("name: %.16s\n", person->name);
            printf("role: 0x%08x\n", (unsigned)person->role);
            printf("age: %d\n", person->age);
        } else if (choice == 2) {
            Car *car = (Car *)person;
            printf("Номер машины: ");
            read_line(car->plate, sizeof(car->plate));
            puts("Сохранено.");
        } else if (choice == 3) {
            Car *car = (Car *)person;
            int speed, power;

            printf("speed (1..1000): ");
            speed = read_int();
            if (speed < 1 || speed > 1000) {
                puts("Недопустимая скорость.");
                continue;
            }

            printf("power (1..1000): ");
            power = read_int();
            if (power < 1 || power > 1000) {
                puts("Недопустимая мощность.");
                continue;
            }

            car->speed = (uint16_t)speed;
            car->power = (uint16_t)power;
            puts("Двигатель настроен.");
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
