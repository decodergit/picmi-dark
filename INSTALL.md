# picmi-dark — что в архиве

    picmi-dark/                       исходники форка (upstream picmi 25.12.0 + только оформление)
    picmi-dark-25.12.0.tar.gz         тот же исходник в виде тарбола — source для AUR
    picmi-dark-theme.patch            полный diff против upstream (git diff upstream..fork)
    aur/PKGBUILD, aur/.SRCINFO        готовый AUR-пакет (pkgrel=3, зависимости под Arch)
    aur/picmi-dark-25.12.0-3-x86_64.pkg.tar.zst  собранный пакет (поставить: sudo pacman -U ...)
    doc/preview/*.png                 скриншоты запущенной игры
    plan.json                         план работы по пунктам

## Быстрая установка

Из AUR (после публикации):

    yay -S picmi-dark

Локально из готового пакета:

    sudo pacman -U aur/picmi-dark-25.12.0-3-x86_64.pkg.tar.zst

Пакет конфликтует со стоковым picmi — pacman предложит его удалить.

Если уже стоит picmi-dark 25.12.0-2: в нём клики по подсвеченным клеткам
терялись, ставьте -3 (он же и заменит -2 при обновлении через pacman -U).

Локально из исходников (нужны makedepends из PKGBUILD; kdoctools обязателен):

    cd aur && makepkg -si      # тарбол уже лежит рядом, интернет не нужен

## Сборка руками

    cmake -B build -S picmi-dark -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
    cmake --build build -j$(nproc)
    sudo cmake --install build

Подробности, список изменений и палитра — в picmi-dark/README.md.

## Зависимости (Arch/CachyOS)

    runtime: glibc gcc-libs kconfigwidgets kcoreaddons kcrash kdbusaddons ki18n
             kiconthemes kwidgetsaddons kxmlgui libkdegames qt6-base qt6-svg
    build:   cmake extra-cmake-modules gettext kdoctools kconfig
             (+ pacman -S 7zip, если нужен svgz через 7-Zip вместо gzip)

    Замечание: в репозиториях Arch Frameworks 6 называются без префикса
    kf6- (kf6-* — имена Debian/openSUSE; в PKGBUILD раньше была ошибка).

    Если системного kdoctools поставить нельзя (нет root), он работает из
    локального префикса: распаковать пакет kdoctools + docbook-xsl +
    docbook-xml, переписать в них пути /usr/share/xml на локальные и
    собрать с -DCMAKE_PREFIX_PATH=<префикс>/usr (см. aur/PKGBUILD, build()).
