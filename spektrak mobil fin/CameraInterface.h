#ifndef CAMERA_INTERFACE_H
#define CAMERA_INTERFACE_H

#include <opencv2/opencv.hpp>
#include <functional>

enum class FocusMode {
    AUTO,
    MANUAL
};

enum class WhiteBalance {
    AUTO,
    MANUAL,
    DAYLIGHT,
    TUNGSTEN
};

struct CameraSettings {
    int exposure_time_ms = 100;
    int iso = 800;
    FocusMode focus_mode = FocusMode::MANUAL;
    WhiteBalance white_balance = WhiteBalance::MANUAL;
    double focus_distance = 0.1; // meters
    int white_balance_temp = 5500; // Kelvin
};

class CameraInterface {
public:
    CameraInterface();
    ~CameraInterface();

    bool initialize();
    void shutdown();

    bool captureImage();
    bool startPreview();
    void stopPreview();

    void applySettings(const CameraSettings& settings);
    CameraSettings getCurrentSettings() const { return currentSettings_; }

    // Callbacks
    void setImageCapturedCallback(std::function<void(const cv::Mat&)> callback);
    void setPreviewFrameCallback(std::function<void(const cv::Mat&)> callback);

private:
    cv::VideoCapture camera_;
    CameraSettings currentSettings_;
    bool initialized_;
    bool previewing_;

    std::function<void(const cv::Mat&)> imageCapturedCallback_;
    std::function<void(const cv::Mat&)> previewFrameCallback_;

    void applyCameraParameters();
};

#endif // CAMERA_INTERFACE_H
