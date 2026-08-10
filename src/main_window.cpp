#include "main_window.h"
#include "xlsx_reader.h"
#include <QApplication>
#include <QFileDialog>
#include <QFormLayout>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QFileInfo>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Scrapper 2.0");
    resize(1000, 700);
    setupUi();
}

MainWindow::~MainWindow() {
    if (scraperThread_ && scraperThread_->isRunning()) {
        scraperThread_->requestStop();
        scraperThread_->wait(5000);
    }
}

// ── UI construction ────────────────────────────────────────────────────────
void MainWindow::setupUi() {
    auto* central = new QWidget(this);
    setCentralWidget(central);
    auto* mainLayout = new QVBoxLayout(central);
    mainLayout->setSpacing(8);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    // ── Mode selector ──────────────────────────────────────────────────────
    modeGroup_ = new QGroupBox("Scraper Mode", this);
    auto* modeLayout = new QHBoxLayout(modeGroup_);
    clutchRadio_     = new QRadioButton("Clutch.co Profiles  (website URL + emails from Clutch profiles)", modeGroup_);
    generalRadio_    = new QRadioButton("Universal  (visit any URL → final URL, title, emails)", modeGroup_);
    emailRadio_      = new QRadioButton("Email Extractor  (direct website URLs → emails only)", modeGroup_);
    topDoctorsRadio_ = new QRadioButton("TopDoctors  (all country sites, auto-detected → full doctor details)", modeGroup_);
    clutchRadio_->setChecked(true);
    modeLayout->addWidget(clutchRadio_);
    modeLayout->addWidget(generalRadio_);
    modeLayout->addWidget(emailRadio_);
    modeLayout->addWidget(topDoctorsRadio_);
    modeLayout->addStretch();
    mainLayout->addWidget(modeGroup_);

    connect(clutchRadio_,     &QRadioButton::toggled, this, &MainWindow::onModeChanged);
    connect(generalRadio_,    &QRadioButton::toggled, this, &MainWindow::onModeChanged);
    connect(emailRadio_,      &QRadioButton::toggled, this, &MainWindow::onModeChanged);
    connect(topDoctorsRadio_, &QRadioButton::toggled, this, &MainWindow::onModeChanged);

    // ── File I/O ───────────────────────────────────────────────────────────
    fileGroup_ = new QGroupBox("Files", this);
    auto* fileForm = new QFormLayout(fileGroup_);

    auto* inputRow = new QHBoxLayout;
    inputEdit_      = new QLineEdit(fileGroup_);
    inputBrowseBtn_ = new QPushButton("Browse...", fileGroup_);
    inputBrowseBtn_->setFixedWidth(80);
    inputRow->addWidget(inputEdit_);
    inputRow->addWidget(inputBrowseBtn_);
    fileForm->addRow("Input CSV:", inputRow);

    auto* outputRow = new QHBoxLayout;
    outputEdit_      = new QLineEdit(fileGroup_);
    outputBrowseBtn_ = new QPushButton("Browse...", fileGroup_);
    outputBrowseBtn_->setFixedWidth(80);
    outputRow->addWidget(outputEdit_);
    outputRow->addWidget(outputBrowseBtn_);
    fileForm->addRow("Output CSV:", outputRow);

    mainLayout->addWidget(fileGroup_);

    connect(inputBrowseBtn_,  &QPushButton::clicked, this, &MainWindow::onBrowseInput);
    connect(outputBrowseBtn_, &QPushButton::clicked, this, &MainWindow::onBrowseOutput);
    connect(inputEdit_, &QLineEdit::editingFinished, this, [this]() {
        const QString t = inputEdit_->text();
        if (!t.isEmpty()) {
            if (outputEdit_->text().isEmpty())
                outputEdit_->setText(defaultOutputPath(t));
            loadFileColumns(t);
        }
    });

    // ── Settings ───────────────────────────────────────────────────────────
    settingsGroup_ = new QGroupBox("Settings", this);
    auto* settingsGrid = new QGridLayout(settingsGroup_);
    settingsGrid->setColumnStretch(1, 1);
    settingsGrid->setColumnStretch(3, 1);

    threadsSpinBox_ = new QSpinBox(settingsGroup_);
    threadsSpinBox_->setRange(1, 20);
    threadsSpinBox_->setValue(3);
    settingsGrid->addWidget(new QLabel("Threads:"), 0, 0);
    settingsGrid->addWidget(threadsSpinBox_, 0, 1);

    delaySpinBox_ = new QSpinBox(settingsGroup_);
    delaySpinBox_->setRange(0, 30000);
    delaySpinBox_->setValue(2000);
    delaySpinBox_->setSuffix(" ms");
    settingsGrid->addWidget(new QLabel("Delay:"), 0, 2);
    settingsGrid->addWidget(delaySpinBox_, 0, 3);

    proxyEdit_ = new QLineEdit(settingsGroup_);
    proxyEdit_->setPlaceholderText("http://host:port or socks5://host:port (optional)");
    settingsGrid->addWidget(new QLabel("Proxy:"), 1, 0);
    settingsGrid->addWidget(proxyEdit_, 1, 1, 1, 3);

    flareSolverrLabel_ = new QLabel("FlareSolverr:", settingsGroup_);
    flareSolverrEdit_  = new QLineEdit(settingsGroup_);
    flareSolverrEdit_->setPlaceholderText("http://localhost:8191 (Cloudflare bypass)");
    settingsGrid->addWidget(flareSolverrLabel_, 2, 0);
    settingsGrid->addWidget(flareSolverrEdit_, 2, 1, 1, 3);

    scraperApiLabel_ = new QLabel("ScraperAPI key:", settingsGroup_);
    scraperApiEdit_  = new QLineEdit(settingsGroup_);
    scraperApiEdit_->setPlaceholderText("your_api_key (scraperapi.com)");
    scraperApiEdit_->setEchoMode(QLineEdit::Password);
    settingsGrid->addWidget(scraperApiLabel_, 3, 0);
    settingsGrid->addWidget(scraperApiEdit_, 3, 1, 1, 3);

    // General/Email: URL column selector
    urlColumnLabel_ = new QLabel("URL Column:", settingsGroup_);
    urlColumnCombo_ = new QComboBox(settingsGroup_);
    urlColumnCombo_->setEditable(true);
    urlColumnCombo_->setInsertPolicy(QComboBox::NoInsert);
    urlColumnCombo_->setPlaceholderText("Select or type column name");
    settingsGrid->addWidget(urlColumnLabel_, 2, 0);
    settingsGrid->addWidget(urlColumnCombo_, 2, 1, 1, 3);
    urlColumnLabel_->setVisible(false);
    urlColumnCombo_->setVisible(false);

    // Clutch: Name column + URL column selectors
    clutchNameColLabel_ = new QLabel("Name Column:", settingsGroup_);
    clutchNameColCombo_ = new QComboBox(settingsGroup_);
    clutchNameColCombo_->setEditable(true);
    clutchNameColCombo_->setInsertPolicy(QComboBox::NoInsert);
    clutchNameColCombo_->addItem("Name");
    settingsGrid->addWidget(clutchNameColLabel_, 4, 0);
    settingsGrid->addWidget(clutchNameColCombo_, 4, 1);

    clutchUrlColLabel_ = new QLabel("URL Column:", settingsGroup_);
    clutchUrlColCombo_ = new QComboBox(settingsGroup_);
    clutchUrlColCombo_->setEditable(true);
    clutchUrlColCombo_->setInsertPolicy(QComboBox::NoInsert);
    clutchUrlColCombo_->addItem("Clutch Link");
    settingsGrid->addWidget(clutchUrlColLabel_, 4, 2);
    settingsGrid->addWidget(clutchUrlColCombo_, 4, 3);

    mainLayout->addWidget(settingsGroup_);

    // ── Controls ───────────────────────────────────────────────────────────
    auto* controlLayout = new QHBoxLayout;

    startBtn_ = new QPushButton("▶  Start", this);
    startBtn_->setMinimumWidth(100);
    startBtn_->setStyleSheet("QPushButton { background-color: #2a7e2a; color: white; font-weight: bold; padding: 5px 12px; border-radius: 4px; }"
                              "QPushButton:hover { background-color: #358a35; }"
                              "QPushButton:disabled { background-color: #aaa; }");

    stopBtn_ = new QPushButton("■  Stop", this);
    stopBtn_->setMinimumWidth(100);
    stopBtn_->setEnabled(false);
    stopBtn_->setStyleSheet("QPushButton { background-color: #b03020; color: white; font-weight: bold; padding: 5px 12px; border-radius: 4px; }"
                             "QPushButton:hover { background-color: #c04030; }"
                             "QPushButton:disabled { background-color: #aaa; }");

    progressBar_ = new QProgressBar(this);
    progressBar_->setRange(0, 100);
    progressBar_->setValue(0);
    progressBar_->setTextVisible(false);
    progressBar_->setFixedHeight(20);

    progressLabel_ = new QLabel("0 / 0", this);
    progressLabel_->setMinimumWidth(80);
    progressLabel_->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    controlLayout->addWidget(startBtn_);
    controlLayout->addWidget(stopBtn_);
    controlLayout->addSpacing(12);
    controlLayout->addWidget(progressBar_, 1);
    controlLayout->addSpacing(6);
    controlLayout->addWidget(progressLabel_);

    mainLayout->addLayout(controlLayout);

    connect(startBtn_, &QPushButton::clicked, this, &MainWindow::onStart);
    connect(stopBtn_,  &QPushButton::clicked, this, &MainWindow::onStop);

    // ── Results table ──────────────────────────────────────────────────────
    resultsTable_ = new QTableWidget(this);
    resultsTable_->setAlternatingRowColors(true);
    resultsTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    resultsTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    resultsTable_->setWordWrap(false);
    resultsTable_->verticalHeader()->setVisible(false);
    resultsTable_->horizontalHeader()->setStretchLastSection(true);
    resultsTable_->setSortingEnabled(false);

    setupResultsTable(ScraperMode::Clutch);
    mainLayout->addWidget(resultsTable_, 1);

    // ── Status bar ─────────────────────────────────────────────────────────
    statusBar()->showMessage("Ready");
}

