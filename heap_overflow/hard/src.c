#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    char name[24];
} Buf;

typedef struct {
    int role;      /* 0..3 */
    char name[8];  /* 4..11 */
    int age;       /* 12..15 */
} Person;

static Buf *a;
static Buf *b;
static Person *person;
static void *overlay = NULL;
static size_t overlay_size = 0;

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

static size_t read_size(void) {
    char buf[64];
    read_line(buf, sizeof(buf));
    return (size_t)strtoull(buf, NULL, 0);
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

    a = malloc(sizeof(Buf));
    b = malloc(sizeof(Buf));
    person = malloc(sizeof(Person));
    if (a == NULL || b == NULL || person == NULL)
        return 1;

    memset(a, 0, sizeof(Buf));
    memset(b, 0, sizeof(Buf));
    memset(person, 0, sizeof(Person));
    memcpy(person->name, "guest", 6);
    person->role = 0;
    person->age = 21;

    puts("=== Heap Overflow: hard ===");

    while (1) {
        puts("\n1. Показать профиль");
        puts("2. Редактировать A");
        puts("3. Освободить B");
        puts("4. Выделить overlay");
        puts("5. Редактировать overlay");
        puts("6. Получить флаг");
        puts("0. Выход");
        printf("> ");

        int choice = read_int();

        if (choice == 1) {
            printf("role: 0x%08x\n", (unsigned)person->role);
            printf("name: %.8s\n", person->name);
            printf("age: %d\n", person->age);
        } else if (choice == 2) {
            printf("Данные A: ");
            read_exact(a->name, 48);
            puts("A изменена.");
        } else if (choice == 3) {
            free(b);
            puts("B освобождён.");
        } else if (choice == 4) {
            if (overlay != NULL) {
                puts("Overlay уже выделен.");
            } else {
                printf("Размер запроса: ");
                size_t request = read_size();
                if (request < 1 || request > 0x400) {
                    puts("Недопустимый размер.");
                    continue;
                }

                overlay = malloc(request);
                if (overlay == NULL)
                    return 1;
                overlay_size = request;
                printf("Overlay выделен: запрошено %zu байт.\n", request);
            }
        } else if (choice == 5) {
            if (overlay == NULL) {
                puts("Сначала выделите overlay.");
            } else {
                printf("Данные overlay (%zu байт): ", overlay_size);
                read_exact(overlay, overlay_size);
                puts("Overlay изменён.");
            }
        } else if (choice == 6) {
            if (person->role == 1) {
                puts("Доступ разрешён!");
                give_flag();
            } else {
                puts("Отказано: role != 1.");
            }
        } else if (choice == 0) {
            break;
        } else {
            puts("Неверный пункт.");
        }
    }

    return 0;
}
