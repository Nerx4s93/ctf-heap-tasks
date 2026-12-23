#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define NOTE_SIZE 0x30

typedef struct __attribute__((aligned(16))) {
    int is_admin;
    char pad[0x3c];
} AdminState;

AdminState g_admin;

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

static void dump_hex(const unsigned char *p, size_t n) {
    for (size_t i = 0; i < n; i++)
        printf("%02x", p[i]);
    putchar('\n');
}

static void give_flag(void) {
    system("cat flag.txt");
}

int main(void) {
    setbuf(stdout, NULL);

    unsigned char *note0 = malloc(NOTE_SIZE);
    unsigned char *note1 = malloc(NOTE_SIZE);
    if (note0 == NULL || note1 == NULL)
        return 1;

    memset(note0, 0, NOTE_SIZE);
    memset(note1, 0, NOTE_SIZE);

    puts("=== Use-After-Free: hard ===");

    while (1) {
        puts("\n1. Показать note0 (hex)");
        puts("2. Показать note1 (hex)");
        puts("3. Освободить note0");
        puts("4. Освободить note1");
        puts("5. Редактировать note0 (ровно 0x30 байт)");
        puts("6. Редактировать note1 (ровно 0x30 байт)");
        puts("7. Новая заметка (malloc 0x30 + 0x30 байт ввода)");
        puts("8. Получить флаг");
        puts("0. Выход");
        printf("> ");

        int choice = read_int();

        if (choice == 1) {
            dump_hex(note0, NOTE_SIZE);
        } else if (choice == 2) {
            dump_hex(note1, NOTE_SIZE);
        } else if (choice == 3) {
            free(note0);
            puts("note0 освобождена.");
        } else if (choice == 4) {
            free(note1);
            puts("note1 освобождена.");
        } else if (choice == 5) {
            read_exact(note0, 0x30);
            puts("note0 изменена.");
        } else if (choice == 6) {
            read_exact(note1, 0x30);
            puts("note1 изменена.");
        } else if (choice == 7) {
            unsigned char *n = malloc(NOTE_SIZE);
            if (n == NULL)
                return 1;
            read_exact(n, 0x30);
            puts("Заметка создана.");
        } else if (choice == 8) {
            if (g_admin.is_admin) {
                puts("Доступ разрешён!");
                give_flag();
            } else {
                puts("Отказано: is_admin == 0.");
            }
        } else if (choice == 0) {
            break;
        } else {
            puts("Неверный пункт.");
        }
    }

    return 0;
}
