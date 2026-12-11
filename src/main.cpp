/*
    SPDX-FileCopyrightText: 2015 Jakob Gruber <jakob.gruber@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include <config.h>
#include <picmi_version.h>

#include <KAboutData>
#include <KCrash>
#include <KDBusService>
#include <KLocalizedString>
#define HAVE_KICONTHEME __has_include(<KIconTheme>)
#if HAVE_KICONTHEME
#include <KIconTheme>
#endif

#define HAVE_STYLE_MANAGER __has_include(<KStyleManager>)
#if HAVE_STYLE_MANAGER
#include <KStyleManager>
#endif
#include <QApplication>
#include <QCommandLineParser>
#include <QPalette>
#include <QStyleFactory>
#include <QStyle>

#include "gui/mainwindow.h"

/* picmi-dark: the game window consists of a dark board and ordinary widgets
 * (menu bar, status bar, dialogs). On a desktop with a light colour scheme
 * those widgets would draw a light frame around the dark board, so in that case
 * the fork falls back to a bundled dark palette. On a desktop that already uses
 * a dark colour scheme nothing is touched and the system palette is kept.
 * All colours match the theme file (themes/picmi.svg).
 *
 * The palette is applied through a small guard: the platform theme of the
 * desktop may deliver its own palette after the application has started (the
 * KDE platform theme does), so every palette change is checked and a light
 * palette is replaced again. Applying a dark palette makes the check pass on
 * the next round, so the guard settles immediately.
 */
static QPalette darkPalette()
{
    QPalette p;
    const QColor window(0x1f, 0x23, 0x2d);
    const QColor base(0x17, 0x1a, 0x21);
    const QColor text(0xdf, 0xe6, 0xf5);
    const QColor disabled(0x6b, 0x73, 0x84);
    const QColor button(0x26, 0x2c, 0x39);
    const QColor accent(0x7b, 0x93, 0xdd);

    p.setColor(QPalette::Window, window);
    p.setColor(QPalette::WindowText, text);
    p.setColor(QPalette::Base, base);
    p.setColor(QPalette::AlternateBase, button);
    p.setColor(QPalette::Text, text);
    p.setColor(QPalette::PlaceholderText, disabled);
    p.setColor(QPalette::Button, button);
    p.setColor(QPalette::ButtonText, text);
    p.setColor(QPalette::BrightText, Qt::white);
    p.setColor(QPalette::Highlight, accent);
    p.setColor(QPalette::HighlightedText, QColor(0x12, 0x15, 0x1b));
    p.setColor(QPalette::ToolTipBase, button);
    p.setColor(QPalette::ToolTipText, text);
    p.setColor(QPalette::Link, QColor(0x8f, 0xb0, 0xff));
    p.setColor(QPalette::LinkVisited, QColor(0xb0, 0x9f, 0xff));

    p.setColor(QPalette::Disabled, QPalette::WindowText, disabled);
    p.setColor(QPalette::Disabled, QPalette::Text, disabled);
    p.setColor(QPalette::Disabled, QPalette::ButtonText, disabled);
    p.setColor(QPalette::Disabled, QPalette::Highlight, button);
    return p;
}

class DarkPaletteGuard : public QObject
{
public:
    using QObject::QObject;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        Q_UNUSED(watched);
        switch (event->type()) {
        case QEvent::ApplicationPaletteChange:
        case QEvent::StyleChange:
        case QEvent::ThemeChange:
            enforce();
            break;
        default:
            break;
        }
        return false;
    }

private:
    void enforce()
    {
        if (QApplication::palette().color(QPalette::Window).lightness() >= 128) {
            QApplication::setPalette(darkPalette());
        }
    }
};

static void applyDarkPaletteIfNeeded()
{
    /* A desktop with a dark colour scheme keeps its own palette. */
    if (QApplication::palette().color(QPalette::Window).lightness() < 128) {
        return;
    }
    QApplication::setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
    QApplication::setPalette(darkPalette());

    auto *guard = new DarkPaletteGuard(qApp);
    qApp->installEventFilter(guard);
}

int main(int argc, char *argv[])
{
#if HAVE_KICONTHEME
    KIconTheme::initTheme();
#endif
    QApplication app(argc, argv);
#if HAVE_STYLE_MANAGER
    KStyleManager::initStyle();
#else // !HAVE_STYLE_MANAGER
#if defined(Q_OS_MACOS) || defined(Q_OS_WIN)
    QApplication::setStyle(QStringLiteral("breeze"));
#endif // defined(Q_OS_MACOS) || defined(Q_OS_WIN)
#endif // HAVE_STYLE_MANAGER

    applyDarkPaletteIfNeeded();
    KLocalizedString::setApplicationDomain(QByteArrayLiteral("picmi"));

    /* picmi-dark: this is a fork of Picmi. The fork maintainer is listed first,
       upstream authorship is kept and credited, as the GPL requires. */
    KAboutData about(QStringLiteral("picmi"),
                      i18n("Picmi Dark"),
                      QStringLiteral(PICMI_VERSION_STRING),
                      i18n("Picmi Dark - a nonogram puzzle game with a dark theme, a fork of Picmi"),
                      KAboutLicense::GPL_V2,
                      i18n("(c) 2026 decodergit, (c) 2012 - 2015 The Picmi Authors"),
                      QString(),
                      QStringLiteral("https://github.com/decodergit/picmi-dark"));
    about.addAuthor(QStringLiteral("decodergit"), i18n("Dark theme and fork maintenance"), QStringLiteral("decodermail@gmail.com"));
    about.addAuthor(QStringLiteral("Jakob Gruber"), i18n("Original Picmi author"), QStringLiteral("jakob.gruber@gmail.com"));
    about.addCredit(i18n("The KDE Community"), i18n("Upstream Picmi"), QStringLiteral("https://invent.kde.org/games/picmi"));

    KAboutData::setApplicationData(about);
    QApplication::setWindowIcon(QIcon::fromTheme(QStringLiteral("picmi")));

    KCrash::initialize();

    QCommandLineParser parser;
    about.setupCommandLine(&parser);
    parser.process(app);
    about.processCommandLine(&parser);

    KDBusService service;

    MainWindow *w = new MainWindow;
    w->show();

    return app.exec();
}
