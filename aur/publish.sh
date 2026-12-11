#!/bin/bash
# Публикация или обновление пакета picmi-dark в AUR.
#
# Требуется: аккаунт на aur.archlinux.org и SSH-ключ, добавленный в профиль
# (см. README.md рядом). Запускать из каталога aur/ после того, как PKGBUILD
# и .SRCINFO готовы.
set -euo pipefail

cd "$(dirname "$0")"

pkgname=picmi-dark
pkgver=$(sed -n 's/^pkgver=//p' PKGBUILD)
pkgrel=$(sed -n 's/^pkgrel=//p' PKGBUILD)

echo "==> Пересборка .SRCINFO"
makepkg --printsrcinfo > .SRCINFO

work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

echo "==> Клонирование AUR-репозитория $pkgname"
git clone "ssh://aur@aur.archlinux.org/${pkgname}.git" "$work/$pkgname"

cp PKGBUILD .SRCINFO "$work/$pkgname/"
cd "$work/$pkgname"

git add PKGBUILD .SRCINFO

if git diff --cached --quiet; then
    echo "==> Изменений нет, пуш не нужен"
    exit 0
fi

git commit -m "Update to ${pkgver}-${pkgrel}"
echo "==> Пуш в AUR"
git push
echo "==> Готово: https://aur.archlinux.org/packages/${pkgname}"
