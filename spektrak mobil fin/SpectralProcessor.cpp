#include "SpectralProcessor.h"
#include <algorithm>
#include <numeric>
#include <cmath>
#include <iostream>

SpectralProcessor::SpectralProcessor() {
}

SpectralProcessor::~SpectralProcessor() {
}

bool SpectralProcessor::initialize() {
    try {
        database_ = std::make_unique<MaterialDatabase>();
        if (!database_->loadDatabase()) {
            std::cerr << "Failed to load material database" << std::endl;
            return false;
        }

        calibration_ = std::make_unique<CalibrationManager>();
        if (!calibration_->loadCalibration()) {
            std::cout << "No calibration found, using default parameters" << std::endl;
        }

        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error initializing spectral processor: " << e.what() << std::endl;
        return false;
    }
}

SpectralData SpectralProcessor::extractSpectralData(const cv::Mat& image, OperationMode mode) {
    // Extract the central horizontal line from the grating image
    std::vector<int> pixelIntensities = extractSpectralLine(image);

    // Convert pixel positions to wavelengths using calibration
    std::vector<double> wavelengths = pixelsToWavelengths(pixelIntensities.size());

    // Convert to appropriate units based on mode
    std::vector<double> xAxis;
    if (mode == OperationMode::RAMAN) {
        xAxis = wavelengthsToRamanShifts(wavelengths);
    } else {
        xAxis = wavelengthsToWavenumbers(wavelengths);
    }

    // Normalize intensities
    std::vector<double> normalizedIntensities = normalizeIntensities(pixelIntensities);

    // Apply preprocessing
    normalizedIntensities = preprocessSpectrum(normalizedIntensities);

    return SpectralData(xAxis, normalizedIntensities, mode);
}

std::vector<int> SpectralProcessor::extractSpectralLine(const cv::Mat& image) {
    int width = image.cols;
    int height = image.rows;
    int centerY = height / 2;

    std::vector<int> intensities(width);

    for (int x = 0; x < width; x++) {
        cv::Vec3b pixel = image.at<cv::Vec3b>(centerY, x);

        // Extract BGR components (OpenCV uses BGR)
        int blue = pixel[0];
        int green = pixel[1];
        int red = pixel[2];

        // Weighted combination optimized for 532nm laser
        // Higher weight for green channel
        intensities[x] = static_cast<int>(0.1 * blue + 0.8 * green + 0.1 * red);
    }

    return intensities;
}

std::vector<double> SpectralProcessor::pixelsToWavelengths(int numPixels) {
    std::vector<double> wavelengths(numPixels);

    for (int i = 0; i < numPixels; i++) {
        // Use calibration data if available, otherwise use theoretical calculation
        if (calibration_->isCalibrated()) {
            wavelengths[i] = calibration_->pixelToWavelength(i);
        } else {
            // Theoretical calculation based on grating equation
            // This is a simplified linear approximation
            double pixelAngle = (i - numPixels/2.0) * (40.0 / numPixels) * M_PI / 180.0; // 40° FOV
            double diffractionAngle = INCIDENT_ANGLE_DEG * M_PI / 180.0 + pixelAngle;

            // Grating equation: d(sin(α) - sin(β)) = mλ
            double wavelength = GRATING_SPACING_MM * 1e6 *
                (sin(INCIDENT_ANGLE_DEG * M_PI / 180.0) - sin(diffractionAngle));

            wavelengths[i] = std::max(200.0, std::min(1000.0, wavelength)); // Clamp to reasonable range
        }
    }

    return wavelengths;
}

std::vector<double> SpectralProcessor::wavelengthsToRamanShifts(const std::vector<double>& wavelengths) {
    std::vector<double> ramanShifts(wavelengths.size());

    for (size_t i = 0; i < wavelengths.size(); i++) {
        // Raman shift = (1/λ₀ - 1/λ) × 10^7 cm^-1
        ramanShifts[i] = (1.0/LASER_WAVELENGTH_NM - 1.0/wavelengths[i]) * 1e7;
    }

    return ramanShifts;
}

std::vector<double> SpectralProcessor::wavelengthsToWavenumbers(const std::vector<double>& wavelengths) {
    std::vector<double> wavenumbers(wavelengths.size());

    for (size_t i = 0; i < wavelengths.size(); i++) {
        // Convert wavelength (nm) to wavenumber (cm^-1)
        wavenumbers[i] = 1e7 / wavelengths[i];
    }

    return wavenumbers;
}

