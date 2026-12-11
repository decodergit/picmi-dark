# Упаковка picmi-dark для Arch (AUR)

Пакет: **`picmi-dark`** — форк [KDE Picmi](https://invent.kde.org/games/picmi)
с тёмной темой, без обоев. Исходники — https://github.com/decodergit/picmi-dark.

Здесь лежат `PKGBUILD` и `.SRCINFO`. Собранный пакет и исходный тарбол в
репозиторий не коммитятся (они в `.gitignore`), их создаёт `makepkg`.

## Установка

Из AUR:

```bash
yay -S picmi-dark        # или: paru -S picmi-dark
```

Локально из готового пакета:

```bash
sudo pacman -U picmi-dark-25.12.0-4-x86_64.pkg.zst
```

Локально из исходников (нужны `makedepends` из PKGBUILD):

```bash
makepkg -si
```

Пакет **конфликтует** со стоковым `picmi` (оба ставят `/usr/bin/picmi` и
`/usr/share/picmi`), pacman предложит заменить его. `provides=('picmi')`
сохраняет довольными зависимости, которым нужен picmi.

## Зависимости (Arch/CachyOS)

```
runtime: glibc gcc-libs kconfigwidgets kcoreaddons kcrash kdbusaddons ki18n
         kiconthemes kwidgetsaddons kxmlgui libkdegames qt6-base qt6-svg
build:   cmake extra-cmake-modules gettext kdoctools kconfig
         (+ 7zip, если хочется сжимать тему 7-Zip вместо gzip)
```

Замечание про имена: в репозиториях Arch Frameworks 6 называются **без**
префикса `kf6-` — `kcoreaddons`, `kcrash`, `ki18n`, а не `kf6-coreaddons`.
Префиксные имена — из Debian/openSUSE; на Arch таких пакетов нет.

## Как обновить пакет

1. Внести правки в исходники, закоммитить, поднять `pkgrel` в `PKGBUILD`
   (или `pkgver` при переходе на новую версию upstream).
2. Собрать тарбол из тега:

   ```bash
   git archive --format=tar.gz --prefix=picmi-dark-$pkgver/ \
       -o picmi-dark-$pkgver.tar.gz HEAD -- . \
       ':(exclude)aur' ':(exclude)doc/plan.json' ':(exclude)doc/upstream.diff'
   ```

3. Приложить тарбол к релизу на GitHub и обновить в `PKGBUILD`:
   `source=()` (URL релиза) и `sha256sums=()` (`sha256sum` файла).
4. `makepkg --printsrcinfo > .SRCINFO`
5. `./publish.sh` — сам пересоберёт `.SRCINFO`, склонирует AUR-репозиторий,
   закоммитит и запушит (нужны аккаунт и SSH-ключ из инструкции ниже).
5. Приложить обновлённые `PKGBUILD` и `.SRCINFO` к AUR (ниже).

## Как опубликовать в AUR

Аккаунта AUR у автора пока нет — порядок такой (делается один раз):

1. Зарегистрироваться на <https://aur.archlinux.org> и подтвердить почту.
2. Сгенерировать ключ и добавить публичную часть в профиль AUR
   («SSH Public Key») — AUR принимает пуши только по SSH:

   ```bash
   ssh-keygen -t ed25519 -C "aur" -f ~/.ssh/aur_ed25519
   cat ~/.ssh/aur_ed25519.pub          # вставить в настройки профиля AUR
   ```

   Чтобы ssh сам подставлял ключ для AUR, добавить в `~/.ssh/config`:

   ```
   Host aur.archlinux.org
     User aur
     IdentityFile ~/.ssh/aur_ed25519
   ```

3. Запустить `./publish.sh` (он сделает шаги ниже сам) или сделать вручную —
   клонировать пустой репозиторий пакета, положить файлы, запушить:

   ```bash
   git clone ssh://aur@aur.archlinux.org/picmi-dark.git
   cp PKGBUILD .SRCINFO picmi-dark/
   cd picmi-dark
   git add PKGBUILD .SRCINFO
   git commit -m "Initial import: picmi-dark 25.12.0-4"
   git push
   ```

   В AUR попадают только `PKGBUILD`, `.SRCINFO` (и `.install`, если появится) —
   собранные пакеты и тарболы туда не кладут.

4. После первого пуша пакет появится на
   <https://aur.archlinux.org/packages/picmi-dark>; имя `picmi-dark` на момент
   подготовки было свободно. Если займут — переименовать `pkgname`.

Правила AUR кратко: `source=()` должен быть доступен по сети (поэтому тарбол
лежит в GitHub Releases), версия в `pkgver`/`pkgrel` должна увеличиваться,
`sha256sums` — реальные (не `SKIP`, если это не VCS-источник).
