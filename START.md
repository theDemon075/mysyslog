# Быстрый запуск и скриншоты

Выполняйте команды в терминале. Желательно, чтобы сервер и клиент использовали одну версию Debian/Ubuntu и одну архитектуру. Сервер может быть основной ОС, клиент — виртуальной машиной с systemd. Для Astra Linux потребуется отдельно проверить совместимость пакетов и требования преподавателя.

## 1. Сервер: сборка

Распакуйте ZIP и перейдите в каталог mysyslog. Не нужно запускать make от root.

```bash
sudo apt update
sudo apt install -y build-essential pkg-config libjson-c-dev dpkg-dev git python3 unzip
make all
make test
make repo
ls -lh repo
```

Скриншот: PASS тестов и шесть DEB-пакетов. Предупреждение dpkg-scanpackages об override-файле для локального репозитория не является ошибкой.

## 2. Задание 1: проверка

```bash
./bash-task/task1.sh --help
./bash-task/task1.sh -u
./bash-task/task1.sh -p | head -15
./bash-task/task1.sh -u -l users.log
head users.log
./bash-task/task1.sh -u -l /no-such-directory/out.log -e errors.log
cat errors.log
```

Последняя команда со скриптом должна завершиться ошибкой: это проверка обработки пути. Сделайте скриншоты.

## 3. GitHub

Создайте на https://github.com/new пустой репозиторий `mysyslog` (без автогенерации README, gitignore, лицензии). Если Git ещё не настроен, укажите свои имя и почту. В командах замените LOGIN, NAME и EMAIL настоящими значениями.

```bash
git init -b main
git config user.name "NAME"
git config user.email "EMAIL"
git add .
git commit -m "Add Bash utility and mysyslog project"
git remote add origin https://github.com/LOGIN/mysyslog.git
git push -u origin main
```

Для HTTPS GitHub требует авторизацию токеном или менеджером учётных данных, обычный пароль не подойдёт. Если уже настроен SSH, используйте SSH-адрес репозитория вместо HTTPS. Не помещайте токен в файлы проекта. Скриншот — страница репозитория.

## 4. Сервер: HTTP-репозиторий

В новом терминале, в каталоге проекта:

```bash
hostname -I
python3 -m http.server 8000 --bind 0.0.0.0 --directory repo
```

Не закрывайте этот терминал до окончания установки. Сервер должен быть доступен из виртуальной машины; в VirtualBox можно использовать сеть Host-only или NAT (адрес хоста обычно 10.0.2.2 при стандартном NAT). В других гипервизорах адрес может отличаться. Не открывайте учебный неподписанный репозиторий в Интернет.

## 5. Клиент: подключение APT и установка

В терминале клиентской виртуальной машины замените `SERVER_IP` на IP сервера (доступный с клиента). Проверьте, что загружается файл Packages.

```bash
SERVER_IP=10.0.2.2
curl -f "http://$SERVER_IP:8000/Packages" | head
printf 'deb [trusted=yes] http://%s:8000/ ./\n' "$SERVER_IP" | sudo tee /etc/apt/sources.list.d/mysyslog.list
sudo apt update
sudo apt install -y mysyslog-meta
dpkg -l '*mysyslog*'
```

При необходимости установите curl на клиенте: `sudo apt install curl`. `trusted=yes` допустим только для изолированной учебной сети: подпись репозитория не проверяется. Если клиент несовместим с пакетами, соберите их на системе той же версии, что и клиент. Скриншот — установка метапакета и список шести пакетов.

## 6. Клиент: тестирование

```bash
mysyslog-client --help
mysyslog-client -m 'Test text' -l INFO -d text -f compact -p "$HOME/text.log"
mysyslog-client -m 'Test JSON' -l ERROR -d json -f compact -p "$HOME/json.log"
cat "$HOME/text.log" "$HOME/json.log"
sudo systemctl enable --now mysyslog-daemon
systemctl is-enabled mysyslog-daemon
systemctl is-active mysyslog-daemon
sudo systemctl status mysyslog-daemon --no-pager
sudo tail -n 10 /var/log/mysyslog.log
```

Скриншоты — клиент, текст/JSON, статус демона, журнал. Проверьте переключение драйвера через конфигурацию (в этом варианте по умолчанию JSON, поэтому сначала переключаемся на текст):

```bash
printf 'path=/var/log/mysyslog-text.log\ndriver=text\nformat=compact\n' | sudo tee /etc/mysyslog/mysyslog.cfg
sudo systemctl reload mysyslog-daemon
sleep 3
sudo tail -n 5 /var/log/mysyslog-text.log
sudo systemctl stop mysyslog-daemon
systemctl is-active mysyslog-daemon
sudo systemctl start mysyslog-daemon
```

Скриншоты — текстовый журнал, остановка/запуск службы. Код возврата `systemctl is-active` при остановленной службе будет ненулевым — это ожидаемо.

## 7. Отчёт

Заполните REPORT.md своими данными и вставьте свои скриншоты. Не выдавайте автоматические проверки в другой среде за результаты своей машины. Сохраните отчёт по формату, который требует преподаватель.
