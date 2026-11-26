/***************************************************************************
 *   Copyright (C) 2003 by David Saxton                                    *
 *   david@bluehaze.org                                                    *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 ***************************************************************************/

#include "capacitor.h"
#include "capacitance.h"
#include "ecnode.h"
#include "libraryitem.h"

#include <KLocalizedString>
#include <QPainter>

Item *Capacitor::construct(ItemDocument *itemDocument, bool newItem, const char *id)
{
    return new Capacitor(static_cast<ICNDocument *>(itemDocument), newItem, id);
}

LibraryItem *Capacitor::libraryItem()
{
    return new LibraryItem(QStringList(QString("ec/capacitor")), i18n("Capacitor"), i18n("Passive"), "capacitor.png", LibraryItem::lit_component, Capacitor::construct);
}

Capacitor::Capacitor(ICNDocument *icnDocument, bool newItem, const char *id)
    : Component(icnDocument, newItem, id ? id : "capacitor")
{
    m_name = i18n("Capacitor");
    setSize(-8, -8, 16, 16);

    init1PinLeft();
    init1PinRight();

    m_capacitance = createCapacitance(m_pNNode[0], m_pPNode[0], 0.001);

    createProperty("Capacitance", Variant::Type::Double);
    property("Capacitance")->setCaption(i18n("Capacitance"));
    property("Capacitance")->setUnit("F");
    property("Capacitance")->setMinValue(1e-12);
    property("Capacitance")->setMaxValue(1e12);
    property("Capacitance")->setValue(1e-3);

    createProperty("method", Variant::Type::Select);
    property("method")->setCaption(i18n("Method"));
    QStringMap allowed;
    allowed["euler"] = i18n("Euler");
    allowed["trap"] = i18n("Trapezoidal");
    property("method")->setAllowed(allowed);
    property("method")->setValue("euler");

    addDisplayText("capacitance", QRect(-8, -24, 16, 16), "", false);
}

Capacitor::~Capacitor()
{
}

QString Capacitor::canvasTooltip() const
{
    if (!m_capacitance)
        return QStringLiteral("");
    const double C = m_capacitance->capacitance();
    const double V = std::abs(m_capacitance->voltage());
    const double I = std::abs(m_capacitance->current());
    const double P = I * V;
    const double Q = V * C;
    return QStringLiteral("%1\nC: %2\nI: %3\nV: %4\nP: %5\nQ: %6").arg(
        name(),
        formatUnit(C, QStringLiteral("F")),
        formatUnit(I, QStringLiteral("A")),
        formatUnit(V, QStringLiteral("V")),
        formatUnit(P, QStringLiteral("W")),
        formatUnit(Q, QStringLiteral("C"))
    );
}

void Capacitor::dataChanged()
{
    double capacitance = dataDouble("Capacitance");
    const QString method = dataString("method");

    QString display = QString::number(capacitance / getMultiplier(capacitance), 'g', 3) + getNumberMag(capacitance) + "F";
    setDisplayText("capacitance", display);
    m_capacitance->setCapacitance(capacitance);

    if (method == QLatin1String("euler")) {
        m_capacitance->setMethod(Capacitance::m_euler);
    } else if (method == QLatin1String("trap")) {
        m_capacitance->setMethod(Capacitance::m_trap);
    }
}

void Capacitor::drawShape(QPainter &p)
{
    initPainter(p);

    int _y = int(y()) - 8;
    int _x = int(x()) - 8;

    QPen pen;
    pen.setWidth(1);
    pen.setColor(p.pen().color());
    p.setPen(pen);
    p.drawRect(_x, _y, 5, 16);
    p.drawRect(_x + 11, _y, 5, 16);

    deinitPainter(p);
}
