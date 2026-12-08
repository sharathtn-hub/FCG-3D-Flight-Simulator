#pragma once

#include <string>
#include <GL/freeglut.h>

namespace FlightSim {

class FontRenderer {
public:
    static void drawText(float x, float y, const std::string& text, void* font = GLUT_BITMAP_HELVETICA_12);
    static void drawTextCentered(float x, float y, const std::string& text, void* font = GLUT_BITMAP_HELVETICA_12);
    static int getTextWidth(const std::string& text, void* font = GLUT_BITMAP_HELVETICA_12);
};

} // namespace FlightSim
