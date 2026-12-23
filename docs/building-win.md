# Сборка для Windows x64

Русский · [English](building-win-EN.md)

Документ описывает локальную сборку форка, а не установку готового клиента. Архивы релизов находятся [на GitHub](https://github.com/MrVaylis/AyuGramDesktop-windows/releases). Определения GitHub Actions лежат в `.github/workflows-disabled/` и сборку не запускают.

## Инструменты и каталоги

Используйте x64 Native Tools Command Prompt, Visual Studio 2022 17.14 или Visual Studio 2026 с компилятором MSVC v143 14.44, MFC и ATL для x86/x64, Windows SDK 10.0.26100.0. При запуске окружения Visual Studio 2026 выбирайте v14.44 явно. Для подготовки нужны Git, Python 3.12+, CMake 3.31 и Ninja 1.13 или новее в PATH.

Например, при клонировании в `D:\TBuild\tdesktop` рядом с ним появятся `D:\TBuild\Libraries\win64` и `D:\TBuild\ThirdParty`. Версию Qt задаёт [qt_version.py](../Telegram/build/qt_version.py): сейчас это **6.12.1**. Не подставляйте библиотеки другой версии.

## Подготовка

В каталоге для сборки выполните команды по очереди. Если Git сообщает о недоступном сабмодуле или ревизии, сначала восстановите доступ к закреплённому объекту. Переход на последний коммит сабмодуля не эквивалентен воспроизводимой сборке.

```bat
git clone --branch dev --recursive https://github.com/MrVaylis/AyuGramDesktop-windows.git tdesktop
cd tdesktop
python Telegram\build\apply_ayu_patches.py
python Telegram\build\apply_ayu_patches.py --check
Telegram\build\prepare\win.bat silent qt6 skip-debug
```

Первые две команды Python применяют изменения форка к закреплённым зависимостям и проверяют результат. Подготовку и сборку запускайте из одного x64-окружения. Параметр `skip-debug` подходит для конфигурации Release, но не для Debug.

## Сборка Release

В этом терминале задайте переменные `TDESKTOP_API_ID` и `TDESKTOP_API_HASH` значениями [своего приложения](api_credentials.md). Затем из корня репозитория:

```bat
cd Telegram
configure.bat -G "Ninja Multi-Config" qt6 ^
  -D TDESKTOP_API_ID=%TDESKTOP_API_ID% ^
  -D TDESKTOP_API_HASH=%TDESKTOP_API_HASH% ^
  -D CMAKE_CONFIGURATION_TYPES=Release ^
  -D DESKTOP_APP_DISABLE_AUTOUPDATE=ON ^
  -D DESKTOP_APP_DISABLE_CRASH_REPORTS=ON ^
  -D AYUGRAM_MSVC_RELEASE_PDB=OFF ^
  -D DESKTOP_APP_ENABLE_LTO=OFF
cmake --build ..\out --config Release --target Telegram --parallel 2
```

Результат находится в `out\Release\AyuGram.exe` относительно корня репозитория; для распространения нужен также каталог `modules`. Пример отключает PDB линкера для локальной Release-сборки, но не меняет версию приложения. Это не команда публикации релиза.

## Повторная сборка

- При смене исходников не очищайте `out` без причины: Ninja повторно использует объекты. Если изменились пути к зависимостям или компилятор, создайте новый каталог сборки или повторите конфигурацию с чистым CMake-кэшем.
- Если очищен только `out`, подходящие `Libraries\win64` и `ThirdParty` можно оставить. Собственные корни задаются `AYUGRAM_LIBRARIES_DIR` и `AYUGRAM_THIRD_PARTY_DIR`.
- Для Ninja поддерживается `AYUGRAM_USE_CCACHE=ON` с установленным ccache. Отдельно проверяйте повторное использование через `ccache --show-stats`.
- При ошибке подготовки исправьте первую причину в выводе и повторите ту же команду подготовки. Если линкеру не хватает памяти, проверьте число параллельных задач и режим PDB. Подробные параметры компоновки приведены в [английском руководстве](building-win-EN.md).
