# Type Confusion — medium

## Условие

`Person` и `Car` снова занимают один и тот же чанк (24 байта), но теперь
проверяется точное значение `person->role == 0x00010002`.

Через меню «Настроить двигатель» можно задавать только два 16-битных поля
`Car.speed` и `Car.power`. Оба должны быть в диапазоне 1..1000.

## Цель

Получить `role == 0x00010002`.

## Запуск

### Локально

```bash
make
./libc/ld-linux-x86-64.so.2 --library-path ./libc ./task
```

### Docker

```bash
docker build -t preza/tc-medium .
docker run --rm -it preza/tc-medium
```

Для автоматической отправки ввода без TTY используйте `docker run --rm -i`.

Серверный запуск через общий `docker-compose.yml` описан в `tasks/README.md`.

## Подсказка

Посмотрите на смещения полей:

- `Person.role` — 4 байта по смещению 16;
- `Car.speed` — `uint16_t` по смещению 16;
- `Car.power` — `uint16_t` по смещению 18.

Архитектура little-endian: младшие 16 бит `role` берутся из `speed`,
старшие — из `power`.
