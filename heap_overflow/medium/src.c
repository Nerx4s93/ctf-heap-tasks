#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define ROLE_MAGIC 0x0000C0DE

typedef struct {
    char name[24];
} Car;

typedef struct {
    char id[8]; /* 0..7 */
    int role;   /* 8..11 */
    int age;    /* 12..15 */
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

static void read_exact(void *buf, size_t n) {
    unsigned char *p = buf;
    size_t got = 0;

    while (got < n) {
        ssize_t r = read(0, p + got, n - got);
        if (r <= 0)
            break;
        got += (size_t)r;
    }
}

static void give_flag(void) {
    system("cat flag.txt");
}

int main(void) {
    setbuf(stdout, NULL);

    Car *car = malloc(sizeof(Car));
    void *guard = malloc(0x18);
    Person *person = malloc(sizeof(Person));
    if (car == NULL || guard == NULL || person == NULL)
        return 1;

    memset(car, 0, sizeof(Car));
    memset(person, 0, sizeof(Person));
    memcpy(person->id, "guest", 6);
    person->role = 0;
    person->age = 21;

    puts("=== Heap Overflow: medium ===");

    while (1) {
        puts("\n1. Показать профиль");
        puts("2. Ввести имя машины");
        puts("3. Получить флаг");
        puts("0. Выход");
        printf("> ");

        int choice = read_int();

        if (choice == 1) {
            printf("id: %.8s\n", person->id);
            printf("role: 0x%08x\n", (unsigned)person->role);
            printf("age: %d\n", person->age);
        } else if (choice == 2) {
            printf("Имя машины: ");
            read_exact(car->name, 80);
	    puts("Сохранено.");
        } else if (choice == 3) {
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
