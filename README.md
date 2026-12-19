# MineNX HOME

[English](#english) · [Русский](#русский)

## English

Open the chest to launch a game, put a record on the jukebox or use the map above the bed to change the view outside. MineNX turns the Nintendo Switch HOME menu into a room you can explore.

**[Download MineNX Toggle 1.2.4](https://github.com/Adamqqaa/MineNX/releases/download/toggle-v1.2.4/MineNX-Toggle.nro)** · [Install](#install) · [Controls](#room-controls) · [Games](#game-library) · [Map](#map-and-weather) · [Decor](#customize-the-room) · [Music](#music-and-clock) · [Settings](#interface-and-switch-status) · [Recovery](#restore-home)

## What's new in HOME 0.23.22

Minor performance and stability improvements.

In MineNX Toggle, press **A** to check for HOME 0.23.22, **A** to install, then **X** when you see **DONE** to restart.

## HOME 0.23.21

The jukebox can now find and download music by itself. Press **ZL** on the jukebox to open the Music menu, choose **Search** and type a title or artist. Press **A** on a result to download and play it, or **X** to only download it. Files are saved in `sdmc:/switch/MineNX/music/Downloads/` and appear in the **Downloads** playlist.

Search uses the free Openverse catalogue of Jamendo tracks. It needs no account and no VPN. The catalogue contains freely licensed music rather than paid streaming catalogues. A `.txt` file with the artist, licence and source is saved next to every download.

Playlists are created in the Music menu: choose **Playlists → New playlist**, select a playlist and press **X** to add a copy of the current song. **A** opens the selected playlist. Built-in records cannot be added to playlists.

In MineNX Toggle, press **A** to check for HOME 0.23.21, **A** to install, then **X** when you see **DONE** to restart. Your current Toggle 1.2.4 is ready to use.

## HOME 0.23.20

The cherry grove now has flowers along the pond, floating petals and lanterns by the gate. Snowy peaks frame the taiga bridge, and stepped sandstone ridges rise behind the desert arch.

Outdoor shadows are baked during the build. A softer glow around the sun and distance haze give the scenery more depth.

## HOME 0.23.18

Select the running game in the carousel or grid. Press **A** to resume or **X** to close. Confirm with **A** or cancel with **B**. Closing loses unsaved progress.

**Y** opens library options on every card. **ZL** opens game actions. On other cards, **X** also opens library options.

## HOME 0.23.11

- MineNX shows the lock screen at startup and on wake. Press any button to unlock.
- Open **System Settings** in the shulker box or **Console** at the crafting table. Press **B** to return.
- The painting opens a carousel with Album and three wall designs. The bed keeps its vertical power menu.
- Book pages use solid ink at every interface opacity. All 32 bed and shulker icons have been corrected.
- The jukebox has ten tracks. Adding a favorite no longer plays the achievement sound.
- **+** resumes a suspended game and otherwise leaves HOME open. The shulker box now offers locally saved news and the system friend list.

<details>
<summary>HOME 0.23.10</summary>


- **Lock screen.** The camera looks out over your current landscape. Time, date and battery level sit along the bottom, leaving the view open.
- **Text and controls.** Minecraft Java Edition bitmap letters replace the old font. English and Russian text now has solid pixel edges. Stick presses have distinct symbols so you can tell them apart from L and R.
- **Menus.** The game chest, Ender chest, shulker box and jukebox share the same slot design. The 27-slot grid, settings, quick menu, game details and power controls now use the same colors and selection outline.
- **Library.** Short lists show each item once. Scrolling past the first or last game keeps the selection in bounds while game information loads.
- **Launching.** The cover lifts from the selected slot and shrinks into a spark. Press **B** during the half-second transition to cancel.
- **Room.** You can select either half of the bed. Aim directly at the cat to wake it. Selecting the bed alone leaves it asleep.
- **Notifications.** Alerts slide in from the left when the quick menu is open, keeping its controls visible.

</details>

![Lock screen at night](docs/screenshots/lock-night.png)

## Install

[MineNX HOME 0.23.22](https://github.com/Adamqqaa/MineNX/releases/tag/v0.23.22-home) replaces the system HOME menu. You need Atmosphère, a working Homebrew Menu and an internet connection on your Switch. Toggle downloads the package and backs up the original files on the first installation. You can skip installing CardsNX and unpacking ZIP files.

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

Choose **Графика → Время суток → Часы Switch** (Graphics → Time of day → Switch clock) at the crafting table to follow local time. The sun moves from sunrise to sunset. At night, look for shooting stars and one of eight moon phases calculated from the date. You can also lock the scene to day or night and switch with **−** in the room.

Choose clear skies, rain, changing weather or a thunderstorm. Thunder follows each flash of lightning after a short delay. You can mute ambient sounds, including the fire and the cat’s purr, and adjust rain volume separately.

## Customize the room

| Cat and wall map | World settings |
| --- | --- |
| ![A ginger cat with a name tag on the bed](docs/screenshots/cat.jpg) | ![Location, plants, armor stand, skin and cat name settings](docs/screenshots/world.jpg) |

- **Cat.** Pick one of 11 coats under Room. Enter up to 16 characters under World → Cat name. Look at the cat with the hotbar visible to see its name. Leave the field blank to hide it.
- **Furniture.** Choose from 16 colors each for the bed and shulker box. Wall options include cherry, oak, birch, spruce, dark oak and mangrove.
- **Paintings and flowers.** Select the painting in the hotbar and press **Y** to cycle through three paintings. With the regular chest selected, **Y** cycles through the original arrangement and eight plant options.
- **Armor stand.** Hide it, keep Steve or use your own skin. Under World → Skin by username, enter a Java Edition username or NameMC profile link. MineNX extracts the name, downloads the skin from Mojang and saves it on the card. This requires internet access.
- **Local skin.** Before launch, save a 64×64 or 64×32 PNG up to 128 KiB as `sdmc:/config/MineNX/skin.png`. Choose Armor stand → Custom skin.

## Music and clock

| Jukebox | Clock above the fireplace |
| --- | --- |
| ![Selecting the Beginning 2 record](docs/screenshots/music.jpg) | ![Clock with a digital Switch time display](docs/screenshots/clock.jpg) |

The jukebox includes *Beginning 2*, *Cat*, *Chirp*, *Stal*, *Sweden*, *Wet Hands*, *Minecraft*, *Dry Hands*, *Subwoofer Lullaby* and *Mice on Venus*. Put MP3, OGG or WAV files in `sdmc:/switch/MineNX/music/`. Each immediate subfolder becomes a playlist.

Press **ZL** on the jukebox to open the **Music** menu. **Search** looks up freely licensed tracks in the Openverse/Jamendo catalogue. Enter a title or artist, then press **A** to download and play a result or **X** to only download it. Files go to `sdmc:/switch/MineNX/music/Downloads/`. **Playlists** creates new folders with **New playlist**; press **X** on a playlist to copy the current song into it and **A** to open it. Built-in records cannot be added to playlists. Online search needs the internet but no account or VPN.

| Music search | Playlists |
| --- | --- |
| ![Searching for КИНО](docs/screenshots/music-search.png) | ![Creating and choosing playlists](docs/screenshots/music-playlists.png) |

**L / R** change tracks, **A** pauses or resumes, **X** switches playlists, **Y** cycles through loop, repeat one and shuffle and **ZL** opens the Music menu.

## Interface and Switch status

| Quick menu | Interface settings |
| --- | --- |
| ![Brightness, volume and shortcuts](docs/screenshots/quick.jpg) | ![Hotbar, FPS, sensitivity, layout, animation speed and opacity](docs/screenshots/interface.png) |

Press **ZL** in the room to adjust brightness and volume, control music, open Controllers, Album or the crafting table, enter sleep mode or lock the screen. The lock screen shows the date, time and battery level. Press any button to dismiss it.

The experience bar shows battery charge. The left and right redstone torches light up independently when the corresponding Joy-Con connects. Notifications appear when a controller or charger connects and when the battery is low.

HOME 0.23.22 follows the Switch language at startup. Select **Graphics → Language** at the crafting table to override it. Select **System** to follow the console again.

At the crafting table, switch tabs with **L / R**, select rows with **Up / Down** and change values with **Left / Right**. **B** saves and exits.

| Tab | Settings |
| --- | --- |
| Graphics | Time of day, cherry petals, texture smoothing and weather |
| Interface | Hotbar and hints, FPS counter, camera sensitivity (25–200%), library layout, animation speed (50–200%) and opacity (30–100%) |
| Audio | Interface sounds, background music, master volume and rain volume |
| Room | Bed, shulker box, cat coat, wall wood, painting and record |
| World | Location, flowers, armor stand, ambient sounds, skin download and cat name |
| Console | Brightness, internet connection, button mapping, profile, user creation and Mii editor |

![Console settings](docs/screenshots/console.png)

## System apps and HOME limitations

![System app carousel above the shulker box](docs/screenshots/shulker.jpg)

The shulker box offers eShop, Album, Controllers, sleep, user selection and the Console tab. News reads up to 64 locally stored articles. Use **L / R** to change articles and **Up / Down** to scroll. Friends opens the system friend list. The full Nintendo Switch Online app and the original System Settings menu are unavailable.

Select the running game in the chest to resume it. Open hbmenu from the Ender chest. To close a suspended game from the room, press **X**, then confirm with **A** or cancel with **B**. Selecting another game offers to close the current one and waits for confirmation from CardsNX before launching it. **Unsaved progress will be lost.**

## Restore HOME

If Toggle opens, press **Y → Y → X**. If the screen stays black, turn off the console completely before removing the card. If it is frozen, hold POWER for about 20 seconds. Save `MineNX-boot.log` from the card root to your computer if present.

To disable the HOME override, move `atmosphere/contents/0100000000001000` from the card to your computer. Keep the folder. This also disables other HOME modifications in it. Leave other folders untouched. Safely eject the card and boot the same Atmosphère configuration.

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

## Что нового в HOME 0.23.22

Небольшие оптимизации производительности и улучшения стабильности.

В MineNX Toggle нажмите **A** для проверки версии HOME 0.23.22, затем **A** для установки. Когда появится **DONE**, нажмите **X** для перезагрузки.

## HOME 0.23.21

Музыкальный блок теперь сам ищет и скачивает песни. Нажмите **ZL** на проигрывателе, чтобы открыть меню **Музыка**, выберите **Поиск** и введите название или исполнителя. **A** на результате скачивает и сразу включает трек, **X** — только скачивает. Файлы сохраняются в `sdmc:/switch/MineNX/music/Downloads/` и появляются в плейлисте **Загрузки**.

Поиск идёт по бесплатному каталогу Openverse (треки Jamendo). Аккаунт и VPN не нужны. В каталоге музыка со свободными лицензиями, а не платные стриминговые сервисы. Рядом с каждым файлом сохраняется `.txt` с исполнителем, лицензией и источником.

Плейлисты создаются в меню **Музыка**: **Плейлисты → Новый плейлист**, затем выберите плейлист и нажмите **X**, чтобы добавить копию текущего трека. **A** открывает выбранный плейлист. Встроенные пластинки добавить нельзя.

В MineNX Toggle нажмите **A** для проверки версии HOME 0.23.21, затем **A** для установки. Когда появится **DONE**, нажмите **X** для перезагрузки. Если у вас уже есть Toggle 1.2.4, заменять NRO не нужно.

## HOME 0.23.20

На берегах пруда в вишнёвой роще появились цветы, на воде — лепестки, а у ворот — фонари. За мостом в тайге видны заснеженные вершины, за аркой в пустыне — ступенчатые скалы из песчаника.

Тени на земле рассчитываются при сборке. Мягкое свечение вокруг солнца и дымка вдали добавляют пейзажу глубины.

## HOME 0.23.18

Выберите запущенную игру в карусели или сетке. Нажмите **A**, чтобы продолжить, или **X**, чтобы закрыть. Подтвердите кнопкой **A** или отмените кнопкой **B**. При закрытии теряется несохранённый прогресс.

**Y** открывает параметры библиотеки на любой карточке. **ZL** открывает действия с игрой. На остальных карточках параметры библиотеки также доступны по **X**.

## HOME 0.23.11

- Экран блокировки появляется при включении и пробуждении. Для разблокировки нажмите любую кнопку.
- Откройте **Системные настройки** в шалкере или **Консоль** на верстаке. Нажмите **B** для возврата.
- Картина открывает карусель с альбомом и тремя картинами для стены. У кровати осталось вертикальное меню питания.
- Текст в книге читается при любой прозрачности интерфейса. Исправлены 32 иконки кроватей и шалкеров.
- В проигрывателе десять треков. Добавление игры в избранное больше не сопровождается звуком достижения.
- Чтобы вернуться в игру, выберите её в сундуке. Если игры нет, HOME остаётся открытым. В шалкере доступны сохранённые новости и системный список друзей.

<details>
<summary>HOME 0.23.10</summary>


- **Экран блокировки.** Камера показывает пейзаж за окном в выбранной локации. Время, дата и заряд расположены внизу экрана.
- **Текст и управление.** Для кириллицы и латиницы используется растровый шрифт Minecraft Java Edition. Убрали полупрозрачные стыки внутри букв. Нажатия стиков теперь легко отличить от кнопок L и R.
- **Меню.** Сундук с играми, эндер-сундук, шалкер и проигрыватель получили одинаковые рамки слотов. В сетке из 27 ячеек, настройках, быстром меню, сведениях об игре и меню питания теперь те же цвета и подсветка выбора.
- **Библиотека.** В коротких списках иконки больше не повторяются. Исправили ошибку выбора игры при прокрутке через начало или конец списка во время загрузки сведений.
- **Запуск.** Обложка вылетает из выбранной ячейки и сжимается в искру. В течение полусекунды запуск можно отменить кнопкой **B**.
- **Комната.** Выбрать кровать можно по обеим половинам. Чтобы разбудить кота, наведите прицел прямо на него. При выборе кровати кот продолжит спать.
- **Уведомления.** Пока открыто быстрое меню, уведомления появляются слева и оставляют кнопки на виду.

</details>

![Экран блокировки ночью](docs/screenshots/lock-night.png)

## Установка

[MineNX HOME 0.23.22](https://github.com/Adamqqaa/MineNX/releases/tag/v0.23.22-home) заменяет системное меню. Понадобятся Atmosphère, работающий Homebrew Menu и интернет на Switch. Toggle сам скачает архив и при первой установке сохранит исходные файлы. Устанавливать CardsNX или распаковывать ZIP вручную не нужно.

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

На верстаке выберите **Графика → Время суток → Часы Switch**, чтобы освещение менялось в течение дня. Солнце проходит по небу от восхода до заката. Ночью видны падающие звёзды и одна из восьми фаз луны, рассчитанная по дате. Можно зафиксировать день или ночь, а в комнате переключать их кнопкой **−**.

Доступны ясная погода, дождь, переменная погода и гроза. Во время грозы сначала видна вспышка, а через несколько секунд слышен гром. В комнате слышны огонь и мурлыканье кота. Звуки мира можно отключить отдельно, а для дождя есть собственная регулировка громкости.

## Обустройство дома

| Кот и карта над кроватью | Вкладка «Мир» |
| --- | --- |
| ![Рыжий кот с именем Мурзик на кровати](docs/screenshots/cat.jpg) | ![Выбор локации, цветов, бронестойки, скина и имени кота](docs/screenshots/world.jpg) |

- **Кот.** Во вкладке **Комната** выберите один из 11 окрасов. В разделе **Мир → Имя кота** введите до 16 символов. Посмотрите на кота с включённым хотбаром, чтобы увидеть имя. Пустая строка скроет подпись.
- **Интерьер.** Для кровати и шалкера доступно по 16 цветов. Стены можно сделать из вишни, дуба, берёзы, ели, тёмного дуба или мангрового дерева.
- **Картины и цветы.** Выберите картину в хотбаре и нажмите **Y**, чтобы сменить полотно. Та же кнопка у обычного сундука меняет растения на подоконнике. Есть три картины, исходная композиция горшков и восемь вариантов растений.
- **Бронестойка.** Её можно убрать, оставить Стива или выбрать собственный скин. В **Мир → Скин по нику** введите ник Java Edition или ссылку на профиль NameMC. MineNX извлечёт ник, запросит скин у Mojang и сохранит его на карте. Для загрузки нужен интернет.
- **Локальный скин.** Перед запуском поместите PNG размером 64×64 или 64×32 до 128 КиБ в `sdmc:/config/MineNX/skin.png`. В пункте **Бронестойка** выберите **Свой скин**.

## Музыка и часы

| Проигрыватель | Часы в рамке над камином |
| --- | --- |
| ![Выбор пластинки Beginning 2](docs/screenshots/music.jpg) | ![Крупный план часов с цифровым временем Switch](docs/screenshots/clock.jpg) |

В проигрывателе десять записей — *Beginning 2*, *Cat*, *Chirp*, *Stal*, *Sweden*, *Wet Hands*, *Minecraft*, *Dry Hands*, *Subwoofer Lullaby* и *Mice on Venus*. Для своей музыки создайте папку `sdmc:/switch/MineNX/music/` и скопируйте туда MP3, OGG или WAV. Вложенные папки первого уровня служат плейлистами.

**ZL** на проигрывателе открывает меню **Музыка**. **Поиск** ищет треки со свободными лицензиями в каталоге Openverse/Jamendo. Введите название или исполнителя, затем нажмите **A**, чтобы скачать и включить трек, или **X**, чтобы только скачать. Файлы сохраняются в `sdmc:/switch/MineNX/music/Downloads/`. В разделе **Плейлисты** кнопка **Новый плейлист** создаёт папку, **X** копирует текущий трек в выбранный плейлист, **A** открывает его. Встроенные пластинки добавить нельзя. Для онлайн-поиска нужен интернет, аккаунт и VPN не нужны.

| Поиск музыки | Плейлисты |
| --- | --- |
| ![Поиск композиций КИНО](docs/screenshots/music-search.png) | ![Создание и выбор плейлистов](docs/screenshots/music-playlists.png) |

**L / R** переключают треки, **A** ставит музыку на паузу или продолжает воспроизведение, **X** меняет плейлист, **Y** выбирает воспроизведение по кругу, повтор трека или случайный порядок, **ZL** открывает меню **Музыка**.

## Интерфейс и состояние Switch

| Быстрое меню по ZL | Настройки интерфейса на верстаке |
| --- | --- |
| ![Панель яркости, звука, музыки и быстрых действий](docs/screenshots/quick.jpg) | ![Настройка хотбара, FPS, чувствительности, библиотеки, анимаций и прозрачности](docs/screenshots/interface.png) |

**ZL в комнате** открывает быстрое меню. Здесь можно изменить яркость и громкость, переключить музыку, перейти к контроллерам, альбому или верстаку, включить сон или экран блокировки. На экране блокировки видны дата, время и заряд. Для выхода нажмите любую кнопку.

Полоска опыта показывает заряд батареи. Левый и правый красные факелы загораются независимо при подключении соответствующего Joy-Con. Уведомления сообщают о подключении контроллера или питания и предупреждают о низком заряде.

HOME 0.23.22 при запуске выбирает язык Switch. Для ручного выбора откройте **Верстак → Графика → Язык**. Выберите **Системный**, чтобы снова использовать язык консоли.

На верстаке **L / R** меняют вкладку, вверх и вниз выбирают строку, влево и вправо меняют значение. **B** сохраняет настройки при выходе.

| Вкладка | Параметры |
| --- | --- |
| Графика | Время суток, лепестки сакуры, сглаживание текстур и погода |
| Интерфейс | Хотбар и подсказки, счётчик FPS, чувствительность камеры от 25 до 200%, вид библиотеки, скорость анимаций от 50 до 200% и непрозрачность от 30 до 100% |
| Звук | Звуки интерфейса, фоновая музыка, общая громкость и громкость дождя |
| Комната | Кровать, шалкер, окрас кота, дерево стен, картина и пластинка |
| Мир | Локация, цветы, бронестойка, звуки мира, загрузка скина и имя кота |
| Консоль | Яркость, подключение к интернету, назначение кнопок, профиль, добавление пользователя и редактор Mii |

![Вкладка «Консоль»](docs/screenshots/console.png)

## Системные приложения и ограничения HOME

![Карусель системных приложений над открытым шалкером](docs/screenshots/shulker.jpg)

В шалкере доступны eShop, альбом, контроллеры, сон, выбор пользователя и вкладка «Консоль». «Новости» читают до 64 статей из памяти консоли. **L / R** переключают статьи, вверх и вниз прокручивают текст. «Друзья» открывают системный список друзей. Полное приложение Nintendo Switch Online и штатное меню системных настроек недоступны.

Чтобы вернуться в игру, выберите её в сундуке. Для перехода в hbmenu используйте эндер-сундук. Чтобы закрыть приостановленную игру из комнаты, нажмите **X**, затем подтвердите кнопкой **A** или отмените кнопкой **B**. При выборе другой игры MineNX предложит закрыть текущую и дождётся подтверждения от CardsNX перед запуском. Несохранённые данные игры будут потеряны.

## Восстановление HOME

Если Toggle открывается, нажмите **Y → Y → X**. При чёрном экране полностью выключите Switch перед извлечением карты. При зависании удерживайте POWER около 20 секунд. Сохраните на компьютере `MineNX-boot.log` из корня карты, если он появился.

Чтобы отключить прежнюю подмену HOME, перенесите папку `atmosphere/contents/0100000000001000` с карты на компьютер и сохраните её. Это отключит и другие модификации HOME в этой папке. Не трогайте остальные папки. Безопасно извлеките карту и загрузите ту же конфигурацию Atmosphère. Если папки нет, не переносите другие каталоги наугад.

## Сборка из исходников

В [руководстве разработчика](toggle/README.md#русский) описаны требования к SDK, сборка, тесты, упаковка релизов и восстановление из резервной копии. Для обновлений используются два отдельных файла — [HOME](updates/home.txt) и [Toggle](updates/toggle.txt).

## Лицензия и авторство

Исходный код MineNX распространяется по [GNU GPL v3.0](LICENSE). Код менеджера и nxui основан на [CardsNX 2.2, e7d4c9c](https://github.com/ad3333m/CardsNX/tree/e7d4c9c), который использует SwitchU. Изменения MineNX от 17 декабря 2026 года включают отдельный интерфейс HOME, поддержку протокола CardsNX, диалог переключения, резервное копирование, проверку модуля и сборку SDL2. См. [уведомления исходного проекта](THIRD_PARTY_NOTICES.md) и [лицензию DejaVu](DejaVu-LICENSE). Исходники сторонних библиотек сохраняют собственные уведомления.

Текстуры, звуки и другие игровые ресурсы Minecraft принадлежат соответствующим правообладателям. GPL на код проекта не предоставляет прав на игровые ресурсы. Учитывайте [правила использования Minecraft](https://www.minecraft.net/en-us/usage-guidelines).

NOT AN OFFICIAL MINECRAFT PRODUCT. NOT APPROVED BY OR ASSOCIATED WITH MOJANG OR MICROSOFT. Неофициальный проект, не связанный с Nintendo.
