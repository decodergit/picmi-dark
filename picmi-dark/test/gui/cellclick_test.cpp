/*
    SPDX-FileCopyrightText: 2025 The Picmi Dark Authors

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "cellclick_test.h"

#include <QGraphicsItem>
#include <QTest>
#include <algorithm>

#include "graphicsitems/cellitem.h"
#include "scene.h"
#include "view.h"
#include "picmi.h"

QTEST_MAIN(CellClickTest)

void CellClickTest::init()
{
    m_game = QSharedPointer<Picmi>(new Picmi());
    m_view = new View;
    m_scene = m_view->createScene(m_game);
    m_view->resize(900, 700);
    m_view->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_view));

    collectGrid();
    QCOMPARE(m_xs.size(), m_game->width());
    QCOMPARE(m_ys.size(), m_game->height());
}

void CellClickTest::cleanup()
{
    delete m_view;
    m_view = nullptr;
    m_scene.clear();
    m_game.clear();
}

void CellClickTest::collectGrid()
{
    m_xs.clear();
    m_ys.clear();

    for (QGraphicsItem *item : m_scene->items()) {
        if (!dynamic_cast<GameCellItem *>(item)) {
            continue;
        }
        const QPointF center = item->sceneBoundingRect().center();
        if (!m_xs.contains(center.x())) {
            m_xs << center.x();
        }
        if (!m_ys.contains(center.y())) {
            m_ys << center.y();
        }
    }

    std::sort(m_xs.begin(), m_xs.end());
    std::sort(m_ys.begin(), m_ys.end());
}

QPoint CellClickTest::cellPosition(int x, int y)
{
    return m_view->mapFromScene(QPointF(m_xs.at(x), m_ys.at(y)));
}

void CellClickTest::testClickOnHighlightedRow()
{
    /* On start the highlight marks row 0 and column 0: the row was the case
       that used to swallow every press. */
    const int columns = qMin(12, m_game->width());
    for (int x = 0; x < columns; x++) {
        const QPoint pos = cellPosition(x, 0);
        QTest::mouseClick(m_view->viewport(), Qt::LeftButton, Qt::NoModifier, pos);
        QCOMPARE(int(m_game->stateAt(x, 0)), int(Board::Box));
    }
}

void CellClickTest::testClickOnHighlightedColumn()
{
    const int rows = qMin(6, m_game->height());
    for (int y = 0; y < rows; y++) {
        const QPoint pos = cellPosition(0, y);
        QTest::mouseClick(m_view->viewport(), Qt::LeftButton, Qt::NoModifier, pos);
        QCOMPARE(int(m_game->stateAt(0, y)), int(Board::Box));
    }
}

void CellClickTest::testClickTouchesSingleCell()
{
    QVector<int> before;
    for (int y = 0; y < m_game->height(); y++) {
        for (int x = 0; x < m_game->width(); x++) {
            before << int(m_game->stateAt(x, y));
        }
    }

    const int x = m_game->width() - 1;
    const int y = m_game->height() - 1;
    QTest::mouseClick(m_view->viewport(), Qt::LeftButton, Qt::NoModifier, cellPosition(x, y));

    int changed = 0;
    for (int cy = 0; cy < m_game->height(); cy++) {
        for (int cx = 0; cx < m_game->width(); cx++) {
            if (before[cy * m_game->width() + cx] != int(m_game->stateAt(cx, cy))) {
                changed++;
                QCOMPARE(cx, x);
                QCOMPARE(cy, y);
            }
        }
    }
    QCOMPARE(changed, 1);
}

void CellClickTest::testClickAfterPressInSameRow()
{
    /* After a press the highlight moves to the pressed cell, so the next click
       in the same row is again a click on a highlighted cell. */
    const int y = m_game->height() / 2;
    const int firstX = m_game->width() - 4;

    QTest::mouseClick(m_view->viewport(), Qt::LeftButton, Qt::NoModifier, cellPosition(firstX, y));
    QCOMPARE(int(m_game->stateAt(firstX, y)), int(Board::Box));

    for (int x = firstX + 1; x < qMin(firstX + 4, m_game->width()); x++) {
        QTest::mouseClick(m_view->viewport(), Qt::LeftButton, Qt::NoModifier, cellPosition(x, y));
        QCOMPARE(int(m_game->stateAt(x, y)), int(Board::Box));
    }
}

#include "moc_cellclick_test.cpp"
