# Сборка исходного AyuGram под macOS

Это инструкция для [исходного AyuGram Desktop](https://github.com/AyuGram/AyuGramDesktop), а не проверка или выпуск macOS-пакета данного Windows-форка.

## Инструменты и подготовка

Установите Xcode и Homebrew. Для библиотек двух архитектур (x64 и arm64) и каталога вывода оставьте запас на диске: прежняя оценка исходного руководства составляла около 55 ГБ, но зависит от версии и состава зависимостей.

```sh
brew install git automake libtool cmake wget pkg-config gnu-tar ninja nasm meson
sudo xcode-select -s /Applications/Xcode.app/Contents/Developer
git clone --recursive https://github.com/AyuGram/AyuGramDesktop.git tdesktop
./tdesktop/Telegram/build/prepare/mac.sh
```

## Конфигурация и сборка

Задайте `TDESKTOP_API_ID` и `TDESKTOP_API_HASH` для [своего приложения](api_credentials.md). Из каталога сборки:

```sh
cd tdesktop/Telegram
./configure.sh -D "TDESKTOP_API_ID=$TDESKTOP_API_ID" -D "TDESKTOP_API_HASH=$TDESKTOP_API_HASH"
```

Откройте `tdesktop/out/Telegram.xcodeproj` в Xcode и выберите Debug или Release. Для другой ревизии сверяйтесь с [инструкцией исходного проекта](https://github.com/AyuGram/AyuGramDesktop/blob/dev/docs/building-mac.md).
