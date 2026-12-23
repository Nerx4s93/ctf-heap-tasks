# Heap Overflow — medium

## Условие

В куче последовательно выделены:

1. `Car` (24 байта полезных данных);
2. промежуточный `guard`-чанк (malloc 0x18);
3. `Person` с полем `int role` по смещению 8.

Ввод имени машины читает ровно 80 байт и переполняет `Car`, проходя через
`guard` и заголовок `Person`.

## Цель

Сделать `person->role == 0x0000C0DE` и получить флаг.

## Запуск

### Локально

```bash
make
./libc/ld-linux-x86-64.so.2 --library-path ./libc ./task
```

### Docker

```bash
docker build -t preza/ho-medium .
docker run --rm -it preza/ho-medium
```

Для автоматической отправки ввода без TTY используйте `docker run --rm -i`.

Серверный запуск через общий `docker-compose.yml` описан в `tasks/README.md`.

## Подсказка

Приготовьте 80-байтный payload (например, через Python/pwntools):

- восстановите корректные размеры чанков `guard` и `Person` (`0x21`),
  чтобы последующий `system()` не падал на проверках аллокатора;
- не забудьте про `prev_size` и точное смещение `role`.

Удобно сначала посмотреть адреса и размеры чанков в gdb.
