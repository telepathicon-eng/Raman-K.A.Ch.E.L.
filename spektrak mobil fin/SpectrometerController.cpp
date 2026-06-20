#include "SpectrometerController.h"
#include <iostream>
#include <thread>

SpectrometerController::SpectrometerController()
    : currentMode_(OperationMode::RAMAN)
    , capturing_(false)
    , initialized_(false) {
}

SpectrometerController::~SpectrometerController() {
    shutdown();
}

bool SpectrometerController::initialize() {
    try {
        updateStatus("Initializing camera...");
        camera_ = std::make_unique<CameraInterface>();
        if (!camera_->initialize()) {
            updateStatus("Failed to initialize camera");
            return false;
        }

        updateStatus("Initializing laser controller...");
        laser_ = std::make_unique<LaserController>();
        if (!laser_->initialize()) {
            updateStatus("Failed to initialize laser controller");
            return false;
        }

        updateStatus("Initializing spectral processor...");
        processor_ = std::make_unique<SpectralProcessor>();
        if (!processor_->initialize()) {
            updateStatus("Failed to initialize spectral processor");
            return false;
        }

        // Set up camera callback
        camera_->setImageCapturedCallback(
            [this](const cv::Mat& image) { onImageCaptured(image); }
        );

        initialized_ = true;
        updateStatus("System initialized successfully");
        return true;

    } catch (const std::exception& e) {
        updateStatus("Initialization error: " + std::string(e.what()));
        return false;
    }
}

void SpectrometerController::setOperationMode(OperationMode mode) {
    currentMode_ = mode;

    switch (mode) {
        case OperationMode::RAMAN:
            laser_->enableLaser(532.0); // 532nm Nd:YAG
            updateStatus("Raman mode - Laser active (532nm)");
            break;

        case OperationMode::ABSORPTION:
            laser_->disableLaser();
            updateStatus("Absorption mode - Flash ready");
            break;
    }
}

bool SpectrometerController::captureSpectrum() {
    if (!initialized_ || capturing_) {
        return false;
    }

    capturing_ = true;
    updateStatus("Capturing spectrum...");

    // Configure camera for spectroscopy
    CameraSettings settings;
    settings.exposure_time_ms = 100;
    settings.iso = 1600;
    settings.focus_mode = FocusMode::MANUAL;
    settings.white_balance = WhiteBalance::MANUAL;

    camera_->applySettings(settings);

    // Capture image
    return camera_->captureImage();
}

void SpectrometerController::onImageCaptured(const cv::Mat& image) {
    try {
        updateStatus("Processing spectral image...");

        // Process the captured image to extract spectral data
        currentSpectrum_ = processor_->extractSpectralData(image, currentMode_);

        // Add to history
        spectrumHistory_.push_back(currentSpectrum_);

        // Keep only last 10 spectra
        if (spectrumHistory_.size() > 10) {
            spectrumHistory_.erase(spectrumHistory_.begin());
        }

        capturing_ = false;
        updateStatus("Spectrum captured successfully");

        // Notify callback
        if (spectrumCallback_) {
            spectrumCallback_(currentSpectrum_);
        }

    } catch (const std::exception& e) {
        capturing_ = false;
        updateStatus("Error processing spectrum: " + std::string(e.what()));
    }
}

MaterialIdentificationResult SpectrometerController::analyzeSpectrum(const SpectralData& spectrum) {
    updateStatus("Analyzing spectrum...");

    auto result = processor_->identifyMaterial(spectrum);

    updateStatus("Analysis complete");

    if (analysisCallback_) {
        analysisCallback_(result);
    }

    return result;
}

void SpectrometerController::updateStatus(const std::string& status) {
    std::cout << "[Status] " << status << std::endl;
    if (statusCallback_) {
        statusCallback_(status);
    }
}
