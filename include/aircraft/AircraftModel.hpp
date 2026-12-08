#pragma once

#include "aircraft/FlightState.hpp"

namespace FlightSim {

/**
 * @brief AircraftModel - Procedural 3D low-poly supersonic jet aircraft.
 * Constructed from pure OpenGL geometric primitives (fuselage, swept wings,
 * cockpit canopy, vertical/horizontal stabilizers, and dynamic afterburner exhaust).
 */
class AircraftModel {
public:
    AircraftModel();

    // Renders the aircraft oriented and positioned by flightState in world space
    void render(const FlightState& state) const;

private:
    // Local component drawing routines (centered at local origin)
    void drawFuselage() const;
    void drawCanopy() const;
    void drawWings() const;
    void drawTailFin() const;
    void drawElevators() const;
    void drawEngineNozzle(float throttle) const;
};

} // namespace FlightSim
