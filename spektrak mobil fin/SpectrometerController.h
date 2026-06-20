#ifndef SPECTROMETER_CONTROLLER_H
#define SPECTROMETER_CONTROLLER_H

#include <vector>
#include <memory>
#include <functional>
#include "Camera/CameraInterface.h"
#include "Laser/LaserController.h"
#include "Processing/SpectralProcessor.h"
#include "Data/SpectralData.h"

enum class OperationMode {
    RAMAN,
    ABSORPTION
};

class SpectrometerController {
public:
    SpectrometerController();
    ~SpectrometerController();

    bool initialize();
    void shutdown();

    // Operation modes
    void setOperationMode(OperationMode mode);
    OperationMode getOperationMode() const { return currentMode_; }

    // Spectrum capture
    bool captureSpectrum();
    bool isCapturing() const { return capturing_; }

    // Analysis
    MaterialIdentificationResult analyzeSpectrum(const SpectralData& spectrum);

    // Calibration
    bool performCalibration(CalibrationType type);
    bool isCalibrated() const;

    // Data access
    const SpectralData& getCurrentSpectrum() const { return currentSpectrum_; }
    std::vector<SpectralData> getSpectrumHistory() const { return spectrumHistory_; }

    // Callbacks
    void setSpectrumCapturedCallback(std::function<void(const SpectralData&)> callback);
    void setAnalysisCompleteCallback(std::function<void(const MaterialIdentificationResult&)> callback);
    void setStatusCallback(std::function<void(const std::string&)> callback);

private:
    std::unique_ptr<CameraInterface> camera_;
    std::unique_ptr<LaserController> laser_;
    std::unique_ptr<SpectralProcessor> processor_;

    OperationMode currentMode_;
    bool capturing_;
    bool initialized_;

    SpectralData currentSpectrum_;
    std::vector<SpectralData> spectrumHistory_;

    // Callbacks
    std::function<void(const SpectralData&)> spectrumCallback_;
    std::function<void(const MaterialIdentificationResult&)> analysisCallback_;
    std::function<void(const std::string&)> statusCallback_;

    void onImageCaptured(const cv::Mat& image);
    void updateStatus(const std::string& status);
};

#endif // SPECTROMETER_CONTROLLER_H
