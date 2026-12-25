# AyuGram Desktop для Windows

![AyuGram Лого](.github/AyuGram.png) ![AyuChan](.github/AyuChan.png)

Русский · [English](README-EN.md)

Это Windows-форк [AyuGram Desktop](https://github.com/AyuGram/AyuGramDesktop). Ветка `dev` содержит исходники клиента на базе **7.5.3**. Обозначение **7.5.3-fork** в журнале отличает изменения форка от изменений исходного проекта; оно не означает, что опубликована новая сборка.

## Установка и сборка

- **Готовая версия форка:** выбирайте ZIP или установщик из [релизов этого репозитория](https://github.com/MrVaylis/AyuGramDesktop-windows/releases). Версию бинарника проверяйте у конкретного релиза, а не по вершине ветки.
- **Сборка вручную:** [Windows x64: инструменты, зависимости и команды](docs/building-win.md). Автоматическая сборка GitHub Actions в этом форке отключена.
- **Другие платформы:** [релизы исходного AyuGram](https://github.com/AyuGram/AyuGramDesktop/releases). Это отдельные выпуски: их версия и состав исправлений могут отличаться.

## Что есть в Windows-форке

Контекстное меню позволяет скопировать текст с числовыми ID пользовательских эмодзи либо ID одного эмодзи под указателем. Для обычного эмодзи Unicode такого ID нет. Выборочные исправления из AyuGram затрагивают голосовые сообщения, вложения в темах и отрисовку сообщений и аватаров. Позднее перенесены исправления кнопок каналов, отображения MIME-типа и поиска обложек iTunes. Подробности и ссылки на коммиты: [изменения Windows-версии](docs/windows-release-notes.md). Общая история: [changelog.txt](changelog.txt).

<h3>
  <details>
    <summary>Снимки интерфейса</summary>
    <table>
      <tr>
        <td><img src='.github/demos/demo1.png' width='268' alt='Preferences'></td>
        <td><img src='.github/demos/demo2.png' width='268' alt='AyuGram Options'></td>
        <td><img src='.github/demos/demo3.png' width='268' alt='Message Filters'></td>
      </tr>
      <tr>
        <td><img src='.github/demos/demo4.png' width='268' alt='Appearance'></td>
        <td><img src='.github/demos/demo5.png' width='268' alt='Chats'></td>
      </tr>
    </table>
  </details>
</h3>

## Документация и лицензия

[Оглавление](docs/README.md) · [Лицензия](LICENSE) · [Правовые уведомления](LEGAL).

## Пожертвования

Вам нравится использовать **AyuGram**? Оставьте нам чаевые!

[Здесь доступные варианты.](https://docs.ayugram.one/donate/)

## Использованные материалы

### Телеграм клиенты

- [Telegram Desktop](https://github.com/telegramdesktop/tdesktop)
- [Kotatogram](https://github.com/kotatogram/kotatogram-desktop)
- [64Gram](https://github.com/TDesktop-x64/tdesktop)
- [Forkgram](https://github.com/forkgram/tdesktop)

### Использованные библиотеки

- [JSON for Modern C++](https://github.com/nlohmann/json)
- [SQLite](https://github.com/sqlite/sqlite)
- [sqlite_orm](https://github.com/fnc12/sqlite_orm)

- [Исходники AndroidX](https://github.com/androidx/androidx)

### Иконки

- [Solar Icon Set](https://www.figma.com/community/file/1166831539721848736)

### Боты

- [TelegramDB](https://t.me/tgdatabase) для получения юзернейма по ID (до закрытия бесплатной версии 2 апреля 2026)
