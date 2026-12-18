# MineNX Toggle 1.2.3

[English](#english) · [Русский](#русский)

## English

[Install MineNX](../README.md#install) · [Build and test](#build-and-test) · [Publish](#publish-an-update) · [Recovery](#recovery)

Toggle draws the interface with the libnx framebuffer. It embeds the font and room previews, so the main screen and backup restoration work offline. Downloads use two separate channels.

| Button | Manifest | Release tag | Asset |
| --- | --- | --- | --- |
| **A** · HOME | [updates/home.txt](../updates/home.txt) | `vX.Y.Z-home` | `MineNX-HOME.zip` |
| **X** · Toggle | [updates/toggle.txt](../updates/toggle.txt) | `toggle-vX.Y.Z` | `MineNX-Toggle.nro` |

Toggle compares each index with the 50 most recent releases and chooses the highest valid stable version for that channel. If one source is unavailable, it checks the other.

Each manifest on `main` contains three space-separated fields — a numeric `X.Y.Z` version, file size in bytes and lowercase SHA-256. Toggle fetches it over HTTPS from `raw.githubusercontent.com/Adamqqaa/MineNX/main/` and downloads the matching asset from GitHub Releases. The hash checks file integrity. Authenticity depends on the GitHub account and HTTPS.

For self-updates, Toggle compares versions numerically and resolves the running NRO from `argv[0]` under `sdmc:/switch/`. It checks the application name, author and version before replacing the file.

### Build and test

Run the commands from the repository root. Adjust the SDK path for your machine.

- **Switch build** — devkitPro with devkitA64 GCC 15.2.0, libnx, elf2nso, nacptool, elf2nro, LLVM and LLD 22. Install the portlibs in [home/build.sh](../home/build.sh) and [toggle/build.sh](build.sh), including libcurl, json-c, zlib, FreeType, HarfBuzz, libpng and bzip2.
- **Host tools** — Bash, Python 3, curl, a C compiler, OpenSSL and LZ4. The scripts were tested on macOS with Homebrew.

```sh
export DEVKITPRO=/opt/devkitpro
export PATH="$DEVKITPRO/tools/bin:$PATH"
curl -fL https://github.com/Adamqqaa/PersonaNX/releases/download/v2.0/PersonaNX-HOME.zip -o persona-home.zip
(cd home && bash build.sh)
bash toggle/build.sh
python3 toggle/package.py 0.23.18 persona-home.zip
python3 toggle/manifest.py
bash toggle/test.sh
bash toggle/test-self.sh
python3 toggle/test-input.py
```

Packaging checks the pinned base archive and the three compressed NSO sections. The tests exercise installation, interrupted writes, restoration, NRO replacement and input handling in temporary directories. The self-update test creates a local copy of the NRO with a lower version in its metadata. These tests do not emulate Horizon OS.

For an optional desktop preview, run `bash toggle/preview.sh` on macOS with pkg-config, FreeType and sips. The script prints the directory containing the screenshots.

### Publish an update

1. **HOME** — change the version in [home/main.c](../home/main.c). Rebuild HOME, pass the new version to `toggle/package.py` and run `bash toggle/test.sh`. Keep the four archive paths and their order unchanged.
2. **Toggle** — for an installer release, change [version.h](version.h). Run `bash toggle/build.sh`, `python3 toggle/manifest.py`, `bash toggle/test-self.sh` and `python3 toggle/test-input.py`.
3. For the component you changed, test on emuMMC and publish the asset under a new tag from the matching source commit. Use the exact names in the table above.
4. Download the public asset and compare it with the local build. Only then push that component’s manifest to `main`. Never reuse a tag.

### Recovery

**Toggle** keeps the previous NRO beside the current one, for example `MineNX-Toggle.nro.1.2.0.bak`. If replacement stops halfway, preserve both files before renaming the backup to the original NRO name. Do not launch a `.new` file.

**HOME** uses the first backup in `sdmc:/config/MineNX/toggle/`. The file `original.sha256` holds four 65-byte records in archive order. An empty record marks an absent file. The matching copies are `npdm.bak`, `menu.bak`, `frontend.bak` and `daemon.bak`.

Press **Y** twice to restore those files offline. Toggle removes package files that had no predecessor and leaves user settings alone. It attempts to roll back file errors, but a power cut can interrupt the sequence. Preserve any `.mnx-old` files and see [Restore HOME](../README.md#restore-home).

### Sources and licenses

The unchanged qlaunch daemon, menu descriptor and frontend selector come from [PersonaNX v2.0](https://github.com/Adamqqaa/PersonaNX/tree/09001a41fe8fd492265bd2ebabff05483261666e). That tree includes the daemon source and build scripts. MineNX compiles its own menu from `home/main.c`. On December 18, 2026, the project adapted the startup, heap and clock code in `home/boot.h` and on-demand hbloader setup in `home/hbl.cpp` from PersonaNX.

See [GPL-3.0](../LICENSE) and the [DejaVu Sans license](../DejaVu-LICENSE). The code license does not cover third-party game assets.

---

## Русский

[Установка MineNX](../README.md#установка) · [Сборка и тесты](#сборка-и-тесты) · [Публикация](#публикация-обновления) · [Восстановление](#восстановление)

Toggle выводит интерфейс через кадровый буфер libnx. Шрифт и изображения комнаты встроены в приложение, поэтому главный экран и восстановление из копии работают без сети. Для загрузки обновлений есть два независимых канала.

| Кнопка | Манифест | Тег релиза | Файл |
| --- | --- | --- | --- |
| **A** · HOME | [updates/home.txt](../updates/home.txt) | `vX.Y.Z-home` | `MineNX-HOME.zip` |
| **X** · Toggle | [updates/toggle.txt](../updates/toggle.txt) | `toggle-vX.Y.Z` | `MineNX-Toggle.nro` |

Toggle сверяет каждый индекс с 50 последними релизами и выбирает самую новую подходящую стабильную версию для каждого канала. Если один источник недоступен, используется второй.

Каждый манифест в ветке `main` содержит три поля через пробел — версию `X.Y.Z`, размер файла в байтах и SHA-256 в нижнем регистре. Toggle получает манифест по HTTPS с `raw.githubusercontent.com/Adamqqaa/MineNX/main/`, затем скачивает файл из соответствующего релиза GitHub. Хеш проверяет целостность файла. Подлинность зависит от защиты аккаунта GitHub и соединения HTTPS.

При самообновлении Toggle сравнивает части версии как числа и получает путь запущенного NRO из `argv[0]` внутри `sdmc:/switch/`. Перед заменой он сверяет название приложения, автора и версию.

### Сборка и тесты

Запускайте команды из корня репозитория. Укажите путь к SDK на своём компьютере.

- **Сборка для Switch** — devkitPro с devkitA64 GCC 15.2.0, libnx, elf2nso, nacptool, elf2nro, LLVM и LLD 22. Установите библиотеки portlibs из [home/build.sh](../home/build.sh) и [toggle/build.sh](build.sh), включая libcurl, json-c, zlib, FreeType, HarfBuzz, libpng и bzip2.
- **Инструменты на компьютере** — Bash, Python 3, curl, компилятор C, OpenSSL и LZ4. Скрипты проверены на macOS с Homebrew.

```sh
export DEVKITPRO=/opt/devkitpro
export PATH="$DEVKITPRO/tools/bin:$PATH"
curl -fL https://github.com/Adamqqaa/PersonaNX/releases/download/v2.0/PersonaNX-HOME.zip -o persona-home.zip
(cd home && bash build.sh)
bash toggle/build.sh
python3 toggle/package.py 0.23.18 persona-home.zip
python3 toggle/manifest.py
bash toggle/test.sh
bash toggle/test-self.sh
python3 toggle/test-input.py
```

Скрипт упаковки проверяет контрольную сумму базового архива и три сжатые секции NSO. Тесты во временных папках проверяют установку, прерывание записи, восстановление, замену NRO и управление. Для проверки самообновления тест создаёт локальную копию NRO с меньшим номером версии в метаданных. Тесты не эмулируют Horizon OS.

Для предпросмотра на macOS с pkg-config, FreeType и sips выполните `bash toggle/preview.sh`. Скрипт выведет путь к папке со скриншотами.

### Публикация обновления

1. **HOME** — измените версию в [home/main.c](../home/main.c). Пересоберите HOME, передайте новую версию в `toggle/package.py` и запустите `bash toggle/test.sh`. Сохраните пути и порядок четырёх файлов в архиве.
2. **Toggle** — для выпуска установщика измените [version.h](version.h). Выполните `bash toggle/build.sh`, `python3 toggle/manifest.py`, `bash toggle/test-self.sh` и `python3 toggle/test-input.py`.
3. Проверьте изменённый компонент на emuMMC. Опубликуйте файл под новым тегом из коммита с соответствующими исходниками. Используйте точные имена из таблицы выше.
4. Скачайте опубликованный файл и сравните его с локальной сборкой. Только после этого отправьте манифест обновлённого компонента в `main`. Не используйте один тег повторно.

### Восстановление

**Toggle** сохраняет предыдущий NRO рядом с текущим, например `MineNX-Toggle.nro.1.2.0.bak`. Если замена прервалась, сохраните оба файла перед тем, как вернуть копии исходное имя NRO. Не запускайте файл `.new`.

**HOME** использует первую резервную копию из `sdmc:/config/MineNX/toggle/`. Файл `original.sha256` содержит четыре записи по 65 байт в порядке файлов архива. Пустая запись означает, что файла не было. Соответствующие копии — `npdm.bak`, `menu.bak`, `frontend.bak` и `daemon.bak`.

Дважды нажмите **Y**, чтобы восстановить эти файлы без сети. Toggle удалит файлы пакета, которых не было до установки, и сохранит настройки пользователя. При ошибке записи установщик пытается отменить изменения, но отключение питания может прервать процесс. Сохраните файлы `.mnx-old` и откройте [инструкцию по восстановлению HOME](../README.md#восстановление-home).

### Исходники и лицензии

Системный модуль qlaunch, дескриптор меню и файл выбора интерфейса взяты без изменений из [PersonaNX v2.0](https://github.com/Adamqqaa/PersonaNX/tree/09001a41fe8fd492265bd2ebabff05483261666e). Там же находятся исходники модуля и скрипты сборки. MineNX собирает собственное меню из `home/main.c`. 18 декабря 2026 года для проекта адаптировали код запуска, управления памятью и часами в `home/boot.h`, а также подготовку hbloader по запросу в `home/hbl.cpp`.

См. [GPL-3.0](../LICENSE) и [лицензию DejaVu Sans](../DejaVu-LICENSE). Лицензия на код не распространяется на сторонние игровые ресурсы.