void MainWindow::setupResultsTable(ScraperMode mode) {
    resultsTable_->clearContents();
    resultsTable_->setRowCount(0);
    if (mode == ScraperMode::Clutch) {
        resultsTable_->setColumnCount(5);
        resultsTable_->setHorizontalHeaderLabels(
            {"Name", "Clutch URL", "Website URL", "Emails", "Error"});
        resultsTable_->setColumnWidth(0, 160);
        resultsTable_->setColumnWidth(1, 200);
        resultsTable_->setColumnWidth(2, 200);
        resultsTable_->setColumnWidth(3, 180);
    } else if (mode == ScraperMode::General) {
        resultsTable_->setColumnCount(5);
        resultsTable_->setHorizontalHeaderLabels(
            {"Input URL", "Final URL", "Page Title", "Emails", "Status"});
        resultsTable_->setColumnWidth(0, 200);
        resultsTable_->setColumnWidth(1, 200);
        resultsTable_->setColumnWidth(2, 200);
        resultsTable_->setColumnWidth(3, 160);
    } else if (mode == ScraperMode::TopDoctors) {
        resultsTable_->setColumnCount(5);
        resultsTable_->setHorizontalHeaderLabels(
            {"Name", "Specialty", "Clinic", "Country", "LinkedIn / Error"});
        resultsTable_->setColumnWidth(0, 180);
        resultsTable_->setColumnWidth(1, 180);
        resultsTable_->setColumnWidth(2, 240);
        resultsTable_->setColumnWidth(3, 140);
    } else {
        resultsTable_->setColumnCount(3);
        resultsTable_->setHorizontalHeaderLabels({"Website URL", "Emails", "Error"});
        resultsTable_->setColumnWidth(0, 260);
        resultsTable_->setColumnWidth(1, 320);
    }
}

