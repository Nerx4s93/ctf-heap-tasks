# Use-After-Free — medium

## Условие

`Person` (24 байта) освобождается, но указатель остаётся. Затем программа
выделяет `Car` того же размера (24 байта) и даёт задать поля `year` и `trim`.

`Person.role` находится по смещению 16 и должен стать равным `0x000207D0`.

## Цель

Получить `person->role == 0x000207D0` через данные, записанные в `Car`.

## Запуск

### Локально

```bash
make
./libc/ld-linux-x86-64.so.2 --library-path ./libc ./task
```

### Docker

```bash
docker build -t preza/uaf-medium .
docker run --rm -it preza/uaf-medium
```

Для автоматической отправки ввода без TTY используйте `docker run --rm -i`.

Серверный запуск через общий `docker-compose.yml` описан в `tasks/README.md`.

## Подсказка

1. Удалите профиль.
2. Купите машину — `malloc(sizeof(Car))` вернёт тот же чанк.
3. Посмотрите на смещения: `Car.year` (uint16_t) и `Car.trim` (uint16_t)
   по смещениям 16 и 18 перекрывают `Person.role` (int).
4. Подберите год и комплектацию из допустимых диапазонов так, чтобы
   little-endian значение 4 байт стало `0x000207D0`.
