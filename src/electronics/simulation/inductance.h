/***************************************************************************
 *   Copyright (C) 2005 by David Saxton                                    *
 *   david@bluehaze.org                                                    *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 ***************************************************************************/

#ifndef INDUCTANCE_H
#define INDUCTANCE_H

#include "reactive.h"

/**

@author David Saxton
*/
class Inductance : public Reactive
{
public:
    enum Method {
        m_euler, // Backward Euler
        m_trap   // Trapezoidal
    };
    Inductance(double inductance, double delta, Method method=m_euler);
    ~Inductance() override;

    Type type() const override
    {
        return Element_Inductance;
    }

    /**
     * Set the stepping use for numerical integration of inductance, and the
     * interval between successive updates.
     */
    void setMethod(Method m);
    Method method() const
    {
        return m_method;
    }
    void time_step() override;
    void add_initial_dc() override;
    void setInductance(double i);
    double inductance() const
    {
        return m_inductance;
    }
    double voltage() const
    {
        return b_status ? p_cnode[0]->v - p_cnode[1]->v: 0.;
    }
    double current() const
    {
        return p_cbranch[0]->i + m_initial_current;
    }
    /**
     * Set magnetic flux on the inductor. This is used to determine the initial current.
     */
    void setFlux(double flux)
    {
        m_flux = flux;
    }
    double flux() const
    {
        return m_flux;
    }
protected:
    void updateCurrents() override;

private:
    double m_inductance; // Inductance
    double m_flux = 0.; // Magnetic flux stored in the inductor
    Method m_method;     // Method of integration

    double m_r = 0.; // Series resistance component
    double v_eq_old = 0.; // Series voltage component
    double m_v_old = 0.; // Voltage from previous iteration
    double m_initial_current = 0.; // Initial current based on the flux at t=0
};

#endif
