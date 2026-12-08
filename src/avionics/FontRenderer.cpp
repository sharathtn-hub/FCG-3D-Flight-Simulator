#include "avionics/FontRenderer.hpp"
#include <GL/gl.h>

namespace FlightSim {

void FontRenderer::drawText(float x, float y, const std::string& text, void* font) {
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(font, c);
    }
}

void FontRenderer::drawTextCentered(float x, float y, const std::string& text, void* font) {
    int width = getTextWidth(text, font);
    float centeredX = x - static_cast<float>(width) / 2.0f;
    drawText(centeredX, y, text, font);
}

int FontRenderer::getTextWidth(const std::string& text, void* font) {
    int totalWidth = 0;
    for (char c : text) {
        totalWidth += glutBitmapWidth(font, c);
    }
    return totalWidth;
}

} // namespace FlightSim
