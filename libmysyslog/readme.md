# libmysyslog

Основная динамическая библиотека. Проверяет аргументы, определяет время и имя процесса, выбирает драйвер и вызывает его через dlopen, dlsym, dlclose.

```bash
make all
make deb
make clean
```

Из корня проекта соберите также драйверы и клиент командой `make all`. API объявлен в `mysyslog.h`: `int mysyslog(const char *msg, int level, int driver, int format, const char *path)`. Возвращает 0 при успехе и -1 при ошибке. Установленная библиотека находится в `/usr/lib/mysyslog`.
