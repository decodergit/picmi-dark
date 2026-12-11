# Picmi Dark

Тёмный форк игры **Picmi** — нонограммы (японского кроссворда) из KDE Games.
Изменено **только оформление**: убраны фоновые обои, сделана аккуратная тёмная
тема доски. Логика игры, генератор уровней, переводы и управление — как в
upstream, ничего не переписано.

*A fork of [KDE Picmi](https://invent.kde.org/games/picmi) with a dark,
wallpaper-free theme. Game logic, levels and translations are upstream's.*

| | |
|---|---|
| Автор форка | decodergit <decodermail@gmail.com> |
| Исходный проект (upstream) | [games/picmi](https://invent.kde.org/games/picmi), версия **25.12.0** |
| Лицензия | **GPL-2.0-or-later**, как у upstream |
| Пакет | AUR `picmi-dark`, см. [`aur/`](aur/) |
| Этот репозиторий | https://github.com/decodergit/picmi-dark |

![Общий вид](doc/preview/window-dark.png)

## Что именно изменено

Всё сводится к внешнему виду — три вещи ломали тёмное оформление в оригинале:
обои на фоне, светлая тема доски и светлый системный фон вокруг неё.

### 1. Новая тема доски — `themes/picmi.svg`

Файл переписан с нуля (было 352 КБ инкскейповского SVG с встроенной
фотографией, стало ~6 КБ чистого SVG без единого растра). Все 11 ресурсов,
которые запрашивает `Renderer::Resource`, на месте и имеют точные габариты
(48×48 для клеток, 288×48 для полос подсказок), поэтому при растяжении под
размер клетки ничего не съезжает.

| Элемент | Было | Стало |
|---|---|---|
| `background` | фотография 1920×1200 | сплошной `#171a21`, без обоев |
| `cellframe` | светлая клетка с рамкой | `#1f232d`, сетка `#2c3341` |
| `box` (закрашенная) | картинка | индиго-градиент `#7b93dd → #5a6fbe`, скругление 4 |
| `cross` (пустая) | крестик | `#79839a`, толщина 3 |
| `highlight` (курсор) | белый прямоугольник | `#8fb0ff` 14 % + обводка |
| `streak1/2` (подсказки) | светлые клетки в рамках | плоские панели `#262c39` / `#20252f` |
| `divider` (каждые 5 клеток) | линия | `#dfe6f5` 100 %, 2 px — контраст 11:1 |
| `overview_*` (миникарта) | чёрный/белый | индиго / `#2b313d` |

Контраст проверен: номера подсказок `#dfe6f5` на панели — 11.2:1,
закрашенная клетка к пустой — 5.3:1 (норма WCAG AA для текста и UI).

### 2. Обои убраны из кода, а не только из картинки

Просто заменить картинку фоном недостаточно: игра рисовала обои отдельным
элементом сцены поверх всего, и любой альтернативный фон всё равно бы
перекрывался. Поэтому удалено:

* `BackgroundItem` (`src/gui/graphicsitems/pixmapitem.{h,cpp}`);
* `Scene::loadBackground()` и его вызов в `Scene::init()`;
* специальный случай кастомных обоев в `Renderer::getCachedPixmap()`;
* настройки «Background Image»: `Settings::customBgEnabled/customBgPath`,
  поля `bgDefaultRadioButton`, `bgCustomRadioButton`, `bgLineEdit`,
  `bgToolButton` и слот `bgToolButtonClicked()`.

Вместо обоев область вокруг доски заливается плоским цветом темы
(`View::setBackgroundBrush`, константа `THEME_BACKGROUND_COLOR`), поэтому
картинка одинаковая и на светлой, и на тёмной теме рабочего стола.

### 3. Мелочи, без которых тёмная тема выглядела бы сломанной

* `ZVALUE_HIGHLIGHT` поднят с `-3` до `8`: курсор раньше рисовался **под**
  клетками и полностью исчезал на закрашенных.
* Вместе с этим подъёмом пришлось чинить мышь: элемент подсветки, оказавшись
  выше клеток, забирал нажатия себе. `setEnabled(false)` его от этого не
  спасает — отключённый элемент всё равно участвует в поиске получателя
  клика. Поэтому все декоративные элементы (`PixmapItem`, `TextBannerItem`,
  `StreakItem`, `OverviewCellItem`) теперь явно отказываются от кнопок мыши
  (`setAcceptedMouseButtons(Qt::NoButton)`). До этой правки клики по клеткам
  подсвеченной строки и столбца бесследно пропадали — «доходят странно и
  далеко не с первого раза».
* Баннер «PAUSED» и номера подсказок по умолчанию стали светлыми
  (`THEME_TEXT_COLOR = #dfe6f5`, решённые дорожки — `#7fd1a0`).
* Тёмная палитра-фолбэк (`main.cpp`): если в системе светлая цветовая схема,
  меню и строка состояния остались бы светлой рамкой вокруг тёмной доски.
  В этом случае игра подставляет свою тёмную палитру (и стиль Fusion). На
  тёмной теме рабочего стола палитра **не трогается** — используется системная.
* Имя приложения и `Name` в `.desktop`/appdata — «Picmi Dark».

## Установка

Из AUR (пакет `picmi-dark`):

```bash
yay -S picmi-dark        # или: paru -S picmi-dark
```

Пакет **конфликтует** с обычным `picmi` (оба ставят `/usr/bin/picmi` и
`/usr/share/picmi`), но объявляет `provides=('picmi')`, поэтому зависимости,
которым нужен picmi, остаются довольны.

Локально из этого репозитория:

```bash
cd aur && makepkg -si
```

Подробности про пакет, зависимости и публикацию — в [`aur/README.md`](aur/README.md).

## Сборка из исходников

Зависимости (Debian/Ubuntu):

```bash
sudo apt install cmake extra-cmake-modules gettext \
     qt6-base-dev qt6-svg-dev \
     libkf6coreaddons-dev libkf6crash-dev libkf6dbusaddons-dev \
     libkf6doctools-dev libkf6i18n-dev libkf6widgetsaddons-dev \
     libkf6xmlgui-dev libkf6iconthemes-dev libkdegames6-dev
```

Arch: `base-devel cmake extra-cmake-modules kdoctools kcoreaddons kcrash
kdbusaddons ki18n kwidgetsaddons kxmlgui kiconthemes kconfigwidgets
libkdegames qt6-base qt6-svg`.

```bash
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build -j$(nproc)
sudo cmake --install build
```

Запуск без установки (из каталога сборки):

```bash
XDG_DATA_DIRS="$PWD/build:$XDG_DATA_DIRS" ./build/bin/picmi
```

Тесты:

```bash
cd build && ctest --output-on-failure
```

## Структура репозитория

```
.                      исходники игры (дерево upstream + правки форка)
aur/                   PKGBUILD и .SRCINFO для AUR, инструкция по публикации
doc/index.docbook      руководство (upstream)
doc/preview/           скриншоты форка
aur/publish.sh         публикация пакета в AUR (git push по SSH)
doc/upstream.diff      полный diff форка против upstream picmi 25.12.0
doc/plan.json          журнал работ по форку
test/gui/              регрессионный тест кликов мышью
```

## Что осталось от upstream

Всё остальное: правила и генератор уровней, `levels/`, все переводы (`po/`),
руководство (`doc/`), иконки, тесты движка. Diff с upstream — 28 файлов:
тема (`themes/picmi.svg`, `picmi.png`, `picmi.desktop`), правки кода
(`main.cpp`, `view.cpp`, `scene.cpp`, `renderer.cpp`, `settingswindow.*`,
`constants.h`, `pixmapitem.*`, `cellitem.cpp`, `streakitem.cpp`,
`textbanneritem.cpp`), новый тест `test/gui/`, документация и скриншоты.
Остальное — удаление кода обоев и переименование.

## Проверено

* сборка `cmake` + `make` без предупреждений и ошибок;
* установка в отдельный префикс, запуск под Xvfb, скриншоты в `doc/preview/`;
* тема конвертируется сборкой в `picmi.svgz`, все 11 элементов находятся;
* `PKGBUILD` проверен `bash -n`, `.SRCINFO` сверен с `PKGBUILD`;
* клики мышью — `test/gui/cellclick_test` (настоящие `QMouseEvent` через
  viewport): клик по клетке подсвеченной строки и столбца, одиночность
  изменения, клик по соседней клетке после нажатия. Без правки декоративных
  элементов тест падает, с правкой — зелёный.

## Авторы и лицензия

Форк: **decodergit** <decodermail@gmail.com>.

Upstream: **Jakob Gruber** и участники KDE —
[games/picmi](https://invent.kde.org/games/picmi). Полный список в
[`AUTHORS`](AUTHORS).

Код распространяется под **GPL-2.0-or-later**, как и оригинальный Picmi:
полный текст — в [`LICENSE`](LICENSE), тексты всех лицензий проекта — в
[`LICENSES/`](LICENSES/). В каждом файле сохранён исходный заголовок SPDX,
поэтому авторство upstream видно и в самих файлах.
