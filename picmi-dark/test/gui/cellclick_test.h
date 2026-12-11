/*
    SPDX-FileCopyrightText: 2025 The Picmi Dark Authors

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef CELLCLICK_TEST_H
#define CELLCLICK_TEST_H

#include <QObject>
#include <QSharedPointer>
#include <QVector>

class Scene;
class View;
class Picmi;

class CellClickTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    /* Runs before every test function: each test starts from a fresh board,
       whose highlight marks row 0 and column 0. */
    void init();
    void cleanup();

    /* The cursor highlight sits above the cells in this fork. A decoration that
       accepts mouse buttons steals the press meant for the cell below it, so a
       click on a highlighted cell used to be lost. */
    void testClickOnHighlightedRow();
    void testClickOnHighlightedColumn();
    void testClickTouchesSingleCell();
    void testClickAfterPressInSameRow();

private:
    QPoint cellPosition(int x, int y);
    void collectGrid();

private:
    QSharedPointer<Picmi> m_game;
    View *m_view = nullptr;
    QSharedPointer<Scene> m_scene;
    QVector<qreal> m_xs;
    QVector<qreal> m_ys;
};

#endif // CELLCLICK_TEST_H
