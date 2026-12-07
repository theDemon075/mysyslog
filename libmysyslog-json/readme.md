# libmysyslog-json

Драйвер использует json-c и пишет JSON Lines с полями timestamp, log_level, process, message. Необходимо установить libjson-c-dev и pkg-config.

```bash
make all
make deb
make clean
```

Из корня проекта после общей сборки: `./build/mysyslog-client -m 'JSON test' -l ERROR -d json -f compact -p json.log`.
