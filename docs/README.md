# Документация

| Задача | Куда смотреть |
|---|---|
| Установить Windows-форк | [Релизы](https://github.com/MrVaylis/AyuGramDesktop-windows/releases) |
| Собрать из исходников | [Windows x64](building-win.md) · [Windows guide (English)](building-win-EN.md) |
| Сборка исходного клиента на других ОС | [Linux](building-linux.md) · [macOS](building-mac.md) |
| Получить параметры API для своей сборки | [API ID и API hash](api_credentials.md) |
| Узнать, что изменилось | [Заметки Windows-форка](windows-release-notes.md) · [Журнал версий](../changelog.txt) |

Зафиксированные версии: [приложение](../Telegram/build/version), [Qt](../Telegram/build/qt_version.py), [пути сабмодулей](../.gitmodules). Ревизии самих сабмодулей хранятся как gitlink в дереве Git; не подменяйте их вершинами внешних веток.

## Проектные материалы

[Спецификация WEB-прокси](web-proxy-plan.md) и [план его проверки](web-proxy-test-plan.md) описывают отдельную подсистему. Это технические документы, а не протокол выполненных тестов или обещание готовности релиза.
