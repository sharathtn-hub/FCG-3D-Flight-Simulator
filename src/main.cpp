#include "core/App.hpp"
#include "core/Config.hpp"
#include <iostream>

int main(int argc, char** argv) {
    std::cout << "============================================================" << std::endl;
    std::cout << "  3D Flight Cockpit & Radar Navigation Display - Phase 7 | "
              << FlightSim::Config::PROJECT_VERSION << "   " << std::endl;
    std::cout << "============================================================" << std::endl;

    FlightSim::App& app = FlightSim::App::getInstance();

    if (app.init(&argc, argv) != 0) {
        std::cerr << "[FATAL] Application initialization failed." << std::endl;
        return 1;
    }

    app.run();

    return 0;
}
