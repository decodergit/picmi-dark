# picmi-dark — что в архиве

    picmi-dark/                       исходники форка (upstream picmi 25.12.0 + только оформление)
    picmi-dark-25.12.0.tar.gz         тот же исходник в виде тарбола — source для AUR
    picmi-dark-theme.patch            полный diff против upstream (git diff upstream..fork)
    aur/PKGBUILD, aur/.SRCINFO        готовый AUR-пакет
    aur/picmi-dark-25.12.0-1-x86_64.pkg.tar.gz   уже собранный пакет (можно поставить: pacman -U ...)
    doc/preview/*.png                 скриншоты запущенной игры
    plan.json                         план работы по пунктам

## Быстрая установка

Из AUR (после публикации):

    yay -S picmi-dark

Локально из готового пакета:

    sudo pacman -U aur/picmi-dark-25.12.0-1-x86_64.pkg.tar.gz

Локально из исходников:

    cd aur && makepkg -si      # тарбол уже лежит рядом, интернет не нужен

## Сборка руками

    cmake -B build -S picmi-dark -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
    cmake --build build -j$(nproc)
    sudo cmake --install build

Подробности, список изменений и палитра — в picmi-dark/README.md.
