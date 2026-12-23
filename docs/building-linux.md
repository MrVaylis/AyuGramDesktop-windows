# Сборка исходного AyuGram под Linux

Windows-форк не публикует Linux-сборку в рамках описанного обновления. Команды ниже относятся к [исходному AyuGram Desktop](https://github.com/AyuGram/AyuGramDesktop). Наличие инструкции не означает, что Linux-сборка этого форка прошла проверку.

## Подготовка

Понадобятся Git, Docker с Buildx, Python 3 и Jinja2 (в Debian/Ubuntu пакет `python3-jinja2`). Из каталога сборки:

```sh
git clone --recursive https://github.com/AyuGram/AyuGramDesktop.git tdesktop
./tdesktop/Telegram/build/prepare/linux.sh
cd tdesktop
```

## Конфигурация и сборка

Задайте в окружении значения `TDESKTOP_API_ID` и `TDESKTOP_API_HASH` для [своего приложения](api_credentials.md). Для Release:

```sh
docker run --rm -it \
  -u "$(id -u)" \
  -v "$PWD:/usr/src/tdesktop" \
  ghcr.io/telegramdesktop/tdesktop/centos_env:latest \
  /usr/src/tdesktop/Telegram/build/docker/centos_env/build.sh \
  -D "TDESKTOP_API_ID=$TDESKTOP_API_ID" \
  -D "TDESKTOP_API_HASH=$TDESKTOP_API_HASH"
```

Для Debug добавьте Docker-параметр `-e CONFIG=Debug` перед именем образа. Файлы сборки появятся в `out/`. Для Visual Studio Code используйте расширение Dev Containers и действие **Reopen in Container**. Актуальные требования исходного проекта: [руководство по Linux](https://github.com/AyuGram/AyuGramDesktop/blob/dev/docs/building-linux.md).