// ── Slot implementations ───────────────────────────────────────────────────
void MainWindow::onModeChanged() {
    bool isClutch      = clutchRadio_->isChecked();
    bool isGeneral     = generalRadio_->isChecked();
    bool isEmail       = emailRadio_->isChecked();
    bool isTopDoctors  = topDoctorsRadio_->isChecked();

    // FlareSolverr is used by Clutch and TopDoctors (Cloudflare bypass)
    flareSolverrLabel_->setVisible(isClutch || isTopDoctors);
    flareSolverrEdit_->setVisible(isClutch || isTopDoctors);
    scraperApiLabel_->setVisible(isClutch);
    scraperApiEdit_->setVisible(isClutch);

    urlColumnLabel_->setVisible(isGeneral || isEmail);
    urlColumnCombo_->setVisible(isGeneral || isEmail);

    clutchNameColLabel_->setVisible(isClutch);
    clutchNameColCombo_->setVisible(isClutch);
    clutchUrlColLabel_->setVisible(isClutch);
    clutchUrlColCombo_->setVisible(isClutch);

    // TopDoctors: input file is OPTIONAL. If given, scrape exactly those profile
    // URLs; if empty, crawl the whole site.
    inputEdit_->setEnabled(true);
    inputBrowseBtn_->setEnabled(true);
    inputEdit_->setPlaceholderText(isTopDoctors
        ? "optional: XLSX/CSV of doctor profile URLs — leave empty to crawl the whole site"
        : "");

    // Adjust sensible defaults per mode
    if (isTopDoctors) {
        if (flareSolverrEdit_->text().trimmed().isEmpty())
            flareSolverrEdit_->setText("http://localhost:8191");
        delaySpinBox_->setValue(1500);
        // FlareSolverr solves ONE Cloudflare challenge at a time — >1 thread causes
        // "challenge solve timeout" failures. Keep TopDoctors single-threaded.
        threadsSpinBox_->setValue(1);
    } else if (isClutch && delaySpinBox_->value() != 2000) {
        delaySpinBox_->setValue(2000);
    } else if ((isGeneral || isEmail) && delaySpinBox_->value() == 2000) {
        delaySpinBox_->setValue(1000);
    }

    ScraperMode mode = isClutch      ? ScraperMode::Clutch
                     : isTopDoctors  ? ScraperMode::TopDoctors
                     : isEmail       ? ScraperMode::Email
                                     : ScraperMode::General;
    setupResultsTable(mode);
}

