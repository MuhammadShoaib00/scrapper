#pragma once
#include <QComboBox>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QProgressBar>
#include <QPushButton>
#include <QRadioButton>
#include <QSpinBox>
#include <QTableWidget>
#include "scraper_thread.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    void onBrowseInput();
    void onBrowseOutput();
    void onStart();
    void onStop();
    void onModeChanged();
    void onResultReady(ScraperResultRow row);
    void onProgressUpdate(int completed, int total);
    void onStatusMessage(QString msg);
    void onScraperFinished(int completed, int total, QString output_path);
    void onScraperError(QString message);

private:
    // Mode
    QGroupBox*    modeGroup_;
    QRadioButton* clutchRadio_;
    QRadioButton* generalRadio_;
    QRadioButton* emailRadio_;
    QRadioButton* topDoctorsRadio_;

    // Files
    QGroupBox*    fileGroup_;
    QLineEdit*    inputEdit_;
    QPushButton*  inputBrowseBtn_;
    QLineEdit*    outputEdit_;
    QPushButton*  outputBrowseBtn_;

    // Settings
    QGroupBox*    settingsGroup_;
    QSpinBox*     threadsSpinBox_;
    QSpinBox*     delaySpinBox_;
    QLineEdit*    proxyEdit_;

    // Clutch-only fields
    QLabel*       flareSolverrLabel_;
    QLineEdit*    flareSolverrEdit_;
    QLabel*       scraperApiLabel_;
    QLineEdit*    scraperApiEdit_;

    // General/Email-only fields
    QLabel*    urlColumnLabel_;
    QComboBox* urlColumnCombo_;

    // Clutch column selection
    QLabel*    clutchNameColLabel_;
    QComboBox* clutchNameColCombo_;
    QLabel*    clutchUrlColLabel_;
    QComboBox* clutchUrlColCombo_;

    // Controls
    QPushButton*  startBtn_;
    QPushButton*  stopBtn_;
    QProgressBar* progressBar_;
    QLabel*       progressLabel_;

    // Results
    QTableWidget* resultsTable_;

    // State
    ScraperThread* scraperThread_ = nullptr;

    void setupUi();
    void setupResultsTable(ScraperMode mode);
    void setRunningState(bool running);
    ScraperConfig buildConfig() const;
    void appendResult(const ScraperResultRow& row);
    QString defaultOutputPath(const QString& input) const;
    void loadFileColumns(const QString& path);
};
