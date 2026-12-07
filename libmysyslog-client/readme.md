# mysyslog-client

Клиент использует getopt_long, передаёт параметры библиотеке libmysyslog.

```bash
make all
make deb
make clean
```

После общей сборки из корня: `./build/mysyslog-client --help`. После установки пакета: `mysyslog-client -m 'Example' -l WARN -d json -f compact -p /tmp/client.log`.
