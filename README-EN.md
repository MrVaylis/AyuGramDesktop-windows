# AyuGram Desktop for Windows

![AyuGram Logo](.github/AyuGram.png) ![AyuChan](.github/AyuChan.png)

[Русский](README.md) · English

This is a Windows fork of [AyuGram Desktop](https://github.com/AyuGram/AyuGramDesktop). The `dev` source declares **7.5.3**. The **7.5.3-fork** changelog label distinguishes fork changes from upstream releases; it does not announce a new binary.

## Install or build

- **Fork binaries:** use the ZIP or installer attached to a [release of this repository](https://github.com/MrVaylis/AyuGramDesktop-windows/releases). Check the release itself for the packaged version; the branch tip may differ.
- **Build from source:** [Windows x64 build guide](docs/building-win-EN.md). GitHub Actions workflows are disabled in this fork.
- **Other platforms:** see the [upstream AyuGram releases](https://github.com/AyuGram/AyuGramDesktop/releases), which are packaged independently.

## Windows fork features

The context menu can copy text with numeric custom emoji IDs or copy the ID of the emoji under the pointer. Ordinary Unicode emoji do not have a Telegram document ID. Selected upstream fixes cover voice messages, topic attachments, message corners and avatars. A second batch updates channel buttons, the MIME type in message details and iTunes artwork lookup. See the [Windows source notes](docs/windows-release-notes.md) for individual commits and [changelog.txt](changelog.txt) for project history.

<h3>
  <details>
    <summary>Preview</summary>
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

## Documentation and licensing

[Documentation index](docs/README.md) · [License](LICENSE) · [Legal notices](LEGAL).

## Donation

Enjoy using **AyuGram**? Consider sending us a tip!

[Here's available methods.](https://docs.ayugram.one/donate/)

## Credits

### Telegram clients

- [Telegram Desktop](https://github.com/telegramdesktop/tdesktop)
- [Kotatogram](https://github.com/kotatogram/kotatogram-desktop)
- [64Gram](https://github.com/TDesktop-x64/tdesktop)
- [Forkgram](https://github.com/forkgram/tdesktop)

### Libraries used

- [JSON for Modern C++](https://github.com/nlohmann/json)
- [SQLite](https://github.com/sqlite/sqlite)
- [sqlite_orm](https://github.com/fnc12/sqlite_orm)
- [androidx sources](https://github.com/androidx/androidx)

### Icons

- [Solar Icon Set](https://www.figma.com/community/file/1166831539721848736)

### Bots

- [TelegramDB](https://t.me/tgdatabase) for username lookup by ID (until closing free inline mode at 2 April 2026)