void MainWindow::onBrowseInput() {
    QString path = QFileDialog::getOpenFileName(
        this, "Open Input File", QString(),
        "CSV / Excel Files (*.csv *.xlsx);;CSV Files (*.csv);;Excel Files (*.xlsx);;All Files (*)");
    if (!path.isEmpty()) {
        inputEdit_->setText(path);
        if (outputEdit_->text().isEmpty())
            outputEdit_->setText(defaultOutputPath(path));
        loadFileColumns(path);
    }
}

void MainWindow::onBrowseOutput() {
    QString path = QFileDialog::getSaveFileName(
        this, "Save Output CSV", outputEdit_->text(),
        "CSV Files (*.csv);;All Files (*)");
    if (!path.isEmpty())
        outputEdit_->setText(path);
}

void MainWindow::onStart() {
    const bool isTopDoctors = topDoctorsRadio_->isChecked();

    if (!isTopDoctors && inputEdit_->text().isEmpty()) {
        QMessageBox::warning(this, "No Input", "Please select an input CSV file.");
        return;
    }
    if (isTopDoctors && flareSolverrEdit_->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "FlareSolverr required",
            "TopDoctors is behind Cloudflare. Enter your FlareSolverr URL "
            "(e.g. http://localhost:8191) in Settings.");
        return;
    }
    if (outputEdit_->text().isEmpty()) {
        if (!inputEdit_->text().isEmpty())
            outputEdit_->setText(defaultOutputPath(inputEdit_->text()));
        else
            outputEdit_->setText(isTopDoctors ? QString("topdoctors_scraped.csv")
                                              : defaultOutputPath(inputEdit_->text()));
    }

    ScraperMode mode = clutchRadio_->isChecked()     ? ScraperMode::Clutch
                     : generalRadio_->isChecked()    ? ScraperMode::General
                     : topDoctorsRadio_->isChecked() ? ScraperMode::TopDoctors
                                                     : ScraperMode::Email;
    setupResultsTable(mode);
    progressBar_->setValue(0);
    progressBar_->setMaximum(100);
    progressLabel_->setText("0 / 0");
    setRunningState(true);

    ScraperConfig cfg = buildConfig();

    scraperThread_ = new ScraperThread(cfg, this);

    connect(scraperThread_, &ScraperThread::resultReady,
            this, &MainWindow::onResultReady,      Qt::QueuedConnection);
    connect(scraperThread_, &ScraperThread::progressUpdate,
            this, &MainWindow::onProgressUpdate,   Qt::QueuedConnection);
    connect(scraperThread_, &ScraperThread::statusMessage,
            this, &MainWindow::onStatusMessage,    Qt::QueuedConnection);
    connect(scraperThread_, &ScraperThread::scraperFinished,
            this, &MainWindow::onScraperFinished,  Qt::QueuedConnection);
    connect(scraperThread_, &ScraperThread::errorOccurred,
            this, &MainWindow::onScraperError,     Qt::QueuedConnection);
    connect(scraperThread_, &QThread::finished,
            scraperThread_, &QObject::deleteLater);

    scraperThread_->start();
}

void MainWindow::onStop() {
    if (scraperThread_)
        scraperThread_->requestStop();
    stopBtn_->setEnabled(false);
    statusBar()->showMessage("Stopping — finishing in-flight requests...");
}

void MainWindow::onResultReady(ScraperResultRow row) {
    appendResult(row);
}

void MainWindow::onProgressUpdate(int completed, int total) {
    if (total > 0) {
        progressBar_->setMaximum(total);
        progressBar_->setValue(completed);
    }
    progressLabel_->setText(QString("%1 / %2").arg(completed).arg(total));
}

