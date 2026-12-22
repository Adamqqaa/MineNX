<p align="center"><img src="docs/v1/minenx.svg" width="640" alt="MineNX"></p>

# MineNX HOME

[English](#english) · [Русский](#русский)

## English

Open the chest to launch a game, put a record on the jukebox or use the map above the bed to change the view outside. MineNX turns the Nintendo Switch HOME menu into a room you can explore.

**[Download MineNX Toggle 1.2.4](https://github.com/Adamqqaa/MineNX/releases/download/toggle-v1.2.4/MineNX-Toggle.nro)** · [Install](#install) · [Controls](#room-controls) · [Games](#game-library) · [Map](#map-and-weather) · [Decor](#customize-the-room) · [Music](#music-and-clock) · [Settings](#interface-and-switch-status) · [Recovery](#restore-home)

![Quick menu, system apps, map, homebrew, jukebox and waking up in the taiga](docs/v1/room.webp)

## HOME 1.0.1

The cat stays on the bed again. The room and landscape use the lighting and colors from 0.24.1. The quick player, system controls and saved preferences carry over from 1.0.0.

Open **Crafting table → MineNX** to set up the room. Press **A** to advance the quick tour, **L** to go back or **B** to skip it. The tour can be replayed from this tab.

| Room | Quick tour |
| --- | --- |
| ![Chest and daylight](docs/v1/room.jpg) | ![Quick tour](docs/v1/tour.jpg) |
| ![MineNX settings](docs/v1/options.jpg) | ![Mini player](docs/v1/mini.jpg) |

- **Ask for user on launch** is off by default. When enabled, a new game prompts for a Switch user. Resuming a suspended game skips the prompt.
- **Idle power saving** is off by default. It requests 30 FPS after a minute of inactivity in the room and returns to a 60 FPS target on input. Resolution stays at 1280 × 720.
- **Bluetooth Audio** lists paired devices on supported systems. Select Search to scan for 15 seconds. Press **A** on a device to connect or disconnect. Access depends on the system services available to HOME.
- Press **ZL** in the room for the mini player and battery bars for a supported Joy-Con pair. Select Music to pause or resume with **A** and change tracks with **Left / Right**. Use **Album** to manage screenshots and videos in the system app.

| Resting cat | World map |
| --- | --- |
| ![Cat on the bed](docs/v1/cat.jpg) | ![Three destinations](docs/v1/map.jpg) |

## Install

[MineNX HOME 1.0.1](https://github.com/Adamqqaa/MineNX/releases/tag/v1.0.1-home) replaces the system HOME menu. You need Atmosphère, a working Homebrew Menu and an internet connection on your Switch. Toggle downloads the package and backs up the original files on the first installation. You can skip installing CardsNX and unpacking ZIP files.

![MineNX Toggle with a room preview, installed version and HOME override status](docs/screenshots/toggle.png)

1. Copy `MineNX-Toggle.nro` to `sdmc:/switch/`.
2. Save your game and close it. Open **Homebrew Menu → MineNX Toggle**. With the default Atmosphère configuration, hold **R** while starting an installed game to open full-screen hbmenu.
3. Press **A** to check the HOME version. Press **A** again to download and install. Keep the console on and the microSD inserted until the operation finishes.
4. When you see **DONE**, press **X** to restart the console or **+** to exit and restart later.

Toggle uses English labels. Use the D-pad, stick or touch to select an action. **A** confirms the highlighted choice, **B** cancels and **L / R** change the preview. The restore and restart screens default to Cancel and Restart later respectively.

### Updates and offline restore

| From the Toggle main screen | Action |
| --- | --- |
| **A** · HOME | Check for a HOME update. If you see **Up to date**, press **B** to go back or **A** to reinstall. |
| **X** · Toggle | Tap **Update Toggle** or press **X**. Compare versions, then press **A** to download. Press **X** to open the new version or **+** to exit. If necessary, reopen Toggle in hbmenu. No console restart is needed. |
| **Y → Y → X** | Press **Y → Y → X** in Toggle 1.2.4 to return to Nintendo HOME offline. Toggle moves the entire folder `atmosphere/contents/0100000000001000` to a free numbered path such as `atmosphere/MineNX-disabled-000`. This disables all HOME modifications in that folder and keeps the files on the card. |

If Toggle crashes at startup, replace the NRO manually. The last startup stage is recorded in `sdmc:/switch/MineNX-Toggle.log`.

Updating Toggle leaves HOME unchanged. The previous installer stays beside the NRO with a versioned name such as `MineNX-Toggle.nro.1.2.0.bak`. If the update is interrupted, save both files on your computer before renaming the backup to `MineNX-Toggle.nro`.

<details>
<summary>Which files does Toggle install?</summary>

Toggle checks the archive size and SHA-256 against [updates/home.txt](updates/home.txt), validates the ZIP and saves the original files in `config/MineNX/toggle/`. The package uses the paths expected by the [PersonaNX v2.0](https://github.com/Adamqqaa/PersonaNX/releases/tag/v2.0) loader. The backup covers these four files only.

- `atmosphere/contents/0100000000001000/exefs.nsp`
- `switch/CardsNX/bin/menu/main`
- `switch/CardsNX/bin/menu/main.npdm`
- `config/CardsNX/frontend.txt`

</details>

## Room controls

![MineNX room with the chest, cherry grove and hotbar](docs/screenshots/room.jpg)

The screenshots use the 1280×720 desktop preview of MineNX. Console readings are examples.

Use **L / R**, the D-pad or the left stick to select an object. Look around with the right stick. Press **A** to interact and **B** to go back. In the room, **X** offers to close the running game.

| Object | What it does |
| --- | --- |
| Chest under the window | Browse, search and launch installed games |
| Shulker box | Open system apps and controller options |
| Crafting table | Adjust graphics, interface, audio, room and world settings |
| Painting | Open the Switch album or choose a wall painting |
| Book | View your profile, console status, play statistics and MineNX version. Turn pages with **L / R** |
| Bed | Sleep, restart or power off the console |
| Jukebox | Play records or music from the microSD |
| Clock above the fireplace | Zoom in to read the Switch time |
| Ender chest | Open hbmenu or Sphaira in application mode. Close any suspended game first and select the app again in the launcher |

## Game library

| Carousel above the chest | 27-slot grid |
| --- | --- |
| ![Selected game in the carousel with a favorite marker](docs/screenshots/carousel.jpg) | ![Three rows of slots in a large chest](docs/screenshots/grid.jpg) |

These examples use demo covers made from MineNX scenes. Your Switch shows your installed games. The carousel wraps around. Press **Y** for library options. On the running game in either layout, **A** resumes and **X** asks to close it. Set the default at the crafting table under **Интерфейс → Вид библиотеки** (Interface → Library layout).

| Control | Action |
| --- | --- |
| **A** | Launch a game. Press **B** during the launch animation to cancel |
| **Y** | Choose layout, favorites filter, search, sorting or game details |
| **ZL** | Add a favorite, pin a game or change its cover |
| **L / R** in the grid | Change pages |

**Custom covers.** Place a JPEG up to 512 KiB in `sdmc:/config/MineNX/covers/`. Use the 16-digit uppercase hexadecimal Title ID followed by `.jpg`. Select the game and choose **ZL → Обложка SD** (SD cover). If the file is missing, MineNX shows the expected path. Choose **Снять обложку** (Remove cover) to restore the default.

## Map and weather

![World map showing the cherry grove, snowy taiga and desert](docs/screenshots/map.jpg)

Aim at the map above the bed and press **A**, or select the bed in the hotbar and press **Y**. Move the marker with **L / R**. Press **A** to travel or **B** to stay.

| Cherry grove at sunset | Taiga |
| --- | --- |
| ![Sunset over cherry trees](docs/screenshots/sunset.jpg) | ![Snow-covered spruce trees](docs/screenshots/taiga.jpg) |
| **Desert** | **Thunderstorm at night** |
| ![Sand dunes and cacti](docs/screenshots/desert.jpg) | ![Rain outside the window at night](docs/screenshots/storm.jpg) |

Choose **Мир → Время суток → Часы Switch** (World → Time of day → Switch clock) at the crafting table to follow local time. The sun moves from sunrise to sunset. At night, look for shooting stars and one of eight moon phases calculated from the date. You can also lock the scene to day or night and switch with **−** in the room.

Choose clear skies, rain, changing weather or a thunderstorm. Thunder follows each flash of lightning after a short delay. You can mute ambient sounds, including the fire and the cat’s purr, and adjust rain volume separately.

## Customize the room

| Cat and wall map | World settings |
| --- | --- |
| ![A ginger cat with a name tag on the bed](docs/screenshots/cat.jpg) | ![Location, time, weather and petals](docs/v1/world.jpg) |

- **Cat.** Pick one of 11 coats under Room. Enter up to 16 characters under Room → Cat name. Look at the cat with the hotbar visible to see its name. Leave the field blank to hide it.
- **Furniture.** Choose from 16 colors each for the bed and shulker box. Wall options include cherry, oak, birch, spruce, dark oak and mangrove.
- **Paintings and flowers.** Select the painting in the hotbar and press **Y** to cycle through three paintings. With the regular chest selected, **Y** cycles through the original arrangement and eight plant options.
- **Armor stand.** Hide it, keep Steve or use your own skin. Under Room → Skin by username, enter a Java Edition username or NameMC profile link. MineNX extracts the name, downloads the skin from Mojang and saves it on the card. This requires internet access.
- **Local skin.** Before launch, save a 64×64 or 64×32 PNG up to 128 KiB as `sdmc:/config/MineNX/skin.png`. Choose Armor stand → Custom skin.

## Music and clock

| Jukebox | Clock above the fireplace |
| --- | --- |
| ![Selecting the Beginning 2 record](docs/screenshots/music.jpg) | ![Clock with a digital Switch time display](docs/screenshots/clock.jpg) |

The jukebox includes *Beginning 2*, *Cat*, *Chirp*, *Stal*, *Sweden*, *Wet Hands*, *Minecraft*, *Dry Hands*, *Subwoofer Lullaby* and *Mice on Venus*. Put MP3, OGG or WAV files in `sdmc:/switch/MineNX/music/`. Each immediate subfolder becomes a playlist.

Press **ZL** on the jukebox. **Search** checks Muzofond first, then Openverse / Jamendo if needed. Press **A** to download and play or **X** to download only. While a transfer is active, **X** cancels it. Downloads go to `sdmc:/switch/MineNX/music/Downloads/`. Check the rights for each track before downloading.

In **Playlists**, press **X** to add a reference to the current SD song. Keep the original file in place. Press **A** to open a list, **Y** to rename it or **Minus** to move it to a hidden `.removed-…` folder. Renaming and removal work only with empty or reference-only playlists. Downloads is reserved.

On the jukebox, use **Up / Down** to seek by ten seconds when the audio format supports it. For local artwork, place a JPEG next to the song with the same base name, or use `cover.jpg` in the folder. Use a JPEG up to 512 × 512 pixels and 512 KiB.

In **Queue**, press **ZR** to cycle between the library, upcoming tracks and favorites. Press **Y** to toggle a favorite. **A** plays the selection. **X** adds a song to the session queue of up to 32 tracks. In the upcoming list, **X** removes the selection and **Left / Right** moves it. The highlighted row stays visible as you scroll.

| Music library | Coming up |
| --- | --- |
| ![Songs and favorites](docs/v1/queue.jpg) | ![Upcoming songs](docs/v1/next.jpg) |

| Music search | Playlists |
| --- | --- |
| ![Searching for КИНО](docs/screenshots/music-search.png) | ![Creating and choosing playlists](docs/screenshots/music-playlists.png) |

**L / R** change tracks, **A** pauses or resumes, **X** switches playlists, **Y** cycles through loop, repeat one and shuffle and **ZL** opens the Music menu.

## Interface and Switch status

| Quick menu | Interface settings |
| --- | --- |
| ![Brightness, volume and shortcuts](docs/screenshots/quick.jpg) | ![Language, hotbar, layout, animation speed and opacity](docs/v1/interface.jpg) |

Press **ZL** in the room to adjust brightness and volume, control music, open Controllers, Album or the crafting table, enter sleep mode or lock the screen. The lock screen shows the date, time and battery level. Press any button to dismiss it.

The experience bar shows battery charge. The left and right redstone torches light up independently when the corresponding Joy-Con connects. Notifications appear when a controller or charger connects and when the battery is low.

HOME follows the Switch language at startup. Select **Interface → Language** at the crafting table to override it. Select **System** to follow the console again.

At the crafting table, switch tabs with **L / R**, select rows with **Up / Down** and change values with **Left / Right**. **B** saves and exits.

| Tab | Settings |
| --- | --- |
| Graphics | Texture smoothing, world effects, FPS counter and idle power saving |
| Interface | Language, hotbar and hints, library layout, animation speed and opacity |
| Sound | Interface sounds, background music, volume, rain volume, ambient sounds, record and Bluetooth Audio |
| Room | Wall wood, bed, shulker box, painting, plants, cat coat and name, armor stand and skin |
| World | Location, time of day, weather and cherry petals |
| Console | Brightness, internet connection, button mapping, profile, user creation and Mii editor |
| MineNX | Ask for user on launch, camera sensitivity, HD Rumble and quick tour |

Hold **Y** in Room or World to preview changes.

![Room and cat settings](docs/v1/roomtab.jpg)
![Sound and Bluetooth](docs/v1/soundtab.jpg)

![Console settings](docs/screenshots/console.png)

## System apps and HOME limitations

![System app carousel above the shulker box](docs/screenshots/shulker.jpg)

The shulker box offers eShop, Album, Controllers, sleep, user selection and the Console tab. News reads up to 64 locally stored articles. Use **L / R** to change articles and **Up / Down** to scroll. Friends opens the system friend list. The full Nintendo Switch Online app and the original System Settings menu are unavailable.

Select the running game in the chest to resume it. Open hbmenu from the Ender chest. To close a suspended game from the room, press **X**, then confirm with **A** or cancel with **B**. Selecting another game offers to close the current one and waits for confirmation from CardsNX before launching it. **Unsaved progress will be lost.**

## Restore HOME

If Toggle opens, press **Y → Y → X**. If the screen stays black, turn off the console completely before removing the card. If it is frozen, hold POWER for about 20 seconds. Save `MineNX-boot.log` from the card root to your computer if present.

To disable the HOME override, move `atmosphere/contents/0100000000001000` from the card to your computer. Keep the folder. This also disables other HOME modifications in it. Leave other folders untouched. Safely eject the card and boot the same Atmosphère configuration.

For offline recovery on a computer, run `python3 tools/restore_home.py /path/to/SD` with the mounted card. Check the destination before adding `--apply`. The [recovery tool](tools/restore_home.py) moves the entire HOME override folder and Toggle version marker to a backup. This disables every HOME modification in that folder.

## Build from source

See the [developer guide](toggle/README.md#english) for SDK requirements, build commands, tests, release packaging and backup recovery. The two update channels use separate manifests, [HOME](updates/home.txt) and [Toggle](updates/toggle.txt).

## License and credits

MineNX source code is licensed under the [GNU GPL v3.0](LICENSE). The manager and nxui are based on [CardsNX 2.2 at e7d4c9c](https://github.com/ad3333m/CardsNX/tree/e7d4c9c), which builds on SwitchU. The December 17, 2026 changes introduced the HOME interface, CardsNX protocol support, a menu selector, backups, module verification and an SDL2 build. See the [upstream notices](THIRD_PARTY_NOTICES.md) and [DejaVu license](DejaVu-LICENSE). Third-party libraries retain their own notices.

Minecraft textures, sounds and other game assets belong to their respective owners. The GPL on the code grants no rights to those assets. See the [Minecraft Usage Guidelines](https://www.minecraft.net/en-us/usage-guidelines).

NOT AN OFFICIAL MINECRAFT PRODUCT. NOT APPROVED BY OR ASSOCIATED WITH MOJANG OR MICROSOFT. This fan project is independent of Nintendo.

---

## Русский

Откройте сундук, чтобы запустить игру, поставьте пластинку на проигрыватель или смените вид из окна с помощью карты над кроватью. В MineNX системное меню Nintendo Switch превращается в комнату, которую можно исследовать.

**[Скачать MineNX Toggle 1.2.4](https://github.com/Adamqqaa/MineNX/releases/download/toggle-v1.2.4/MineNX-Toggle.nro)** · [Установка](#установка) · [Комната](#как-устроена-комната) · [Игры](#библиотека-игр) · [Карта](#карта-и-погода) · [Оформление](#обустройство-дома) · [Музыка](#музыка-и-часы) · [Настройки](#интерфейс-и-состояние-switch) · [Восстановление HOME](#восстановление-home)

![Быстрое меню, системные приложения, карта, хоумбрю, проигрыватель и пробуждение в тайге](docs/v1/room.webp)

## HOME 1.0.1

Кот снова остаётся на кровати. Освещение комнаты и цвета пейзажа вернулись к виду из 0.24.1. Мини-плеер, системные функции и пользовательские настройки из 1.0.0 сохранены.

Откройте **Верстак → MineNX**. В обучении **A** показывает следующий экран, **L** возвращает назад, **B** пропускает обучение. В этой же вкладке его можно запустить снова.

| Комната | Обучение |
| --- | --- |
| ![Свет из окна](docs/v1/room.jpg) | ![Обучение](docs/v1/tour.jpg) |
| ![Настройки MineNX](docs/v1/options.jpg) | ![Мини-плеер](docs/v1/mini.jpg) |

- **Спрашивать перед запуском** по умолчанию выключено. Если включить, при запуске новой игры появится выбор пользователя. При возврате в запущенную игру вопроса не будет.
- **Экономия в простое** выключена по умолчанию. Если её включить, через минуту бездействия в комнате HOME запрашивает 30 FPS. При вводе целевая частота возвращается к 60 FPS. Разрешение остаётся 1280 × 720.
- В **Bluetooth Audio** видны сопряжённые устройства. «Поиск» запускает сканирование на 15 секунд. Нажмите **A** на устройстве для подключения или отключения. Функция зависит от доступа HOME к службам системы.
- Нажмите **ZL** в комнате для мини-плеера и просмотра заряда пары Joy-Con. В строке «Музыка» **A** ставит воспроизведение на паузу или продолжает его, **влево / вправо** меняют трек. Скриншотами и видео можно управлять через системный Альбом.

| Кот на кровати | Карта мира |
| --- | --- |
| ![Кот на кровати](docs/v1/cat.jpg) | ![Три локации](docs/v1/map.jpg) |

## Установка

[MineNX HOME 1.0.1](https://github.com/Adamqqaa/MineNX/releases/tag/v1.0.1-home) заменяет системное меню. Понадобятся Atmosphère, работающий Homebrew Menu и интернет на Switch. Toggle сам скачает архив и при первой установке сохранит исходные файлы. Устанавливать CardsNX или распаковывать ZIP вручную не нужно.

![MineNX Toggle 1.2 с предпросмотром комнаты, версией HOME и статусом замены HOME](docs/screenshots/toggle.png)

1. Скопируйте [MineNX-Toggle.nro](https://github.com/Adamqqaa/MineNX/releases/download/toggle-v1.2.4/MineNX-Toggle.nro) в `sdmc:/switch/`.
2. Сохраните игру и закройте её. Откройте **Homebrew Menu → MineNX Toggle**. Для полноэкранного hbmenu при стандартной настройке Atmosphère удерживайте **R** во время запуска установленной игры.
3. Нажмите **A**, чтобы проверить версию. Ещё раз **A** скачает пакет и установит HOME. Не выключайте консоль и не извлекайте карту.
4. После сообщения **DONE** нажмите **X** для перезагрузки или **+**, чтобы перезагрузить консоль позже вручную.

Интерфейс Toggle на английском языке. Кнопки **L / R** меняют предпросмотр. Выбирайте действия крестовиной, стиком или касанием. **A** подтверждает выбор, **B** отменяет. При восстановлении по умолчанию выбрана отмена, при перезагрузке — «Restart later».

### Обновления и откат без сети

| На главном экране Toggle | Действие |
| --- | --- |
| **A** · HOME | Проверить обновления HOME. Если появилась надпись **Up to date**, нажмите **B**, чтобы вернуться, или **A**, чтобы переустановить меню. |
| **X** · Toggle | Нажмите **X** или коснитесь **Update Toggle**. Сравните версии и нажмите **A** для загрузки. Затем **X** откроет новую версию, а **+** закроет приложение. При необходимости откройте Toggle снова через hbmenu. Перезагружать консоль не нужно. |
| **Y → Y → X** | Нажмите **Y → Y → X** в Toggle 1.2.4 для возврата к штатному меню Nintendo без сети. Toggle переносит всю папку `atmosphere/contents/0100000000001000` в свободный каталог, например `atmosphere/MineNX-disabled-000`. Все модификации HOME в этой папке отключаются, файлы сохраняются на карте. |

Если Toggle вылетает при запуске, замените NRO вручную. Последний этап запуска записывается в `sdmc:/switch/MineNX-Toggle.log`.

Обновление Toggle не меняет HOME. Предыдущая версия остаётся рядом с NRO под именем вроде `MineNX-Toggle.nro.1.2.0.bak`. Если замена прервалась, сохраните оба файла на компьютере и верните копии имя `MineNX-Toggle.nro`.

<details>
<summary>Какие файлы устанавливает Toggle?</summary>

Toggle сверяет размер и SHA-256 с [updates/home.txt](updates/home.txt), проверяет ZIP и сохраняет оригиналы в `config/MineNX/toggle/`. Загрузчик [PersonaNX v2.0](https://github.com/Adamqqaa/PersonaNX/releases/tag/v2.0) использует следующие пути. В резервную копию входят только эти четыре файла.

- `atmosphere/contents/0100000000001000/exefs.nsp`
- `switch/CardsNX/bin/menu/main`
- `switch/CardsNX/bin/menu/main.npdm`
- `config/CardsNX/frontend.txt`

</details>

## Как устроена комната

![Главный экран MineNX с сундуком, вишнёвой рощей и хотбаром](docs/screenshots/room.jpg)

> Скриншоты получены на компьютере в режиме предпросмотра MineNX при разрешении 1280×720. Показания консоли в предпросмотре условные.

Переключайте предметы кнопками **L / R**, крестовиной или левым стиком. Правый стик поворачивает камеру. Нажмите **A**, чтобы взаимодействовать с предметом, и **B**, чтобы вернуться. В комнате **X** предлагает закрыть запущенную игру.

| Предмет | Что можно сделать |
| --- | --- |
| Сундук под окном | Открыть библиотеку установленных игр, найти игру и запустить её |
| Шалкер | Перейти к системным приложениям и управлению контроллерами |
| Верстак | Настроить графику, интерфейс, звук, комнату и мир |
| Картина | Открыть альбом Switch или выбрать картину для стены |
| Книга | Посмотреть профиль, состояние консоли, статистику игр и версию MineNX. Страницы листаются кнопками **L / R** |
| Кровать | Перевести консоль в сон, перезагрузить или выключить её |
| Проигрыватель | Выбрать пластинку или музыку с microSD |
| Часы над камином | Приблизить циферблат и посмотреть время на консоли |
| Эндер-сундук | Открыть hbmenu или Sphaira в режиме приложения. Сначала закройте приостановленную игру. В открывшемся меню выберите приложение ещё раз |

## Библиотека игр

| Карусель над открытым сундуком | Сетка на 27 игр |
| --- | --- |
| ![Карусель с выбранной игрой и отметкой избранного](docs/screenshots/carousel.jpg) | ![Сетка в виде большого сундука с тремя рядами слотов](docs/screenshots/grid.jpg) |

На этих двух кадрах показана демонстрационная библиотека с обложками из MineNX. На Switch список заполняется установленными играми.

Карусель можно листать по кругу. Нажмите **Y**, чтобы открыть параметры библиотеки. В карусели и сетке на карточке запущенной игры **A** продолжает игру, а **X** запрашивает подтверждение закрытия. Вид по умолчанию выбирается на верстаке в разделе **Интерфейс → Вид библиотеки**.

| Кнопка | В библиотеке |
| --- | --- |
| **A** | Запустить выбранную игру. Чтобы отменить запуск, нажмите **B** во время анимации |
| **Y** | Вид библиотеки, фильтр избранного, поиск, сортировка и сведения |
| **ZL** | Добавить игру в избранное, закрепить или изменить обложку |
| **L / R** в сетке | Перейти на соседнюю страницу |

**Своя обложка.** Положите JPEG до 512 КиБ в `sdmc:/config/MineNX/covers/`. Имя файла — 16 цифр шестнадцатеричного Title ID с буквами в верхнем регистре и расширением `.jpg`. Выберите игру и нажмите **ZL → Обложка SD**. Если файла нет, MineNX покажет ожидаемый путь. Вернуть стандартную картинку можно через **Снять обложку**.

## Карта и погода

![Карта мира с вишнёвой рощей, заснеженной тайгой и пустыней](docs/screenshots/map.jpg)

Наведите прицел на карту над кроватью и нажмите **A** или выберите кровать в хотбаре и нажмите **Y**. Кнопки **L / R** перемещают указатель между локациями. **A** меняет вид за окном, **B** оставляет текущую локацию.

| Сакура на закате | Тайга |
| --- | --- |
| ![Закат над вишнёвой рощей](docs/screenshots/sunset.jpg) | ![Заснеженные ели за окном](docs/screenshots/taiga.jpg) |
| **Пустыня** | **Ночная гроза** |
| ![Песчаные холмы и кактусы](docs/screenshots/desert.jpg) | ![Ночной дождь за стеклом](docs/screenshots/storm.jpg) |

На верстаке выберите **Мир → Время суток → Часы Switch**, чтобы освещение менялось в течение дня. Солнце проходит по небу от восхода до заката. Ночью видны падающие звёзды и одна из восьми фаз луны, рассчитанная по дате. Можно зафиксировать день или ночь, а в комнате переключать их кнопкой **−**.

Доступны ясная погода, дождь, переменная погода и гроза. Во время грозы сначала видна вспышка, а через несколько секунд слышен гром. В комнате слышны огонь и мурлыканье кота. Звуки мира можно отключить отдельно, а для дождя есть собственная регулировка громкости.

## Обустройство дома

| Кот и карта над кроватью | Вкладка «Мир» |
| --- | --- |
| ![Рыжий кот с именем Мурзик на кровати](docs/screenshots/cat.jpg) | ![Локация, время, погода и лепестки](docs/v1/world.jpg) |

- **Кот.** Во вкладке **Комната** выберите один из 11 окрасов. В разделе **Комната → Имя кота** введите до 16 символов. Посмотрите на кота с включённым хотбаром, чтобы увидеть имя. Пустая строка скроет подпись.
- **Интерьер.** Для кровати и шалкера доступно по 16 цветов. Стены можно сделать из вишни, дуба, берёзы, ели, тёмного дуба или мангрового дерева.
- **Картины и цветы.** Выберите картину в хотбаре и нажмите **Y**, чтобы сменить полотно. Та же кнопка у обычного сундука меняет растения на подоконнике. Есть три картины, исходная композиция горшков и восемь вариантов растений.
- **Бронестойка.** Её можно убрать, оставить Стива или выбрать собственный скин. В **Комната → Скин по нику** введите ник Java Edition или ссылку на профиль NameMC. MineNX извлечёт ник, запросит скин у Mojang и сохранит его на карте. Для загрузки нужен интернет.
- **Локальный скин.** Перед запуском поместите PNG размером 64×64 или 64×32 до 128 КиБ в `sdmc:/config/MineNX/skin.png`. В пункте **Бронестойка** выберите **Свой скин**.

## Музыка и часы

| Проигрыватель | Часы в рамке над камином |
| --- | --- |
| ![Выбор пластинки Beginning 2](docs/screenshots/music.jpg) | ![Крупный план часов с цифровым временем Switch](docs/screenshots/clock.jpg) |

В проигрывателе десять записей — *Beginning 2*, *Cat*, *Chirp*, *Stal*, *Sweden*, *Wet Hands*, *Minecraft*, *Dry Hands*, *Subwoofer Lullaby* и *Mice on Venus*. Для своей музыки создайте папку `sdmc:/switch/MineNX/music/` и скопируйте туда MP3, OGG или WAV. Вложенные папки первого уровня служат плейлистами.

Нажмите **ZL** на проигрывателе. Поиск сначала обращается к Muzofond, при необходимости — к Openverse / Jamendo. **A** скачивает и включает трек, **X** только скачивает. Во время поиска или загрузки **X** отменяет операцию. Папка загрузок — `sdmc:/switch/MineNX/music/Downloads/`. Перед скачиванием проверьте права на трек.

В разделе «Плейлисты» **X** добавляет ссылку на текущую песню с SD. Оставьте исходный файл на месте. **A** открывает список, **Y** меняет название, **Минус** переносит список в скрытую папку `.removed-…`. Переименовать или убрать можно только пустой список или список из ссылок. Папка Downloads зарезервирована.

В проигрывателе **вверх / вниз** перематывают трек на десять секунд, если формат поддерживает перемотку. Для обложки положите рядом с песней JPEG с тем же именем или файл `cover.jpg` в её папку. Поддерживаются изображения до 512 × 512 пикселей и 512 КиБ.

В разделе «Очередь» **ZR** переключает библиотеку, следующие треки и избранное. **Y** добавляет песню в избранное или убирает из него. **A** включает выбранное, **X** добавляет песню в очередь на текущий сеанс. В ней до 32 треков. В списке следующих треков **X** убирает выбранную песню, **влево / вправо** меняют её позицию. При прокрутке выделение остаётся на экране.

| Библиотека музыки | Следующие треки |
| --- | --- |
| ![Треки и избранное](docs/v1/queue.jpg) | ![Очередь](docs/v1/next.jpg) |

| Поиск музыки | Плейлисты |
| --- | --- |
| ![Поиск композиций КИНО](docs/screenshots/music-search.png) | ![Создание и выбор плейлистов](docs/screenshots/music-playlists.png) |

**L / R** переключают треки, **A** ставит музыку на паузу или продолжает воспроизведение, **X** меняет плейлист, **Y** выбирает воспроизведение по кругу, повтор трека или случайный порядок, **ZL** открывает меню **Музыка**.

## Интерфейс и состояние Switch

| Быстрое меню по ZL | Настройки интерфейса на верстаке |
| --- | --- |
| ![Панель яркости, звука, музыки и быстрых действий](docs/screenshots/quick.jpg) | ![Настройка языка, хотбара, библиотеки, анимаций и прозрачности](docs/v1/interface.jpg) |

**ZL в комнате** открывает быстрое меню. Здесь можно изменить яркость и громкость, переключить музыку, перейти к контроллерам, альбому или верстаку, включить сон или экран блокировки. На экране блокировки видны дата, время и заряд. Для выхода нажмите любую кнопку.

Полоска опыта показывает заряд батареи. Левый и правый красные факелы загораются независимо при подключении соответствующего Joy-Con. Уведомления сообщают о подключении контроллера или питания и предупреждают о низком заряде.

HOME при запуске выбирает язык Switch. Для ручного выбора откройте **Верстак → Интерфейс → Язык**. Выберите **Системный**, чтобы снова использовать язык консоли.

На верстаке **L / R** меняют вкладку, вверх и вниз выбирают строку, влево и вправо меняют значение. **B** сохраняет настройки при выходе.

| Вкладка | Параметры |
| --- | --- |
| Графика | Сглаживание текстур, эффекты мира, счётчик FPS и экономия в простое |
| Интерфейс | Язык, хотбар и подсказки, вид библиотеки, скорость анимаций и непрозрачность |
| Звук | Звуки интерфейса, фоновая музыка, общая громкость, громкость дождя, звуки мира, пластинка и Bluetooth Audio |
| Комната | Дерево стен, кровать, шалкер, картина, цветы, окрас и имя кота, бронестойка и скин |
| Мир | Локация, время суток, погода и лепестки сакуры |
| Консоль | Яркость, подключение к интернету, назначение кнопок, профиль, добавление пользователя и редактор Mii |
| MineNX | Выбор пользователя перед запуском, чувствительность камеры, HD Rumble и обучение |

В разделах «Комната» и «Мир» удерживайте **Y** для предпросмотра.

![Комната и кот](docs/v1/roomtab.jpg)
![Звук и Bluetooth](docs/v1/soundtab.jpg)

![Вкладка «Консоль»](docs/screenshots/console.png)

## Системные приложения и ограничения HOME

![Карусель системных приложений над открытым шалкером](docs/screenshots/shulker.jpg)

В шалкере доступны eShop, альбом, контроллеры, сон, выбор пользователя и вкладка «Консоль». «Новости» читают до 64 статей из памяти консоли. **L / R** переключают статьи, вверх и вниз прокручивают текст. «Друзья» открывают системный список друзей. Полное приложение Nintendo Switch Online и штатное меню системных настроек недоступны.

Чтобы вернуться в игру, выберите её в сундуке. Для перехода в hbmenu используйте эндер-сундук. Чтобы закрыть приостановленную игру из комнаты, нажмите **X**, затем подтвердите кнопкой **A** или отмените кнопкой **B**. При выборе другой игры MineNX предложит закрыть текущую и дождётся подтверждения от CardsNX перед запуском. Несохранённые данные игры будут потеряны.

## Восстановление HOME

Если Toggle открывается, нажмите **Y → Y → X**. При чёрном экране полностью выключите Switch перед извлечением карты. При зависании удерживайте POWER около 20 секунд. Сохраните на компьютере `MineNX-boot.log` из корня карты, если он появился.

Чтобы отключить прежнюю подмену HOME, перенесите папку `atmosphere/contents/0100000000001000` с карты на компьютер и сохраните её. Это отключит и другие модификации HOME в этой папке. Не трогайте остальные папки. Безопасно извлеките карту и загрузите ту же конфигурацию Atmosphère. Если папки нет, не переносите другие каталоги наугад.

Для восстановления на компьютере подключите карту и выполните `python3 tools/restore_home.py /путь/к/SD`. Проверьте путь назначения. Добавьте `--apply`, чтобы [утилита](tools/restore_home.py) перенесла папку замены HOME и файл версии Toggle в резервную папку. Это отключит все модификации HOME из этой папки.

## Сборка из исходников

В [руководстве разработчика](toggle/README.md#русский) описаны требования к SDK, сборка, тесты, упаковка релизов и восстановление из резервной копии. Для обновлений используются два отдельных файла — [HOME](updates/home.txt) и [Toggle](updates/toggle.txt).

## Лицензия и авторство

Исходный код MineNX распространяется по [GNU GPL v3.0](LICENSE). Код менеджера и nxui основан на [CardsNX 2.2, e7d4c9c](https://github.com/ad3333m/CardsNX/tree/e7d4c9c), который использует SwitchU. Изменения MineNX от 17 декабря 2026 года включают отдельный интерфейс HOME, поддержку протокола CardsNX, диалог переключения, резервное копирование, проверку модуля и сборку SDL2. См. [уведомления исходного проекта](THIRD_PARTY_NOTICES.md) и [лицензию DejaVu](DejaVu-LICENSE). Исходники сторонних библиотек сохраняют собственные уведомления.

Текстуры, звуки и другие игровые ресурсы Minecraft принадлежат соответствующим правообладателям. GPL на код проекта не предоставляет прав на игровые ресурсы. Учитывайте [правила использования Minecraft](https://www.minecraft.net/en-us/usage-guidelines).

NOT AN OFFICIAL MINECRAFT PRODUCT. NOT APPROVED BY OR ASSOCIATED WITH MOJANG OR MICROSOFT. Неофициальный проект, не связанный с Nintendo.
