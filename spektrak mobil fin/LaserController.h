#ifndef LASER_CONTROLLER_H
#define LASER_CONTROLLER_H

#include <string>
#include <memory>

class SerialInterface; // Forward declaration

class LaserController {
public:
    LaserController();
    ~LaserController();

    bool initialize();
    void shutdown();

    // Laser control
    bool enableLaser(double wavelength_nm);
    bool disableLaser();
    bool setLaserPower(int powerPercent);

    // Status
    bool isLaserEnabled() const { return laserEnabled_; }
    double getCurrentWavelength() const { return currentWavelength_; }
    int getCurrentPower() const { return currentPower_; }

    // Safety
    void emergencyShutdown();
    bool performSafetyCheck();

private:
    std::unique_ptr<SerialInterface> serialInterface_;
    bool laserEnabled_;
    double currentWavelength_;
    int currentPower_;
    bool initialized_;

    // Communication protocol
    bool sendCommand(const std::vector<uint8_t>& command);
    std::vector<uint8_t> createLaserCommand(bool enable, double wavelength, int power);
    std::vector<uint8_t> createPowerCommand(int powerPercent);
    uint8_t calculateChecksum(const std::vector<uint8_t>& data);
};

#endif // LASER_CONTROLLER_H
