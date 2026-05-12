// MedicalInterface.cpp

#include <QApplication>
#include <QMainWindow>
#include <QLabel>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QAction>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QFrame>
#include <QGroupBox>
#include <QFormLayout>
#include <QPushButton>
#include <QFileDialog>
#include <QDirIterator>
#include <QSlider>
#include <QPixmap>
#include <QPainter>
#include <QPen>
#include <QString>
#include <QTabWidget>
#include <QComboBox>
#include <QCheckBox>
#include <QStackedWidget>
#include <QFileInfo>
#include <QPdfWriter>
#include <QTextDocument>
#include <QPageSize>
#include <QDateTime>
#include <QMessageBox>
#include <QScrollArea>
#include <QSizePolicy>

QPixmap createSyntheticMedicalImage(int sliceNumber)
{
    QPixmap pixmap(600, 460);
    pixmap.fill(QColor("#1E1E1E"));

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(QPen(QColor("#D8F3FF"), 3));
    painter.drawEllipse(185, 70, 230, 300);

    painter.setPen(QPen(QColor("#7FD7FF"), 2));
    painter.drawEllipse(245, 170, 120, 120);

    painter.setPen(QPen(QColor("#FFFFFF"), 1));
    painter.drawLine(300, 45, 300, 415);
    painter.drawLine(95, 230, 505, 230);

    painter.setPen(QColor("#FFFFFF"));
    painter.drawText(20, 30, QString("Synthetic DICOM Preview - Slice %1").arg(sliceNumber));

    return pixmap;
}

int countDicomFiles(const QString& folderPath)
{
    int count = 0;

    QDirIterator iterator(
        folderPath,
        QStringList() << "*.dcm" << "*.DCM",
        QDir::Files,
        QDirIterator::Subdirectories
    );

    while (iterator.hasNext()) {
        iterator.next();
        count++;
    }

    return count;
}

QLabel* createStatusLabel(const QString& text, const QString& color)
{
    QLabel* label = new QLabel(text);
    label->setMinimumHeight(28);
    label->setAlignment(Qt::AlignCenter);
    label->setStyleSheet(
        "QLabel {"
        "background-color: " + color + ";"
        "color: white;"
        "border-radius: 8px;"
        "padding: 5px;"
        "font-weight: bold;"
        "}"
    );
    return label;
}

void setStatusLabel(QLabel* label, const QString& text, const QString& color)
{
    label->setText(text);
    label->setStyleSheet(
        "QLabel {"
        "background-color: " + color + ";"
        "color: white;"
        "border-radius: 8px;"
        "padding: 5px;"
        "font-weight: bold;"
        "}"
    );
}

void generateEEGReportPdf(
    const QString& outputPath,
    const QString& eegFilePath,
    const QString& channels,
    const QString& samplingRate,
    const QString& duration,
    const QString& montage,
    const QString& reference,
    const QString& deltaPower,
    const QString& thetaPower,
    const QString& alphaPower,
    const QString& betaPower,
    const QString& artifactIndex,
    const QString& signalQuality
)
{
    QFileInfo fileInfo(eegFilePath);

    QPdfWriter writer(outputPath);
    writer.setPageSize(QPageSize(QPageSize::A4));
    writer.setResolution(300);
    writer.setTitle("EEG Workflow Report");

    QTextDocument document;

    QString html = QString(
        "<html><head><style>"
        "body { font-family: Arial; color: #103B4A; }"
        "h1 { color: #0F5068; }"
        "h2 { color: #0F5068; margin-top: 22px; }"
        "table { border-collapse: collapse; width: 100%; margin-top: 8px; }"
        "td, th { border: 1px solid #A8D8EC; padding: 8px; }"
        "th { background-color: #CFEFFF; }"
        ".note { background-color: #F7FDFF; border: 1px solid #A8D8EC; padding: 10px; margin-top: 16px; }"
        "</style></head><body>"
        "<h1>EEG Workflow Report</h1>"
        "<p><b>Generated:</b> %1</p>"
        "<h2>Selected EEG File</h2>"
        "<table>"
        "<tr><th>Field</th><th>Value</th></tr>"
        "<tr><td>File name</td><td>%2</td></tr>"
        "<tr><td>File path</td><td>%3</td></tr>"
        "<tr><td>Extension</td><td>%4</td></tr>"
        "<tr><td>Size</td><td>%5 bytes</td></tr>"
        "</table>"
        "<h2>EEG Metadata</h2>"
        "<table>"
        "<tr><th>Metric</th><th>Value</th></tr>"
        "<tr><td>Channels</td><td>%6</td></tr>"
        "<tr><td>Sampling rate</td><td>%7</td></tr>"
        "<tr><td>Duration</td><td>%8</td></tr>"
        "<tr><td>Montage</td><td>%9</td></tr>"
        "<tr><td>Reference</td><td>%10</td></tr>"
        "</table>"
        "<h2>EEG Quality and Frequency Metrics</h2>"
        "<table>"
        "<tr><th>Metric</th><th>Status</th></tr>"
        "<tr><td>Delta power</td><td>%11</td></tr>"
        "<tr><td>Theta power</td><td>%12</td></tr>"
        "<tr><td>Alpha power</td><td>%13</td></tr>"
        "<tr><td>Beta power</td><td>%14</td></tr>"
        "<tr><td>Artifact index</td><td>%15</td></tr>"
        "<tr><td>Signal quality</td><td>%16</td></tr>"
        "</table>"
        "<div class='note'><b>Important note:</b> This report is generated by a desktop UI prototype. "
        "It does not include clinical interpretation and is not intended for diagnostic use. "
        "Signal metrics are placeholders until a dedicated EEG parser and processing pipeline are integrated.</div>"
        "</body></html>"
    )
        .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"))
        .arg(fileInfo.fileName())
        .arg(eegFilePath)
        .arg(fileInfo.suffix())
        .arg(QString::number(fileInfo.size()))
        .arg(channels)
        .arg(samplingRate)
        .arg(duration)
        .arg(montage)
        .arg(reference)
        .arg(deltaPower)
        .arg(thetaPower)
        .arg(alphaPower)
        .arg(betaPower)
        .arg(artifactIndex)
        .arg(signalQuality);

    document.setHtml(html);
    document.print(&writer);
}

