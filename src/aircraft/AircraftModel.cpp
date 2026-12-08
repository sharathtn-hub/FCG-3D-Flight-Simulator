#include "aircraft/AircraftModel.hpp"
#include <GL/gl.h>
#include <cmath>

namespace FlightSim {
namespace {

void applyAircraftTransform(const FlightState& state) {
    glTranslatef(state.position.x, state.position.y, state.position.z);
    glRotatef(270.0f - state.yaw, 0.0f, 1.0f, 0.0f);
    glRotatef(state.pitch, 1.0f, 0.0f, 0.0f);
    glRotatef(-state.roll, 0.0f, 0.0f, 1.0f);
}

} // namespace

AircraftModel::AircraftModel() = default;

void AircraftModel::render(const FlightState& state) const {
    glPushMatrix();
    applyAircraftTransform(state);

    // Enable smooth shading and materials
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    // 3. Draw components
    drawFuselage();
    drawCanopy();
    drawWings();
    drawTailFin();
    drawElevators();
    drawEngineNozzle(state.throttle);

    glPopMatrix();
}

void AircraftModel::drawFuselage() const {
    // Airframe military grey colors
    const float cMain[3]  = { 0.58f, 0.62f, 0.66f }; // Top / side surfaces
    const float cDark[3]  = { 0.40f, 0.44f, 0.48f }; // Underbelly / accents
    const float cNose[3]  = { 0.22f, 0.24f, 0.26f }; // Radome black/charcoal

    // A. Nose Radome (Sharp aerodynamic cone from z = -5.8 to z = -3.8)
    glBegin(GL_TRIANGLES);
        // Top facet
        glColor3fv(cNose);
        glNormal3f(0.0f, 0.6f, -0.8f);
        glVertex3f(0.0f, 0.0f, -5.8f); // Apex
        glVertex3f(-0.55f, -0.1f, -3.8f);
        glVertex3f(0.55f, -0.1f, -3.8f);

        // Top-upper facet
        glNormal3f(0.0f, 0.8f, -0.6f);
        glVertex3f(0.0f, 0.0f, -5.8f);
        glVertex3f(0.55f, -0.1f, -3.8f);
        glVertex3f(0.0f, 0.45f, -3.8f);

        glVertex3f(0.0f, 0.0f, -5.8f);
        glVertex3f(0.0f, 0.45f, -3.8f);
        glVertex3f(-0.55f, -0.1f, -3.8f);

        // Bottom facet
        glColor3fv(cDark);
        glNormal3f(0.0f, -0.8f, -0.6f);
        glVertex3f(0.0f, 0.0f, -5.8f);
        glVertex3f(0.55f, -0.1f, -3.8f);
        glVertex3f(-0.55f, -0.1f, -3.8f);
    glEnd();

    // B. Forward Cockpit Fuselage (z = -3.8 to z = -0.5)
    glBegin(GL_QUADS);
        // Upper sides
        glColor3fv(cMain);
        glNormal3f(-0.8f, 0.4f, 0.0f);
        glVertex3f(-0.55f, -0.1f, -3.8f);
        glVertex3f(-0.75f, -0.2f, -0.5f);
        glVertex3f(-0.50f, 0.55f, -0.5f);
        glVertex3f(0.0f, 0.45f, -3.8f);

        glNormal3f(0.8f, 0.4f, 0.0f);
        glVertex3f(0.0f, 0.45f, -3.8f);
        glVertex3f(0.50f, 0.55f, -0.5f);
        glVertex3f(0.75f, -0.2f, -0.5f);
        glVertex3f(0.55f, -0.1f, -3.8f);

        // Belly
        glColor3fv(cDark);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(-0.55f, -0.1f, -3.8f);
        glVertex3f(0.55f, -0.1f, -3.8f);
        glVertex3f(0.75f, -0.2f, -0.5f);
        glVertex3f(-0.75f, -0.2f, -0.5f);
    glEnd();

    // C. Main Center Fuselage & Engine Nacelle (z = -0.5 to z = 3.6)
    glBegin(GL_QUADS);
        // Top spine
        glColor3fv(cMain);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(-0.50f, 0.55f, -0.5f);
        glVertex3f(-0.45f, 0.48f, 3.6f);
        glVertex3f(0.45f, 0.48f, 3.6f);
        glVertex3f(0.50f, 0.55f, -0.5f);

        // Port (Left) flank
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(-0.75f, -0.2f, -0.5f);
        glVertex3f(-0.65f, -0.2f, 3.6f);
        glVertex3f(-0.45f, 0.48f, 3.6f);
        glVertex3f(-0.50f, 0.55f, -0.5f);

        // Starboard (Right) flank
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(0.50f, 0.55f, -0.5f);
        glVertex3f(0.45f, 0.48f, 3.6f);
        glVertex3f(0.65f, -0.2f, 3.6f);
        glVertex3f(0.75f, -0.2f, -0.5f);

        // Belly / Ventral intake
        glColor3fv(cDark);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(-0.75f, -0.2f, -0.5f);
        glVertex3f(0.75f, -0.2f, -0.5f);
        glVertex3f(0.65f, -0.2f, 3.6f);
        glVertex3f(-0.65f, -0.2f, 3.6f);
    glEnd();

    // D. Aft Engine Taper (z = 3.6 to z = 5.2)
    glBegin(GL_QUADS);
        glColor3fv(cMain);
        glNormal3f(0.0f, 0.7f, 0.7f);
        glVertex3f(-0.45f, 0.48f, 3.6f);
        glVertex3f(-0.35f, 0.25f, 5.2f);
        glVertex3f(0.35f, 0.25f, 5.2f);
        glVertex3f(0.45f, 0.48f, 3.6f);

        glNormal3f(-0.8f, 0.0f, 0.6f);
        glVertex3f(-0.65f, -0.2f, 3.6f);
        glVertex3f(-0.40f, -0.15f, 5.2f);
        glVertex3f(-0.35f, 0.25f, 5.2f);
        glVertex3f(-0.45f, 0.48f, 3.6f);

        glNormal3f(0.8f, 0.0f, 0.6f);
        glVertex3f(0.45f, 0.48f, 3.6f);
        glVertex3f(0.35f, 0.25f, 5.2f);
        glVertex3f(0.40f, -0.15f, 5.2f);
        glVertex3f(0.65f, -0.2f, 3.6f);

        glColor3fv(cDark);
        glNormal3f(0.0f, -0.8f, 0.6f);
        glVertex3f(-0.65f, -0.2f, 3.6f);
        glVertex3f(0.65f, -0.2f, 3.6f);
        glVertex3f(0.40f, -0.15f, 5.2f);
        glVertex3f(-0.40f, -0.15f, 5.2f);
    glEnd();
}

void AircraftModel::drawCanopy() const {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Cyan tinted cockpit glass
    glColor4f(0.18f, 0.75f, 0.95f, 0.70f);

    glBegin(GL_TRIANGLES);
        // Front slope of canopy
        glNormal3f(0.0f, 0.75f, -0.66f);
        glVertex3f(0.0f, 0.85f, -1.8f);
        glVertex3f(-0.35f, 0.42f, -3.2f);
        glVertex3f(0.35f, 0.42f, -3.2f);
    glEnd();

    glBegin(GL_QUADS);
        // Left canopy face
        glNormal3f(-0.8f, 0.6f, 0.0f);
        glVertex3f(-0.35f, 0.42f, -3.2f);
        glVertex3f(-0.40f, 0.45f, -0.4f);
        glVertex3f(0.0f, 0.80f, -0.4f);
        glVertex3f(0.0f, 0.85f, -1.8f);

        // Right canopy face
        glNormal3f(0.8f, 0.6f, 0.0f);
        glVertex3f(0.0f, 0.85f, -1.8f);
        glVertex3f(0.0f, 0.80f, -0.4f);
        glVertex3f(0.40f, 0.45f, -0.4f);
        glVertex3f(0.35f, 0.42f, -3.2f);

        // Aft canopy slope
        glNormal3f(0.0f, 0.5f, 0.85f);
        glVertex3f(0.0f, 0.80f, -0.4f);
        glVertex3f(0.40f, 0.45f, -0.4f);
        glVertex3f(0.0f, 0.52f, 0.4f);
        glVertex3f(-0.40f, 0.45f, -0.4f);
    glEnd();
}

void AircraftModel::drawWings() const {
    const float cWingTop[3] = { 0.48f, 0.52f, 0.56f };
    const float cWingBot[3] = { 0.35f, 0.38f, 0.42f };
    const float cEdge[3]    = { 0.70f, 0.72f, 0.75f };

    // --- Starboard (Right) Wing ---
    // Root: (0.7, 0.0, -0.2) to (0.6, 0.0, 3.0)
    // Tip:  (4.8, 0.1, 2.2) to (4.6, 0.1, 2.8)
    glBegin(GL_QUADS);
        // Upper surface
        glColor3fv(cWingTop);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(0.70f, 0.05f, -0.2f);
        glVertex3f(4.80f, 0.10f, 2.2f);
        glVertex3f(4.60f, 0.10f, 2.8f);
        glVertex3f(0.60f, 0.05f, 3.0f);

        // Lower surface
        glColor3fv(cWingBot);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(0.60f, -0.05f, 3.0f);
        glVertex3f(4.60f, 0.00f, 2.8f);
        glVertex3f(4.80f, 0.00f, 2.2f);
        glVertex3f(0.70f, -0.05f, -0.2f);

        // Leading edge
        glColor3fv(cEdge);
        glNormal3f(0.5f, 0.0f, -0.85f);
        glVertex3f(0.70f, 0.05f, -0.2f);
        glVertex3f(0.70f, -0.05f, -0.2f);
        glVertex3f(4.80f, 0.00f, 2.2f);
        glVertex3f(4.80f, 0.10f, 2.2f);
    glEnd();

    // Right wingtip navigation light (Green)
    glColor3f(0.1f, 1.0f, 0.2f);
    glBegin(GL_QUADS);
        glVertex3f(4.75f, 0.02f, 2.25f);
        glVertex3f(4.85f, 0.02f, 2.30f);
        glVertex3f(4.85f, 0.08f, 2.70f);
        glVertex3f(4.75f, 0.08f, 2.75f);
    glEnd();

    // --- Port (Left) Wing ---
    // Root: (-0.7, 0.0, -0.2) to (-0.6, 0.0, 3.0)
    // Tip:  (-4.8, 0.1, 2.2) to (-4.6, 0.1, 2.8)
    glBegin(GL_QUADS);
        // Upper surface
        glColor3fv(cWingTop);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(-0.70f, 0.05f, -0.2f);
        glVertex3f(-0.60f, 0.05f, 3.0f);
        glVertex3f(-4.60f, 0.10f, 2.8f);
        glVertex3f(-4.80f, 0.10f, 2.2f);

        // Lower surface
        glColor3fv(cWingBot);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(-0.70f, -0.05f, -0.2f);
        glVertex3f(-4.80f, 0.00f, 2.2f);
        glVertex3f(-4.60f, 0.00f, 2.8f);
        glVertex3f(-0.60f, -0.05f, 3.0f);

        // Leading edge
        glColor3fv(cEdge);
        glNormal3f(-0.5f, 0.0f, -0.85f);
        glVertex3f(-0.70f, 0.05f, -0.2f);
        glVertex3f(-4.80f, 0.10f, 2.2f);
        glVertex3f(-4.80f, 0.00f, 2.2f);
        glVertex3f(-0.70f, -0.05f, -0.2f);
    glEnd();

    // Left wingtip navigation light (Red)
    glColor3f(1.0f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
        glVertex3f(-4.75f, 0.02f, 2.25f);
        glVertex3f(-4.75f, 0.08f, 2.75f);
        glVertex3f(-4.85f, 0.08f, 2.70f);
        glVertex3f(-4.85f, 0.02f, 2.30f);
    glEnd();
}

void AircraftModel::drawTailFin() const {
    const float cFin[3]   = { 0.45f, 0.49f, 0.54f };
    const float cTip[3]   = { 0.25f, 0.50f, 0.85f }; // Navy blue fin-tip accent

    // Swept vertical stabilizer fin (z = 2.4 to 5.0, rising to y = 2.4)
    glBegin(GL_QUADS);
        // Left side
        glColor3fv(cFin);
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(-0.06f, 0.45f, 2.4f);
        glVertex3f(-0.04f, 2.35f, 4.4f);
        glVertex3f(-0.04f, 2.25f, 4.9f);
        glVertex3f(-0.06f, 0.25f, 5.0f);

        // Right side
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(0.06f, 0.45f, 2.4f);
        glVertex3f(0.06f, 0.25f, 5.0f);
        glVertex3f(0.04f, 2.25f, 4.9f);
        glVertex3f(0.04f, 2.35f, 4.4f);

        // Leading edge
        glNormal3f(0.0f, 0.7f, -0.7f);
        glVertex3f(-0.06f, 0.45f, 2.4f);
        glVertex3f(0.06f, 0.45f, 2.4f);
        glVertex3f(0.04f, 2.35f, 4.4f);
        glVertex3f(-0.04f, 2.35f, 4.4f);

        // Fin-tip cap
        glColor3fv(cTip);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(-0.04f, 2.35f, 4.4f);
        glVertex3f(0.04f, 2.35f, 4.4f);
        glVertex3f(0.04f, 2.25f, 4.9f);
        glVertex3f(-0.04f, 2.25f, 4.9f);
    glEnd();
}

void AircraftModel::drawElevators() const {
    const float cElevator[3] = { 0.48f, 0.52f, 0.56f };

    // Horizontal tail stabilizers (left & right)
    glBegin(GL_QUADS);
        // Starboard (Right) elevator
        glColor3fv(cElevator);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(0.35f, 0.15f, 4.0f);
        glVertex3f(1.90f, 0.18f, 4.7f);
        glVertex3f(1.70f, 0.18f, 5.2f);
        glVertex3f(0.35f, 0.15f, 5.1f);

        // Port (Left) elevator
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(-0.35f, 0.15f, 4.0f);
        glVertex3f(-0.35f, 0.15f, 5.1f);
        glVertex3f(-1.70f, 0.18f, 5.2f);
        glVertex3f(-1.90f, 0.18f, 4.7f);
    glEnd();
}

void AircraftModel::drawEngineNozzle(float throttle) const {
    // Titanium metallic nozzle ring
    glColor3f(0.20f, 0.22f, 0.25f);

    float zNozzle = 5.2f;
    float rOuter = 0.38f;
    int segments = 12;

    glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(0.0f, 0.05f, zNozzle);
        for (int i = 0; i <= segments; ++i) {
            float angle = static_cast<float>(i) * (Math::TWO_PI / segments);
            glVertex3f(std::cos(angle) * rOuter, 0.05f + std::sin(angle) * rOuter, zNozzle);
        }
    glEnd();

    // Afterburner Thrust Plume / Exhaust Glow
    if (throttle > 0.15f) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE); // Additive glow
        glDisable(GL_LIGHTING);

        // Core flame scales with throttle
        float flameLength = 1.0f + throttle * 3.5f;
        float rInner = rOuter * (0.6f + throttle * 0.35f);

        glBegin(GL_TRIANGLE_FAN);
            // Hot orange-yellow apex
            glColor4f(1.0f, 0.85f, 0.2f, 0.9f);
            glVertex3f(0.0f, 0.05f, zNozzle + flameLength);

            // Translucent fiery ring at nozzle exit
            glColor4f(1.0f, 0.35f, 0.05f, 0.4f);
            for (int i = 0; i <= segments; ++i) {
                float angle = static_cast<float>(i) * (Math::TWO_PI / segments);
                glVertex3f(std::cos(angle) * rInner, 0.05f + std::sin(angle) * rInner, zNozzle);
            }
        glEnd();

        glEnable(GL_LIGHTING);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }
}

} // namespace FlightSim
