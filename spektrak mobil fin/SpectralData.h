#ifndef SPECTRAL_DATA_H
#define SPECTRAL_DATA_H

#include <vector>
#include <string>
#include <chrono>

enum class OperationMode {
    RAMAN,
    ABSORPTION
};

class SpectralData {
public:
    SpectralData() = default;
    SpectralData(const std::vector<double>& xAxis,
                 const std::vector<double>& intensities,
                 OperationMode mode);

    // Getters
    const std::vector<double>& getXAxis() const { return xAxis_; }
    const std::vector<double>& getIntensities() const { return intensities_; }
    OperationMode getMode() const { return mode_; }
    std::chrono::system_clock::time_point getTimestamp() const { return timestamp_; }

    // Utility functions
    size_t size() const { return intensities_.size(); }
    bool empty() const { return intensities_.empty(); }

    // Data manipulation
    void normalize();
    void smooth(int windowSize = 5);
    SpectralData getSubrange(double minX, double maxX) const;

    // File I/O
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);

private:
    std::vector<double> xAxis_;        // Wavenumbers or Raman shifts
    std::vector<double> intensities_;  // Normalized intensities
    OperationMode mode_;
    std::chrono::system_clock::time_point timestamp_;
};

class MaterialMatch {
public:
    MaterialMatch(const std::string& name, double correlation, double confidence)
        : materialName_(name), correlation_(correlation), confidence_(confidence) {}

    const std::string& getMaterialName() const { return materialName_; }
    double getCorrelation() const { return correlation_; }
    double getConfidence() const { return confidence_; }

private:
    std::string materialName_;
    double correlation_;
    double confidence_;
};

class MaterialIdentificationResult {
public:
    MaterialIdentificationResult(const std::vector<MaterialMatch>& matches)
        : matches_(matches) {}

    const std::vector<MaterialMatch>& getMatches() const { return matches_; }
    bool hasMatches() const { return !matches_.empty(); }
    const MaterialMatch& getBestMatch() const { return matches_[0]; }

private:
    std::vector<MaterialMatch> matches_;
};

#endif // SPECTRAL_DATA_H
