# mysyslog-daemon

По умолчанию используется JSON с пробелами. Служба systemd каждые три секунды записывает сообщение следующего уровня (DEBUG, INFO, WARN, ERROR, CRITICAL). SIGTERM и SIGINT завершают работу; SIGHUP перечитывает конфигурацию.

```bash
make all
make deb
make clean
```

Конфигурация `/etc/mysyslog/mysyslog.cfg` использует строки `path=...`, `driver=text|json`, `format=compact|spaced` (без пробелов вокруг `=`). После установки пакета:

```bash
sudo systemctl enable --now mysyslog-daemon
sudo systemctl status mysyslog-daemon --no-pager
sudo systemctl reload mysyslog-daemon
sudo systemctl stop mysyslog-daemon
```
