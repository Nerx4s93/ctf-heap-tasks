FROM ubuntu:22.04

WORKDIR /challenge
COPY task /challenge/task
COPY flag.txt /challenge/flag.txt
COPY libc /opt/glibc-2.34

RUN apt-get update \
    && apt-get install -y --no-install-recommends socat \
    && rm -rf /var/lib/apt/lists/* \
    && chmod 755 /challenge/task /opt/glibc-2.34/ld-linux-x86-64.so.2 \
    && chmod 644 /challenge/flag.txt /opt/glibc-2.34/libc.so.6

EXPOSE 5000

# Локальный запуск: задача запускается напрямую.
# Серверный режим (socat, новый процесс на соединение) задаётся в docker-compose.yml.
ENTRYPOINT ["/opt/glibc-2.34/ld-linux-x86-64.so.2", "--library-path", "/opt/glibc-2.34", "/challenge/task"]
