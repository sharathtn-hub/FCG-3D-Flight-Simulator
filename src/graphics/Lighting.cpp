#include "graphics/Lighting.hpp"

namespace FlightSim {

void Lighting::init() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    // Track glColor3f calls for ambient and diffuse reflection
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    // Smooth Gouraud shading
    glShadeModel(GL_SMOOTH);

    // Normalize normal vectors automatically
    glEnable(GL_NORMALIZE);
}

void Lighting::apply() const {
    // Directional sunlight position (w = 0.0 specifies directional light)
    GLfloat sunDirection[4] = { 0.45f, 0.75f, 0.40f, 0.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, sunDirection);

    // Warm natural sunlight for diffuse illumination
    GLfloat sunDiffuse[4] = { 1.0f, 0.96f, 0.88f, 1.0f };
    glLightfv(GL_LIGHT0, GL_DIFFUSE, sunDiffuse);

    // Ambient skylight fill so shaded mountain valleys remain readable
    GLfloat ambientFill[4] = { 0.32f, 0.36f, 0.45f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambientFill);

    // Subtle specular reflectance
    GLfloat specular[4] = { 0.25f, 0.25f, 0.25f, 1.0f };
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
}

} // namespace FlightSim
