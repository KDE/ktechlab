/***************************************************************************
 *   Copyright (C) 2003-2004 by David Saxton                               *
 *   david@bluehaze.org                                                    *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 ***************************************************************************/

#ifndef CAPACITANCE_H
#define CAPACITANCE_H

#include "reactive.h"

/**
@author David Saxton
@short Capacitance
*/
class Capacitance : public Reactive
{
public:
    enum Method {
        m_euler, // Backward Euler
        m_trap   // Trapezoidal
    };
    Capacitance(const double capacitance, const double delta, Method method = m_euler);
    ~Capacitance() override;

    Type type() const override
    {
        return Element_Capacitance;
    }
    /**
     * Set the stepping use for numerical integration of capacitance,
     * and the interval between successive updates
     */
    void setMethod(Method m);
    Method method() const
    {
        return m_method;
    }
    void time_step() override;
    void add_initial_dc() override;
    void setCapacitance(const double c);
    double capacitance() const
    {
        return m_cap;
    }
    double voltage() const
    {
        return p_cnode[1]->v - p_cnode[0]->v + m_initial_voltage;
    }
    double current() const
    {
        return m_cnodeI[1];
    }
    /**
     * Set electrical charge on the capacitor. This is used to determine the initial voltage.
     */
    void setCharge(const double q)
    {
        m_charge = q;
    }
    double charge() const
    {
        return m_charge;
    }

protected:
    void updateCurrents() override;

private:
    double m_cap;    // Capacitance
    double m_charge = 0.; // Electrical charge stored in the capacitor
    Method m_method; // Method of integration

    double m_g = 0.; // Conductance component of capacitor model
    double i_eq_old = 0.; // Current source component of capacitor model
    double m_i_old = 0.; // Current from previous time_step iteration
    double m_initial_voltage = 0.; // Initial voltage based on the charge at t=0

};

#endif