void generateImageReportPdf(
    const QString& outputPath,
    const QString& dicomFolderPath,
    const QString& dicomFileCount,
    const QString& currentSlice,
    const QString& imageSize,
    const QString& pixelSpacing,
    const QString& patient,
    const QString& study,
    const QString& modality,
    const QString& seriesDescription,
    const QString& acquisitionDate
)
{
    QFileInfo folderInfo(dicomFolderPath);

    QPdfWriter writer(outputPath);
    writer.setPageSize(QPageSize(QPageSize::A4));
    writer.setResolution(300);
    writer.setTitle("Image Workflow Report");

    QTextDocument document;

    QString html = QString(
        "<html><head><style>"
        "body { font-family: Arial; color: #103B4A; }"
        "h1 { color: #0F5068; }"
        "h2 { color: #0F5068; margin-top: 22px; }"
        "table { border-collapse: collapse; width: 100%; margin-top: 8px; }"
        "td, th { border: 1px solid #A8D8EC; padding: 8px; }"
        "th { background-color: #CFEFFF; }"
        ".note { background-color: #F7FDFF; border: 1px solid #A8D8EC; padding: 10px; margin-top: 16px; }"
        "</style></head><body>"
        "<h1>Image Workflow Report</h1>"
        "<p><b>Generated:</b> %1</p>"
        "<h2>Selected DICOM Folder</h2>"
        "<table>"
        "<tr><th>Field</th><th>Value</th></tr>"
        "<tr><td>Folder name</td><td>%2</td></tr>"
        "<tr><td>Folder path</td><td>%3</td></tr>"
        "<tr><td>DICOM files found</td><td>%4</td></tr>"
        "</table>"
        "<h2>Image Series Metadata</h2>"
        "<table>"
        "<tr><th>Metric</th><th>Value</th></tr>"
        "<tr><td>Current slice</td><td>%5</td></tr>"
        "<tr><td>Image size</td><td>%6</td></tr>"
        "<tr><td>Pixel spacing</td><td>%7</td></tr>"
        "<tr><td>Patient</td><td>%8</td></tr>"
        "<tr><td>Study</td><td>%9</td></tr>"
        "<tr><td>Modality</td><td>%10</td></tr>"
        "<tr><td>Series description</td><td>%11</td></tr>"
        "<tr><td>Acquisition date</td><td>%12</td></tr>"
        "</table>"
        "<h2>Workflow Status</h2>"
        "<table>"
        "<tr><th>Step</th><th>Status</th></tr>"
        "<tr><td>Folder loading</td><td>Completed</td></tr>"
        "<tr><td>DICOM file counting</td><td>Completed</td></tr>"
        "<tr><td>Metadata parsing</td><td>Requires DICOM parser</td></tr>"
        "<tr><td>Image preview</td><td>Placeholder only</td></tr>"
        "<tr><td>Slice navigation</td><td>Available when DICOM files are found</td></tr>"
        "</table>"
        "<div class='note'><b>Important note:</b> This report is generated by a desktop UI prototype. "
        "DICOM is a generic medical imaging standard and is not limited to MRI. "
        "This report does not include clinical interpretation and is not intended for diagnostic use. "
        "Image metadata values require integration with a dedicated DICOM parser.</div>"
        "</body></html>"
    )
        .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"))
        .arg(folderInfo.fileName())
        .arg(dicomFolderPath)
        .arg(dicomFileCount)
        .arg(currentSlice)
        .arg(imageSize)
        .arg(pixelSpacing)
        .arg(patient)
        .arg(study)
        .arg(modality)
        .arg(seriesDescription)
        .arg(acquisitionDate);

    document.setHtml(html);
    document.print(&writer);
}

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("MedicalInterface");
    window.resize(1500, 900);

    bool eegFileLoaded = false;
    bool imageFolderLoaded = false;
    QString selectedEEGFilePath;
    QString selectedDicomFolderPath;

    window.setStyleSheet(
        "QMainWindow { background-color: #DFF4FF; }"
        "QMenuBar { background-color: #CFEFFF; color: #103B4A; font-size: 14px; }"
        "QMenuBar::item:selected { background-color: #B8E6FA; }"
        "QMenu { background-color: #F4FCFF; color: #103B4A; }"
        "QMenu::item:selected { background-color: #B8E6FA; }"
        "QToolBar { background-color: #CFEFFF; border: none; spacing: 8px; padding: 6px; }"
        "QStatusBar { background-color: #CFEFFF; color: #103B4A; }"
        "QLabel { color: #103B4A; }"
        "QPushButton { background-color: #2B91B8; color: white; border-radius: 8px; padding: 8px; font-weight: bold; }"
        "QPushButton:hover { background-color: #237C9E; }"
        "QPushButton:disabled { background-color: #9FB8C3; color: #EAF8FF; }"
        "QGroupBox { background-color: #F7FDFF; border: 1px solid #A8D8EC; border-radius: 10px; margin-top: 12px; font-weight: bold; color: #0F5068; padding-top: 10px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 6px 0 6px; }"
        "QFrame#ImageFrame { background-color: #EAF8FF; border: 2px solid #A8D8EC; border-radius: 12px; }"
        "QFrame#InfoFrame { background-color: #EAF8FF; border: 2px solid #A8D8EC; border-radius: 12px; }"
        "QTabWidget::pane { border: 1px solid #A8D8EC; background-color: #EAF8FF; border-radius: 8px; }"
        "QTabBar::tab { background-color: #CFEFFF; color: #103B4A; padding: 8px 16px; border-top-left-radius: 8px; border-top-right-radius: 8px; }"
        "QTabBar::tab:selected { background-color: #F7FDFF; font-weight: bold; }"
        "QComboBox { background-color: white; border: 1px solid #A8D8EC; border-radius: 6px; padding: 6px; color: #103B4A; min-height: 28px; }"
        "QCheckBox { color: #103B4A; }"
        "QScrollArea { background-color: transparent; border: none; }"
        "QScrollBar:vertical { background: #DFF4FF; width: 10px; margin: 0px; }"
        "QScrollBar::handle:vertical { background: #8FCBE3; border-radius: 5px; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }"
    );

    QMenu* fileMenu = window.menuBar()->addMenu("File");
    QAction* openFolderAction = fileMenu->addAction("Open DICOM Folder");
    QAction* openEEGAction = fileMenu->addAction("Load EEG File");
    QAction* generateImageReportAction = fileMenu->addAction("Generate Image Report PDF");
    QAction* generateEEGReportAction = fileMenu->addAction("Generate EEG Report PDF");
    QAction* exitAction = fileMenu->addAction("Exit");
    generateImageReportAction->setEnabled(false);
    generateEEGReportAction->setEnabled(false);

    QMenu* helpMenu = window.menuBar()->addMenu("Help");
    QAction* aboutAction = helpMenu->addAction("About");

    QToolBar* toolBar = window.addToolBar("Main Toolbar");
    toolBar->addAction(openFolderAction);
    toolBar->addAction(openEEGAction);
    toolBar->addAction(generateImageReportAction);
    toolBar->addAction(generateEEGReportAction);

    QWidget* centralWidget = new QWidget();
    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(12, 12, 12, 12);
    mainLayout->setSpacing(14);

    QFrame* imageFrame = new QFrame();
    imageFrame->setObjectName("ImageFrame");

    QVBoxLayout* imageLayout = new QVBoxLayout(imageFrame);
    imageLayout->setContentsMargins(18, 18, 18, 18);
    imageLayout->setSpacing(12);

    QLabel* imageTitle = new QLabel("Image Viewer");
    imageTitle->setStyleSheet("font-size: 18px; font-weight: bold; color: #0F5068;");
    imageLayout->addWidget(imageTitle);

    QLabel* imageLabel = new QLabel("No image loaded");
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setMinimumHeight(420);
    imageLabel->setMaximumHeight(460);
    imageLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    imageLabel->setStyleSheet(
        "QLabel { background-color: #1E1E1E; color: white; border: 1px solid #6EB9D6; border-radius: 10px; font-size: 22px; }"
    );
    imageLayout->addWidget(imageLabel, 1);

    QSlider* sliceSlider = new QSlider(Qt::Horizontal);
    sliceSlider->setMinimum(1);
    sliceSlider->setMaximum(1);
    sliceSlider->setValue(1);
    imageLayout->addWidget(sliceSlider);

    QFrame* eegFrame = new QFrame();
    eegFrame->setObjectName("ImageFrame");

    QVBoxLayout* eegLayout = new QVBoxLayout(eegFrame);
    eegLayout->setContentsMargins(18, 18, 18, 18);
    eegLayout->setSpacing(12);

    QLabel* eegTitle = new QLabel("Neurophysiology Viewer");
    eegTitle->setStyleSheet("font-size: 18px; font-weight: bold; color: #0F5068;");
    eegLayout->addWidget(eegTitle);

    QLabel* eegLabel = new QLabel("No EEG file loaded");
    eegLabel->setAlignment(Qt::AlignCenter);
    eegLabel->setMinimumHeight(420);
    eegLabel->setMaximumHeight(460);
    eegLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    eegLabel->setStyleSheet(
        "QLabel { background-color: #101820; color: white; border: 1px solid #6EB9D6; border-radius: 10px; font-size: 22px; }"
    );
    eegLayout->addWidget(eegLabel, 1);

    QGroupBox* eegControlsGroup = new QGroupBox("EEG Workflow Controls");
    QVBoxLayout* eegControlsLayout = new QVBoxLayout(eegControlsGroup);

    QComboBox* eegChannelSelector = new QComboBox();
    eegChannelSelector->addItems({ "All channels", "Fp1", "Fp2", "C3", "C4", "O1", "O2" });

    QComboBox* eegTimeScaleSelector = new QComboBox();
    eegTimeScaleSelector->addItems({ "5 s review", "10 s review", "30 s review" });

    QComboBox* eegReviewModeSelector = new QComboBox();
    eegReviewModeSelector->addItems({ "Signal quality review", "Artifact review", "Frequency-band summary" });

    QCheckBox* notchCheckBox = new QCheckBox("50 Hz notch planned");
    notchCheckBox->setChecked(true);

    QCheckBox* bandpassCheckBox = new QCheckBox("0.5-40 Hz band-pass planned");
    bandpassCheckBox->setChecked(true);

    QHBoxLayout* eegControlsRow1 = new QHBoxLayout();
    eegControlsRow1->addWidget(eegChannelSelector);
    eegControlsRow1->addWidget(eegTimeScaleSelector);
    eegControlsRow1->addWidget(eegReviewModeSelector);

    QHBoxLayout* eegControlsRow2 = new QHBoxLayout();
    eegControlsRow2->addWidget(notchCheckBox);
    eegControlsRow2->addWidget(bandpassCheckBox);
    eegControlsRow2->addStretch();

    eegControlsLayout->addLayout(eegControlsRow1);
    eegControlsLayout->addLayout(eegControlsRow2);
    eegLayout->addWidget(eegControlsGroup);

    QFrame* infoFrame = new QFrame();
    infoFrame->setObjectName("InfoFrame");
    infoFrame->setMinimumWidth(460);
    infoFrame->setMaximumWidth(540);

    QVBoxLayout* infoLayout = new QVBoxLayout(infoFrame);
    infoLayout->setContentsMargins(16, 16, 16, 16);
    infoLayout->setSpacing(10);

    QLabel* infoTitle = new QLabel("Study Information");
    infoTitle->setStyleSheet("font-size: 18px; font-weight: bold; color: #0F5068;");
    infoLayout->addWidget(infoTitle);

    QStackedWidget* infoStack = new QStackedWidget();

    QWidget* imagingInfoPage = new QWidget();
    QVBoxLayout* imagingInfoLayout = new QVBoxLayout(imagingInfoPage);
    imagingInfoLayout->setContentsMargins(6, 6, 6, 6);
    imagingInfoLayout->setSpacing(10);

    QGroupBox* folderGroup = new QGroupBox("DICOM Folder");
    QVBoxLayout* folderLayout = new QVBoxLayout(folderGroup);

    QPushButton* openFolderButton = new QPushButton("Open DICOM Folder");
    folderLayout->addWidget(openFolderButton);

    QPushButton* generateImageReportButton = new QPushButton("Generate Image Report PDF");
    generateImageReportButton->setEnabled(false);
    folderLayout->addWidget(generateImageReportButton);

    QLabel* folderPathLabel = new QLabel("No folder selected");
    folderPathLabel->setWordWrap(true);
    folderPathLabel->setStyleSheet(
        "QLabel { background-color: #FFFFFF; border: 1px solid #C5E5F3; border-radius: 8px; padding: 8px; color: #1C4C5D; }"
    );
    folderLayout->addWidget(folderPathLabel);

    QGroupBox* metadataGroup = new QGroupBox("Image Metadata");
    QFormLayout* metadataLayout = new QFormLayout(metadataGroup);
    metadataLayout->setVerticalSpacing(6);

    QLabel* sliceCountValue = new QLabel("0");
    QLabel* currentSliceValue = new QLabel("0");
    QLabel* imageSizeValue = new QLabel("N/A");
    QLabel* spacingValue = new QLabel("N/A");
    QLabel* patientValue = new QLabel("N/A");
    QLabel* studyValue = new QLabel("N/A");
    QLabel* modalityValue = new QLabel("Requires parser");
    QLabel* seriesDescriptionValue = new QLabel("Requires parser");
    QLabel* acquisitionDateValue = new QLabel("Requires parser");

    metadataLayout->addRow("Slices:", sliceCountValue);
    metadataLayout->addRow("Current slice:", currentSliceValue);
    metadataLayout->addRow("Image size:", imageSizeValue);
    metadataLayout->addRow("Pixel spacing:", spacingValue);
    metadataLayout->addRow("Patient:", patientValue);
    metadataLayout->addRow("Study:", studyValue);
    metadataLayout->addRow("Modality:", modalityValue);
    metadataLayout->addRow("Series:", seriesDescriptionValue);
    metadataLayout->addRow("Acquisition date:", acquisitionDateValue);

    QGroupBox* imagePipelineGroup = new QGroupBox("Image Pipeline Status");
    QFormLayout* imagePipelineLayout = new QFormLayout(imagePipelineGroup);
    imagePipelineLayout->setVerticalSpacing(6);

    QLabel* folderLoadedStatus = createStatusLabel("Pending", "#9FB8C3");
    QLabel* dicomCountingStatus = createStatusLabel("Pending", "#9FB8C3");
    QLabel* imageMetadataParsingStatus = createStatusLabel("Pending", "#9FB8C3");
    QLabel* imagePreviewStatus = createStatusLabel("Placeholder only", "#D9822B");
    QLabel* sliceNavigationStatus = createStatusLabel("Locked", "#B03A3A");
    QLabel* imageReportStatus = createStatusLabel("Not implemented", "#D9822B");

    imagePipelineLayout->addRow("Folder loaded:", folderLoadedStatus);
    imagePipelineLayout->addRow("DICOM counting:", dicomCountingStatus);
    imagePipelineLayout->addRow("Metadata parsing:", imageMetadataParsingStatus);
    imagePipelineLayout->addRow("Image preview:", imagePreviewStatus);
    imagePipelineLayout->addRow("Slice navigation:", sliceNavigationStatus);
    imagePipelineLayout->addRow("Report generation:", imageReportStatus);

    QGroupBox* imagingNotesGroup = new QGroupBox("Imaging Notes");
    QVBoxLayout* imagingNotesLayout = new QVBoxLayout(imagingNotesGroup);

    QLabel* imagingNotesLabel = new QLabel(
        "DICOM-oriented imaging workflow prototype."
        "DICOM is a generic medical imaging standard and is not limited to MRI."
        "- Folder selection"
        "- DICOM file counting"
        "- Generic imaging series workflow"
        "- Image workflow PDF report"
        "- Slice navigation mockup"
        "- Synthetic image placeholder"
        "- No patient data included"
    );
    imagingNotesLabel->setWordWrap(true);
    imagingNotesLayout->addWidget(imagingNotesLabel);

    imagingInfoLayout->addWidget(folderGroup);
    imagingInfoLayout->addWidget(metadataGroup);
    imagingInfoLayout->addWidget(imagePipelineGroup);
    imagingInfoLayout->addWidget(imagingNotesGroup);
    imagingInfoLayout->addStretch();

    QWidget* eegInfoPage = new QWidget();
    QVBoxLayout* eegInfoLayout = new QVBoxLayout(eegInfoPage);
    eegInfoLayout->setContentsMargins(6, 6, 6, 6);
    eegInfoLayout->setSpacing(10);

    QGroupBox* eegFileGroup = new QGroupBox("EEG File");
    QVBoxLayout* eegFileLayout = new QVBoxLayout(eegFileGroup);

    QPushButton* loadEEGButton = new QPushButton("Load EEG File");
    eegFileLayout->addWidget(loadEEGButton);

    QPushButton* generateEEGReportButton = new QPushButton("Generate EEG Report PDF");
    generateEEGReportButton->setEnabled(false);
    eegFileLayout->addWidget(generateEEGReportButton);

    QLabel* eegFilePathLabel = new QLabel("No EEG file selected");
    eegFilePathLabel->setWordWrap(true);
    eegFilePathLabel->setStyleSheet(
        "QLabel { background-color: #FFFFFF; border: 1px solid #C5E5F3; border-radius: 8px; padding: 8px; color: #1C4C5D; }"
    );
    eegFileLayout->addWidget(eegFilePathLabel);

    QGroupBox* eegFileInfoGroup = new QGroupBox("EEG File Info");
    QFormLayout* eegFileInfoLayout = new QFormLayout(eegFileInfoGroup);
    eegFileInfoLayout->setVerticalSpacing(6);

    QLabel* eegFileNameValue = new QLabel("N/A");
    QLabel* eegFileExtensionValue = new QLabel("N/A");
    QLabel* eegFileSizeValue = new QLabel("N/A");
    QLabel* eegLastModifiedValue = new QLabel("N/A");

    eegFileInfoLayout->addRow("File name:", eegFileNameValue);
    eegFileInfoLayout->addRow("Extension:", eegFileExtensionValue);
    eegFileInfoLayout->addRow("Size:", eegFileSizeValue);
    eegFileInfoLayout->addRow("Last modified:", eegLastModifiedValue);

    QGroupBox* eegMetadataGroup = new QGroupBox("EEG Metadata");
    QFormLayout* eegMetadataLayout = new QFormLayout(eegMetadataGroup);
    eegMetadataLayout->setVerticalSpacing(6);

    QLabel* eegChannelsValue = new QLabel("N/A");
    QLabel* eegSamplingValue = new QLabel("N/A");
    QLabel* eegDurationValue = new QLabel("N/A");
    QLabel* eegMontageValue = new QLabel("10-20 system");
    QLabel* eegReferenceValue = new QLabel("N/A");

    eegMetadataLayout->addRow("Channels:", eegChannelsValue);
    eegMetadataLayout->addRow("Sampling rate:", eegSamplingValue);
    eegMetadataLayout->addRow("Duration:", eegDurationValue);
    eegMetadataLayout->addRow("Montage:", eegMontageValue);
    eegMetadataLayout->addRow("Reference:", eegReferenceValue);

    QGroupBox* eegMetricsGroup = new QGroupBox("EEG Metrics");
    QFormLayout* eegMetricsLayout = new QFormLayout(eegMetricsGroup);
    eegMetricsLayout->setVerticalSpacing(6);

    QLabel* deltaPowerValue = new QLabel("Not computed");
    QLabel* thetaPowerValue = new QLabel("Not computed");
    QLabel* alphaPowerValue = new QLabel("Not computed");
    QLabel* betaPowerValue = new QLabel("Not computed");
    QLabel* artifactIndexValue = new QLabel("Not reviewed");
    QLabel* signalQualityValue = new QLabel("Not reviewed");

    eegMetricsLayout->addRow("Delta power:", deltaPowerValue);
    eegMetricsLayout->addRow("Theta power:", thetaPowerValue);
    eegMetricsLayout->addRow("Alpha power:", alphaPowerValue);
    eegMetricsLayout->addRow("Beta power:", betaPowerValue);
    eegMetricsLayout->addRow("Artifact index:", artifactIndexValue);
    eegMetricsLayout->addRow("Signal quality:", signalQualityValue);

    QGroupBox* eegPipelineGroup = new QGroupBox("EEG Pipeline Status");
    QFormLayout* eegPipelineLayout = new QFormLayout(eegPipelineGroup);
    eegPipelineLayout->setVerticalSpacing(6);

    QLabel* fileLoadedStatus = createStatusLabel("Pending", "#9FB8C3");
    QLabel* metadataParsingStatus = createStatusLabel("Pending", "#9FB8C3");
    QLabel* signalPreviewStatus = createStatusLabel("Not implemented", "#D9822B");
    QLabel* preprocessingStatus = createStatusLabel("Pending", "#9FB8C3");
    QLabel* metricsStatus = createStatusLabel("Pending", "#9FB8C3");
    QLabel* reportStatus = createStatusLabel("Locked", "#B03A3A");

    eegPipelineLayout->addRow("File loaded:", fileLoadedStatus);
    eegPipelineLayout->addRow("Metadata parsing:", metadataParsingStatus);
    eegPipelineLayout->addRow("Signal preview:", signalPreviewStatus);
    eegPipelineLayout->addRow("Preprocessing:", preprocessingStatus);
    eegPipelineLayout->addRow("Frequency metrics:", metricsStatus);
    eegPipelineLayout->addRow("Report generation:", reportStatus);

    QGroupBox* eegNotesGroup = new QGroupBox("Neurophysiology Notes");
    QVBoxLayout* eegNotesLayout = new QVBoxLayout(eegNotesGroup);

    QLabel* eegNotesLabel = new QLabel(
        "EEG workflow prototype.\n\n"
        "- EEG file selection\n"
        "- Real file information display\n"
        "- Metadata organization\n"
        "- Quality metric placeholders\n"
        "- Color-coded pipeline status\n"
        "- Report generation after EEG loading\n"
        "- No EEG signal visualization included"
    );
    eegNotesLabel->setWordWrap(true);
    eegNotesLayout->addWidget(eegNotesLabel);

    eegInfoLayout->addWidget(eegFileGroup);
    eegInfoLayout->addWidget(eegFileInfoGroup);
    eegInfoLayout->addWidget(eegMetadataGroup);
    eegInfoLayout->addWidget(eegMetricsGroup);
    eegInfoLayout->addWidget(eegPipelineGroup);
    eegInfoLayout->addWidget(eegNotesGroup);
    eegInfoLayout->addStretch();

    infoStack->addWidget(imagingInfoPage);
    infoStack->addWidget(eegInfoPage);

    QScrollArea* infoScrollArea = new QScrollArea();
    infoScrollArea->setWidgetResizable(true);
    infoScrollArea->setFrameShape(QFrame::NoFrame);
    infoScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    infoScrollArea->setWidget(infoStack);
    infoLayout->addWidget(infoScrollArea);

    QTabWidget* mainTabs = new QTabWidget();
    mainTabs->addTab(imageFrame, "Imaging View");
    mainTabs->addTab(eegFrame, "Neurophysiology View");

    mainLayout->addWidget(mainTabs, 4);
    mainLayout->addWidget(infoFrame, 1);

    window.setCentralWidget(centralWidget);
    window.statusBar()->showMessage("Ready");

    auto openDicomFolder = [&]() {
        QString folderPath = QFileDialog::getExistingDirectory(
            &window,
            "Select DICOM Folder",
            QString(),
            QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
        );

        if (folderPath.isEmpty()) {
            return;
        }

        int dicomCount = countDicomFiles(folderPath);

        selectedDicomFolderPath = folderPath;
        imageFolderLoaded = dicomCount > 0;

        folderPathLabel->setText(folderPath);
        sliceCountValue->setText(QString::number(dicomCount));
        currentSliceValue->setText(dicomCount > 0 ? "1" : "0");

        imageSizeValue->setText("512 x 512");
        spacingValue->setText("0.8 mm x 0.8 mm");
        patientValue->setText("Anonymous / Not loaded");
        studyValue->setText("DICOM folder preview");
        modalityValue->setText("Requires DICOM parser");
        seriesDescriptionValue->setText("Requires DICOM parser");
        acquisitionDateValue->setText("Requires DICOM parser");

        setStatusLabel(folderLoadedStatus, "Completed", "#2E8B57");
        setStatusLabel(dicomCountingStatus, "Completed", "#2E8B57");
        setStatusLabel(imageMetadataParsingStatus, "Requires parser", "#D9822B");
        setStatusLabel(imagePreviewStatus, "Placeholder only", "#D9822B");
        setStatusLabel(imageReportStatus, dicomCount > 0 ? "Available" : "Locked", dicomCount > 0 ? "#2E8B57" : "#B03A3A");

        generateImageReportAction->setEnabled(dicomCount > 0);
        generateImageReportButton->setEnabled(dicomCount > 0);

        if (dicomCount > 0) {
            sliceSlider->setMinimum(1);
            sliceSlider->setMaximum(dicomCount);
            sliceSlider->setValue(1);

            imageLabel->setPixmap(createSyntheticMedicalImage(1));
            setStatusLabel(sliceNavigationStatus, "Available", "#2E8B57");
            window.statusBar()->showMessage(QString("Loaded folder with %1 DICOM files").arg(dicomCount));
        }
        else {
            sliceSlider->setMinimum(1);
            sliceSlider->setMaximum(1);
            sliceSlider->setValue(1);

            imageLabel->setText("No DICOM files found");
            setStatusLabel(sliceNavigationStatus, "Locked", "#B03A3A");
            window.statusBar()->showMessage("No DICOM files found in selected folder");
        }
        };

    auto generateImageReport = [&]() {
        if (!imageFolderLoaded || selectedDicomFolderPath.isEmpty()) {
            QMessageBox::warning(
                &window,
                "DICOM folder required",
                "Please load a DICOM folder with at least one .dcm file before generating the report."
            );
            return;
        }

        QString outputPath = QFileDialog::getSaveFileName(
            &window,
            "Save Image Report PDF",
            "Image_Workflow_Report.pdf",
            "PDF files (*.pdf)"
        );

        if (outputPath.isEmpty()) {
            return;
        }

        if (!outputPath.endsWith(".pdf", Qt::CaseInsensitive)) {
            outputPath += ".pdf";
        }

        generateImageReportPdf(
            outputPath,
            selectedDicomFolderPath,
            sliceCountValue->text(),
            currentSliceValue->text(),
            imageSizeValue->text(),
            spacingValue->text(),
            patientValue->text(),
            studyValue->text(),
            modalityValue->text(),
            seriesDescriptionValue->text(),
            acquisitionDateValue->text()
        );

        setStatusLabel(imageReportStatus, "Generated", "#2E8B57");

        QMessageBox::information(
            &window,
            "Report generated",
            "The image workflow report was generated successfully."
        );

        window.statusBar()->showMessage("Image report generated successfully");
        };

    auto loadEEGFile = [&]() {
        QString filePath = QFileDialog::getOpenFileName(
            &window,
            "Select EEG File",
            QString(),
            "EEG files (*.edf *.set *.csv *.txt);;All files (*.*)"
        );

        if (filePath.isEmpty()) {
            return;
        }

        QFileInfo fileInfo(filePath);

        selectedEEGFilePath = filePath;
        eegFileLoaded = true;

        eegFilePathLabel->setText(filePath);

        eegFileNameValue->setText(fileInfo.fileName());
        eegFileExtensionValue->setText(fileInfo.suffix().toUpper());
        eegFileSizeValue->setText(QString::number(fileInfo.size() / 1024.0, 'f', 2) + " KB");
        eegLastModifiedValue->setText(fileInfo.lastModified().toString("yyyy-MM-dd HH:mm:ss"));

        eegChannelsValue->setText("Loaded file");
        eegSamplingValue->setText("Requires parser");
        eegDurationValue->setText("Requires parser");
        eegMontageValue->setText("10-20 system / user-defined");
        eegReferenceValue->setText("Requires metadata");

        deltaPowerValue->setText("Requires signal processing");
        thetaPowerValue->setText("Requires signal processing");
        alphaPowerValue->setText("Requires signal processing");
        betaPowerValue->setText("Requires signal processing");
        artifactIndexValue->setText("Requires artifact detection");
        signalQualityValue->setText("Requires quality assessment");

        setStatusLabel(fileLoadedStatus, "Completed", "#2E8B57");
        setStatusLabel(metadataParsingStatus, "Requires parser", "#D9822B");
        setStatusLabel(signalPreviewStatus, "Not implemented", "#D9822B");
        setStatusLabel(preprocessingStatus, "Pending", "#9FB8C3");
        setStatusLabel(metricsStatus, "Pending", "#9FB8C3");
        setStatusLabel(reportStatus, "Available", "#2E8B57");

        eegLabel->setText(
            "EEG file loaded\n\n"
            "Signal preview is not available in this prototype.\n"
            "Metadata and metric placeholders are shown in the right panel.\n\n"
            "Selected file:\n" + fileInfo.fileName()
        );

        generateEEGReportAction->setEnabled(true);
        generateEEGReportButton->setEnabled(true);

        window.statusBar()->showMessage(QString("Loaded EEG file: %1").arg(fileInfo.fileName()));
        };

    auto generateEEGReport = [&]() {
        if (!eegFileLoaded || selectedEEGFilePath.isEmpty()) {
            QMessageBox::warning(
                &window,
                "EEG file required",
                "Please load an EEG file before generating the report."
            );
            return;
        }

        QString outputPath = QFileDialog::getSaveFileName(
            &window,
            "Save EEG Report PDF",
            "EEG_Workflow_Report.pdf",
            "PDF files (*.pdf)"
        );

        if (outputPath.isEmpty()) {
            return;
        }

        if (!outputPath.endsWith(".pdf", Qt::CaseInsensitive)) {
            outputPath += ".pdf";
        }

        generateEEGReportPdf(
            outputPath,
            selectedEEGFilePath,
            eegChannelsValue->text(),
            eegSamplingValue->text(),
            eegDurationValue->text(),
            eegMontageValue->text(),
            eegReferenceValue->text(),
            deltaPowerValue->text(),
            thetaPowerValue->text(),
            alphaPowerValue->text(),
            betaPowerValue->text(),
            artifactIndexValue->text(),
            signalQualityValue->text()
        );

        setStatusLabel(reportStatus, "Generated", "#2E8B57");

        QMessageBox::information(
            &window,
            "Report generated",
            "The EEG workflow report was generated successfully."
        );

        window.statusBar()->showMessage("EEG report generated successfully");
        };

    QObject::connect(openFolderAction, &QAction::triggered, openDicomFolder);
    QObject::connect(openFolderButton, &QPushButton::clicked, openDicomFolder);

    QObject::connect(generateImageReportAction, &QAction::triggered, generateImageReport);
    QObject::connect(generateImageReportButton, &QPushButton::clicked, generateImageReport);

    QObject::connect(openEEGAction, &QAction::triggered, loadEEGFile);
    QObject::connect(loadEEGButton, &QPushButton::clicked, loadEEGFile);

    QObject::connect(generateEEGReportAction, &QAction::triggered, generateEEGReport);
    QObject::connect(generateEEGReportButton, &QPushButton::clicked, generateEEGReport);

    QObject::connect(sliceSlider, &QSlider::valueChanged, [&](int value) {
        currentSliceValue->setText(QString::number(value));
        imageLabel->setPixmap(createSyntheticMedicalImage(value));
        window.statusBar()->showMessage(QString("Showing slice %1").arg(value));
        });

    QObject::connect(mainTabs, &QTabWidget::currentChanged, [&](int index) {
        infoStack->setCurrentIndex(index);

        if (index == 0) {
            infoTitle->setText("Study Information");
            window.statusBar()->showMessage("Imaging View selected");
        }
        else {
            infoTitle->setText("Neurophysiology Information");
            window.statusBar()->showMessage("Neurophysiology View selected");
        }
        });

    QObject::connect(aboutAction, &QAction::triggered, [&]() {
        QMessageBox::information(
            &window,
            "About MedicalInterface",
            "MedicalInterface\n\n"
            "C++/Qt desktop prototype for biomedical software workflows.\n\n"
            "Modules:"
            "- Generic DICOM-oriented imaging workflow"
            "- Image workflow report generation"
            "- Neurophysiology / EEG workflow"
            "- EEG file metadata organization\n"
            "- Color-coded pipeline status tracking\n"
            "- PDF workflow report generation\n\n"
            "No patient data is included.\n"
            "Not intended for diagnostic use."
        );
        });

    QObject::connect(exitAction, &QAction::triggered, &window, &QMainWindow::close);

    window.show();
    return app.exec();
}
