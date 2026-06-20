#ifndef SPECTROMETER_GUI_H
#define SPECTROMETER_GUI_H

#include <QtWidgets/QMainWindow>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QLabel>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QProgressBar>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <memory>

class SpectrometerController;

class SpectrometerGUI : public QMainWindow {
    Q_OBJECT

public:
    explicit SpectrometerGUI(SpectrometerController* controller, QWidget* parent = nullptr);
    ~SpectrometerGUI();

    int run(int argc, char* argv[]);

private slots:
    void onRamanModeClicked();
    void onAbsorptionModeClicked();
    void onCaptureClicked();
    void onAnalyzeClicked();
    void onCalibrateClicked();
    void onSaveClicked();

private:
    void setupUI();
    void setupChart();
    void updateSpectrum(const SpectralData& spectrum);
    void updateResults(const MaterialIdentificationResult& result);
    void updateStatus(const std::string& status);

    SpectrometerController* controller_;

    // UI elements
    QPushButton* btnRamanMode_;
    QPushButton* btnAbsorptionMode_;
    QPushButton* btnCapture_;
    QPushButton* btnAnalyze_;
    QPushButton* btnCalibrate_;
    QPushButton* btnSave_;

    QLabel* lblStatus_;
    QProgressBar* progressBar_;
    QTextEdit* txtResults_;

    QtCharts::QChart* chart_;
    QtCharts::QChartView* chartView_;
