#ifndef SPECTRAL_PROCESSOR_H
#define SPECTRAL_PROCESSOR_H

#include <opencv2/opencv.hpp>
#include <vector>
#include <memory>
#include "Data/SpectralData.h"
#include "Data/MaterialDatabase.h"
#include "Calibration/CalibrationManager.h"

class SpectralProcessor {
public:
    SpectralProcessor();
    ~SpectralProcessor();

    bool initialize();

    // Main processing functions
    SpectralData extractSpectralData(const cv::Mat& image, OperationMode mode);
    MaterialIdentificationResult identifyMaterial(const SpectralData& spectrum);

    // Calibration
    bool calibrateWithXenonLamp(const cv::Mat& xenonImage);
    bool calibrateWithReference(const cv::Mat& referenceImage, const std::string& materialName);

    // Signal processing
    std::vector<double> smoothSpectrum(const std::vector<double>& spectrum, int windowSize = 5);
    std::vector<double> removeBaseline(const std::vector<double>& spectrum);
    std::vector<int> findPeaks(const std::vector<double>& spectrum, double threshold = 0.1);

private:
    std::unique_ptr<MaterialDatabase> database_;
    std::unique_ptr<CalibrationManager> calibration_;

    // Grating parameters (from design specification)
    static constexpr int GRATING_LINES_PER_MM = 1200;
    static constexpr double GRATING_SPACING_MM = 1.0 / GRATING_LINES_PER_MM;
    static constexpr double INCIDENT_ANGLE_DEG = 45.0;
    static constexpr double LASER_WAVELENGTH_NM = 532.0;

    // Image processing
    std::vector<int> extractSpectralLine(const cv::Mat& image);
    std::vector<double> pixelsToWavelengths(int numPixels);
    std::vector<double> wavelengthsToRamanShifts(const std::vector<double>& wavelengths);
    std::vector<double> wavelengthsToWavenumbers(const std::vector<double>& wavelengths);
    std::vector<double> normalizeIntensities(const std::vector<int>& rawIntensities);

    // Analysis algorithms
    double calculateCorrelation(const SpectralData& spectrum1, const SpectralData& spectrum2);
    double calculateConfidence(double correlation);
    std::vector<double> preprocessSpectrum(const std::vector<double>& spectrum);
};

#endif // SPECTRAL_PROCESSOR_H
