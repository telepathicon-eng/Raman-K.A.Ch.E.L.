#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include "SpectrometerController.h"
#include "GUI/SpectrometerGUI.h"

int main(int argc, char* argv[]) {
    try {
        // Initialize the spectrometer system
        auto spectrometer = std::make_unique<SpectrometerController>();

        // Initialize GUI (using Qt or similar framework)
        SpectrometerGUI gui(spectrometer.get());

        std::cout << "Smart Raman Spectrometer v1.0" << std::endl;
        std::cout << "Initializing system..." << std::endl;

        if (!spectrometer->initialize()) {
            std::cerr << "Failed to initialize spectrometer" << std::endl;
            return -1;
        }

        std::cout << "System ready. Starting GUI..." << std::endl;

        // Start the GUI event loop
        return gui.run(argc, argv);

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }
}
