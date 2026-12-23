# Задачи: ошибки работы с кучей

10 задач по 4 уязвимостям. В CTFd для каждой уязвимости создаётся отдельная
категория (`Category`, отдельный заголовок раздела):

| Категория CTFd | Easy | Medium | Hard |
|---|---|---|---|
| Type Confusion | `type_confusion/easy` | `type_confusion/medium` | — |
| Use-After-Free | `use_after_free/easy` | `use_after_free/medium` | `use_after_free/hard` |
| Heap Overflow | `heap_overflow/easy` | `heap_overflow/medium` | `heap_overflow/hard` |
| Double Free | `double_free/easy` | `double_free/medium` | — |

Внутри каждой категории создаются отдельные челленджи по уровням сложности
из таблицы.

## Что прикладывать к задаче

К каждому челленджу прикладываются:

- исходный код задачи — `src.c`;
- собранный бинарник — `task`;
- адрес сервера — `ip:port` (указать в описании задачи или в поле Connection Info).

Текст условия и подсказка берутся из `README.md` соответствующей задачи.
`flag.txt`, `Dockerfile` и `libc/` участникам не прикладываются.

Для задачи поднимается один общий TCP-сервер: все участники подключаются к
одному и тому же `ip:port`. Каждое новое соединение запускает отдельный
процесс `task`, поэтому участники не мешают друг другу.

## Серверный запуск

`docker-compose.yml` собирает и поднимает все 10 задач как TCP-серверы.
В контейнере установлен `socat`; он слушает порт `5000` внутри контейнера с
опцией `fork`, поэтому на каждое подключение создаётся новый процесс задачи.

Перед запуском замените тестовые значения `FLAG{test_...}` в `flag.txt`
каждой задачи на реальные флаги и пересоберите образы.

| Задача | Сервис | Внешний порт |
|---|---|---|
| Type Confusion — easy | `tc-easy` | `30001` |
| Type Confusion — medium | `tc-medium` | `30002` |
| Use-After-Free — easy | `uaf-easy` | `30003` |
| Use-After-Free — medium | `uaf-medium` | `30004` |
| Use-After-Free — hard | `uaf-hard` | `30005` |
| Heap Overflow — easy | `ho-easy` | `30006` |
| Heap Overflow — medium | `ho-medium` | `30007` |
| Heap Overflow — hard | `ho-hard` | `30008` |
| Double Free — easy | `df-easy` | `30009` |
| Double Free — medium | `df-medium` | `30010` |

Из каталога `tasks`:

```bash
# бинарники, если исходники менялись
for d in */*/; do (cd "$d" && make); done

# образы и запуск всех серверов
./build_docker.sh
docker compose up -d
docker compose ps

# проверка подключения
nc 127.0.0.1 30001

# остановка
docker compose down
```

На сервере должны быть открыты порты `30001–30010/TCP`; в CTFd указывается
внешний `ip:port` нужной задачи. `Dockerfile` без compose по-прежнему
запускает задачу напрямую, например:

```bash
docker run --rm -i preza/tc-easy:latest
```

Все задачи используют вложенную glibc 2.34 с отключённым safe-linking.
Успешная эксплуатация должна только получить флаг; интерактивный шелл
задачами не предусмотрен.

## Проверка

Из корня репозитория:

```bash
python3 solutions/test_all.py
python3 solutions/test_all.py --docker
```
