# MySyslog — практические задания

Вариант с JSON-журналом демона по умолчанию и интервалом записи 3 секунды. Учебный проект для Linux: консольная утилита Bash и расширяемая система журналирования на C.

## Сборка

На Debian 12/13 или совместимой Ubuntu:

```bash
sudo apt update
sudo apt install -y build-essential pkg-config libjson-c-dev dpkg-dev git python3
make all
make test
make repo
```

`make deb` создаёт шесть пакетов в `build/packages`; `make repo` создаёт локальный APT-репозиторий в `repo`; `make clean` удаляет результаты сборки.

## Модули

- [bash-task](bash-task/readme.md) — пользователи, процессы, перенаправление вывода.
- [libmysyslog](libmysyslog/readme.md) — функция `mysyslog`, загрузка драйверов через dlopen/dlsym/dlclose.
- [libmysyslog-text](libmysyslog-text/readme.md) — текстовый журнал.
- [libmysyslog-json](libmysyslog-json/readme.md) — JSON Lines с использованием json-c.
- [libmysyslog-client](libmysyslog-client/readme.md) — консольный клиент на getopt_long.
- [libmysyslog-daemon](libmysyslog-daemon/readme.md) — демон с unit-файлом systemd.
- [mysyslog-meta](mysyslog-meta/readme.md) — метапакет.

## Примеры

```bash
./bash-task/task1.sh --users
./bash-task/task1.sh --processes --log processes.log
./build/mysyslog-client -m 'Test' -l INFO -d text -f compact -p ./text.log
./build/mysyslog-client -m 'Test JSON' -l ERROR -d json -f compact -p ./json.log
```

Уровни: DEBUG=0, INFO=1, WARN=2, ERROR=3, CRITICAL=4. Драйверы: text=0, json=1. Параметр `format` в условии не определён подробно; в этой реализации compact=0 (пробелы в тексте / компактный JSON), spaced=1 (табуляция в тексте / JSON с пробелами). Оба JSON-формата записывают одну запись на строку. Путь задаёт пользователь; журнал дополняется, а не перезаписывается.

Установка и размещение репозитория: [START.md](START.md). Шаблон отчёта: [REPORT.md](REPORT.md).

## Особенности

Каждый модуль имеет свой Makefile и файл control для DEB-пакета. Запись в журнал выполняется в режиме добавления; отдельной блокировки между процессами нет. Для учебных коротких сообщений этого достаточно, а одновременная запись больших сообщений не гарантирует целостность строк.

## Документация

- [GNU Coding Standards](https://www.gnu.org/prep/standards/html_node/Writing-C.html)
- [GNU Make](https://www.gnu.org/software/make/manual/)
- [gitignore](https://git-scm.com/docs/gitignore)
- `man 3 dlopen`, `man 3 getopt`, `man 5 systemd.service`, `man dpkg-scanpackages`.
