# libmysyslog-text

Драйвер дописывает строку `timestamp log_level process message` в файл. Формат 0 использует пробелы, формат 1 — табуляции. Переводы строк сообщения заменяются пробелами.

```bash
make all
make deb
make clean
```

Из корня проекта после общей сборки: `./build/mysyslog-client -m 'Text test' -l INFO -d text -f compact -p text.log`.