std::vector<double> SpectralProcessor::normalizeIntensities(const std::vector<int>& rawIntensities) {
    // Find max intensity for normalization
    int maxIntensity = *std::max_element(rawIntensities.begin(), rawIntensities.end());

    if (maxIntensity == 0) {
        return std::vector<double>(rawIntensities.size(), 0.0);
    }

    std::vector<double> normalized(rawIntensities.size());
    for (size_t i = 0; i < rawIntensities.size(); i++) {
        normalized[i] = static_cast<double>(rawIntensities[i]) / maxIntensity;
    }

    return normalized;
}

std::vector<double> SpectralProcessor::preprocessSpectrum(const std::vector<double>& spectrum) {
    // Apply smoothing
    auto smoothed = smoothSpectrum(spectrum, 5);

    // Remove baseline
    auto baselineRemoved = removeBaseline(smoothed);

    return baselineRemoved;
}

std::vector<double> SpectralProcessor::smoothSpectrum(const std::vector<double>& spectrum, int windowSize) {
    std::vector<double> smoothed(spectrum.size());
    int halfWindow = windowSize / 2;

    for (size_t i = 0; i < spectrum.size(); i++) {
        double sum = 0.0;
        int count = 0;

        for (int j = -halfWindow; j <= halfWindow; j++) {
            int idx = static_cast<int>(i) + j;
            if (idx >= 0 && idx < static_cast<int>(spectrum.size())) {
                sum += spectrum[idx];
                count++;
            }
        }

        smoothed[i] = sum / count;
    }

    return smoothed;
}

std::vector<double> SpectralProcessor::removeBaseline(const std::vector<double>& spectrum) {
    // Simple linear baseline removal
    // Find minimum values at start and end
    int edgePoints = std::min(10, static_cast<int>(spectrum.size()) / 10);

    double startBaseline = 0.0;
    double endBaseline = 0.0;

    for (int i = 0; i < edgePoints; i++) {
        startBaseline += spectrum[i];
        endBaseline += spectrum[spectrum.size() - 1 - i];
    }

    startBaseline /= edgePoints;
    endBaseline /= edgePoints;

    std::vector<double> corrected(spectrum.size());
    for (size_t i = 0; i < spectrum.size(); i++) {
        double t = static_cast<double>(i) / (spectrum.size() - 1);
        double baseline = startBaseline + t * (endBaseline - startBaseline);
        corrected[i] = spectrum[i] - baseline;
    }

    return corrected;
}

MaterialIdentificationResult SpectralProcessor::identifyMaterial(const SpectralData& spectrum) {
    std::vector<MaterialMatch> matches;

    // Get reference spectra from database
    auto references = database_->getAllReferences();

    for (const auto& reference : references) {
        double correlation = calculateCorrelation(spectrum, reference);

        if (correlation > 0.7) { // Threshold for positive identification
            double confidence = calculateConfidence(correlation);
            matches.emplace_back(reference.getMaterialName(), correlation, confidence);
        }
    }

    // Sort matches by correlation (highest first)
    std::sort(matches.begin(), matches.end(),
        [](const MaterialMatch& a, const MaterialMatch& b) {
            return a.getCorrelation() > b.getCorrelation();
        });

    return MaterialIdentificationResult(matches);
}

double SpectralProcessor::calculateCorrelation(const SpectralData& spectrum1, const SpectralData& spectrum2) {
    const auto& intensities1 = spectrum1.getIntensities();
    const auto& intensities2 = spectrum2.getIntensities();

    size_t minSize = std::min(intensities1.size(), intensities2.size());

    // Calculate means
    double mean1 = std::accumulate(intensities1.begin(), intensities1.begin() + minSize, 0.0) / minSize;
    double mean2 = std::accumulate(intensities2.begin(), intensities2.begin() + minSize, 0.0) / minSize;

    // Calculate correlation coefficient
    double numerator = 0.0;
    double sum1Sq = 0.0;
    double sum2Sq = 0.0;

    for (size_t i = 0; i < minSize; i++) {
        double diff1 = intensities1[i] - mean1;
        double diff2 = intensities2[i] - mean2;

        numerator += diff1 * diff2;
        sum1Sq += diff1 * diff1;
        sum2Sq += diff2 * diff2;
    }

    double denominator = sqrt(sum1Sq * sum2Sq);

    if (denominator == 0.0) {
        return 0.0;
    }

    return numerator / denominator;
}