void MainWindow::onStatusMessage(QString msg) {
    statusBar()->showMessage(msg);
}

void MainWindow::onScraperFinished(int completed, int total, QString output_path) {
    setRunningState(false);
    scraperThread_ = nullptr;

    QString msg = QString("Done! %1 / %2 rows written to: %3")
                      .arg(completed).arg(total).arg(output_path);
    statusBar()->showMessage(msg);
    progressBar_->setValue(progressBar_->maximum());
    progressLabel_->setText(QString("%1 / %2").arg(completed).arg(total));

    QMessageBox::information(this, "Complete", msg);
}

void MainWindow::onScraperError(QString message) {
    setRunningState(false);
    scraperThread_ = nullptr;
    QMessageBox::critical(this, "Error", message);
    statusBar()->showMessage("Error: " + message);
}

// ── Helpers ────────────────────────────────────────────────────────────────
void MainWindow::setRunningState(bool running) {
    startBtn_->setEnabled(!running);
    stopBtn_->setEnabled(running);
    inputBrowseBtn_->setEnabled(!running);
    outputBrowseBtn_->setEnabled(!running);
    clutchRadio_->setEnabled(!running);
    generalRadio_->setEnabled(!running);
    emailRadio_->setEnabled(!running);
    settingsGroup_->setEnabled(!running);
}

void MainWindow::loadFileColumns(const QString& path) {
    if (path.isEmpty()) return;
    try {
        auto headers = FileReader::read_headers(path.toStdString());

        // Populate all column comboboxes with the file's headers
        auto populate = [&](QComboBox* combo, const QString& preferred) {
            QString current = combo->currentText();
            combo->clear();
            for (auto& h : headers)
                combo->addItem(QString::fromStdString(h));
            // Re-select the previously chosen value if still present, else preferred
            int idx = combo->findText(current);
            if (idx >= 0) combo->setCurrentIndex(idx);
            else {
                idx = combo->findText(preferred);
                if (idx >= 0) combo->setCurrentIndex(idx);
                else if (!combo->count() == 0) combo->setCurrentIndex(0);
            }
        };

        populate(urlColumnCombo_,      "URL");
        populate(clutchNameColCombo_,  "Name");
        populate(clutchUrlColCombo_,   "Clutch Link");
    } catch (...) {
        // File not readable yet (e.g. typed path incomplete) — ignore silently
    }
}

ScraperConfig MainWindow::buildConfig() const {
    ScraperConfig cfg;
    cfg.mode         = clutchRadio_->isChecked()     ? ScraperMode::Clutch
                     : generalRadio_->isChecked()    ? ScraperMode::General
                     : topDoctorsRadio_->isChecked() ? ScraperMode::TopDoctors
                                                     : ScraperMode::Email;
    cfg.input_csv    = inputEdit_->text();
    cfg.output_csv   = outputEdit_->text();
    cfg.concurrency  = threadsSpinBox_->value();
    cfg.delay_ms     = (long)delaySpinBox_->value();
    cfg.proxy        = proxyEdit_->text().trimmed();
    cfg.flaresolverr_url = flareSolverrEdit_->text().trimmed();
    cfg.scraperapi_key   = scraperApiEdit_->text().trimmed();
    cfg.name_column      = clutchNameColCombo_->currentText().trimmed().isEmpty()
                               ? "Name" : clutchNameColCombo_->currentText().trimmed();
    cfg.url_column       = clutchRadio_->isChecked()
        ? (clutchUrlColCombo_->currentText().trimmed().isEmpty()
               ? "Clutch Link" : clutchUrlColCombo_->currentText().trimmed())
        : (urlColumnCombo_->currentText().trimmed().isEmpty()
               ? "URL" : urlColumnCombo_->currentText().trimmed());
    return cfg;
}

void MainWindow::appendResult(const ScraperResultRow& row) {
    resultsTable_->setSortingEnabled(false);

    int r = resultsTable_->rowCount();
    resultsTable_->insertRow(r);

    const QString cols[] = {row.col0, row.col1, row.col2, row.col3, row.col4};
    int numCols = resultsTable_->columnCount();
    QColor errColor(255, 220, 220);

    for (int c = 0; c < numCols; ++c) {
        auto* item = new QTableWidgetItem(cols[c]);
        if (row.has_error) item->setBackground(errColor);
        resultsTable_->setItem(r, c, item);
    }

    resultsTable_->scrollToBottom();
}

QString MainWindow::defaultOutputPath(const QString& input) const {
    QFileInfo fi(input);
    return fi.absolutePath() + "/" + fi.baseName() + "_scraped.csv";
}
