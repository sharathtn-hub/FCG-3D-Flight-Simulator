#pragma once

#include "aircraft/FlightState.hpp"

namespace FlightSim {

/**
 * @brief AttitudeIndicator - Primary Flight Display (PFD) 2D Artificial Horizon.
 * Renders sky/ground hemispherical ball, roll bank scale, pitch ladder with
 * degree rungs, and fixed central aircraft boresight reticle.
 */
class AttitudeIndicator {
public:
    AttitudeIndicator();

    // Renders the complete artificial horizon instrument
    void render(const FlightState& state, float centerX, float centerY, float radius, int screenHeight);

private:
    void drawHorizonBall(float pitch, float roll, float radius) const;
    void drawPitchLadder(float pitch, float radius) const;
    void drawBankScale(float roll, float radius) const;
    void drawAircraftSymbol(float radius) const;
    void drawBezelRing(float radius) const;
};

} // namespace FlightSim
