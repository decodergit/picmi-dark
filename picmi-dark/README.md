# Picmi Dark

Форк игры **Picmi** (нонограмма / японский кроссворд из KDE Games) для Linux,
в котором изменено **только оформление**: убраны фоновые обои и сделана
аккуратная тёмная тема. Логика игры, уровни, переводы и управление — как в
upstream, ничего не переписано.

* upstream: `games/picmi`, версия **25.12.0** (KDE)
* лицензия: **GPL-2.0-or-later** (как у upstream)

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
| `divider` (каждые 5 клеток) | линия | `#b9c6e0` 26 % |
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

## Сборка из исходников

Зависимости (Debian/Ubuntu):

```bash
sudo apt install cmake extra-cmake-modules gettext \
     qt6-base-dev qt6-svg-dev \
     libkf6coreaddons-dev libkf6crash-dev libkf6dbusaddons-dev \
     libkf6doctools-dev libkf6i18n-dev libkf6widgetsaddons-dev \
     libkf6xmlgui-dev libkf6iconthemes-dev libkdegames6-dev
```

Arch: `base-devel cmake extra-cmake-modules kdoctools kf6-{coreaddons,crash,dbusaddons,i18n,widgetsaddons,xmlgui,iconthemes} libkdegames qt6-{base,svg}`.

```bash
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build -j$(nproc)
sudo cmake --install build
```

Запуск без установки (из каталога сборки):

```bash
XDG_DATA_DIRS="$PWD/build:$XDG_DATA_DIRS" ./build/bin/picmi
```

## Установка пакетом из AUR

Пакет называется `picmi-dark`; он собирается из форка и **конфликтует** с
обычным `picmi` (оба ставят `/usr/bin/picmi` и `/usr/share/picmi`), но
`provides=('picmi')`, поэтому зависимости, которым нужен picmi, останутся
довольны.

```bash
cd aur
makepkg -si
```

Обычная установка из AUR (после публикации, см. ниже):

```bash
yay -S picmi-dark     # или: paru -S picmi-dark
```

### Как выложить пакет в AUR

В `aur/` лежит готовый `PKGBUILD` и `.SRCINFO`; исходник —
`picmi-dark-25.12.0.tar.gz` (собирается командой `git archive`, см. ниже).
AUR требует, чтобы `source=()` был доступен по сети, поэтому:

1. Залейте форк в публичный git (GitHub/GitLab/Codeberg/собственный сервер).
2. В `PKGBUILD` замените источник на git-вариант и обновите `.SRCINFO`:

   ```bash
   source=("$pkgname::git+https://example.org/you/picmi-dark.git#tag=v25.12.0-dark1")
   sha256sums=('SKIP')
   ```

   либо оставьте тарбол, но положите его на публичный URL:

   ```bash
   source=("https://example.org/you/picmi-dark-$pkgver.tar.gz")
   sha256sums=('<sha256 файла>')
   ```

3. `makepkg --printsrcinfo > .SRCINFO`
4. `git clone ssh://aur@aur.archlinux.org/picmi-dark.git && cd picmi-dark`
   (имя может быть занято — проверьте на aur.archlinux.org), скопируйте
   `PKGBUILD` и `.SRCINFO`, затем `git add . && git commit -m "Initial import" && git push`.

Пересобрать исходный тарбол после правок кода:

```bash
git archive --format=tar.gz --prefix=picmi-dark-25.12.0/ \
    -o picmi-dark-25.12.0.tar.gz HEAD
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

* сборка `cmake` + `make` без предупреждений и ошибок (Qt 6.8, KF 6.13, Debian trixie);
* установка в отдельный префикс, запуск под Xvfb, скриншоты в `doc/preview/`;
* тема конвертируется сборкой в `picmi.svgz`, все 11 элементов находятся;
* `PKGBUILD` проверен `bash -n`, `.SRCINFO` сверен с `PKGBUILD`;
* клики мышью — `test/gui/cellclick_test` (настоящие `QMouseEvent` через
  viewport): клик по клетке подсвеченной строки и столбца, одиночность
  изменения, клик по соседней клетке после нажатия. Без правки декоративных
  элементов тест падает, с правкой — зелёный.

## Лицензия

GPL-2.0-or-later, как у оригинального Picmi. Авторы upstream — Jakob Gruber и
участники KDE; изменения форка — под той же лицензией. Файлы сохраняют
исходные заголовки SPDX.
