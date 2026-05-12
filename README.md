# MedicalInterface

A modern **C++ / Qt biomedical desktop prototype** focused on medical imaging and neurophysiology workflows.

The project simulates a lightweight clinical workstation environment with support for:

* DICOM-oriented imaging workflows
* EEG workflow organization
* Metadata visualization
* Pipeline status tracking
* PDF report generation
* Biomedical-oriented UI/UX design

This application was designed as a portfolio-oriented prototype for healthcare software engineering, biomedical imaging systems, and neurophysiology software workflows.

---

# Overview

MedicalInterface was developed to explore how biomedical desktop software can integrate:

* imaging workflow management
* neurophysiology workflow organization
* structured metadata visualization
* report generation
* pipeline-oriented UI design

The project does **not** aim to provide diagnostic functionality.

Instead, it focuses on software architecture, interface organization, workflow consistency, and biomedical software concepts commonly found in healthcare environments.

---

# Main Features

## DICOM Imaging Workflow

* DICOM folder selection
* Recursive `.dcm` file detection
* Synthetic imaging preview
* Slice navigation mockup
* Imaging metadata panel
* Image pipeline status tracking
* Imaging workflow PDF report generation

## EEG Workflow

* EEG file loading
* EEG metadata organization
* Frequency metric placeholders
* EEG pipeline status tracking
* Neurophysiology workflow controls
* EEG workflow PDF report generation

## UI Features

* Modern Qt desktop interface
* Responsive layouts
* Scrollable workflow panels
* Color-coded pipeline states
* Biomedical-inspired visual design
* Split workflow architecture

---

# Technologies

| Technology       | Purpose                           |
| ---------------- | --------------------------------- |
| C++              | Core application logic            |
| Qt Widgets       | Desktop GUI                       |
| Qt Layout System | Responsive UI                     |
| QPainter         | Synthetic medical image rendering |
| QFileDialog      | File system interaction           |
| QPdfWriter       | PDF report generation             |
| QTextDocument    | HTML-based report formatting      |

---

# Project Structure

```text
MedicalInterface.cpp
│
├── Imaging Workflow
│   ├── DICOM folder loading
│   ├── Slice navigation
│   ├── Metadata visualization
│   ├── Imaging pipeline tracking
│   └── PDF report generation
│
├── EEG Workflow
│   ├── EEG file loading
│   ├── Metadata organization
│   ├── Workflow controls
│   ├── Pipeline tracking
│   └── PDF report generation
│
└── UI Layer
    ├── Qt layouts
    ├── Styled widgets
    ├── Workflow tabs
    └── Status monitoring
```

---

# Imaging Workflow Pipeline

```text
Folder Selection
        ↓
DICOM Detection
        ↓
Metadata Organization
        ↓
Image Rendering
        ↓
Slice Navigation
        ↓
PDF Report Generation
```

---

# EEG Workflow Pipeline

```text
EEG File Loading
        ↓
Metadata Parsing
        ↓
Signal Workflow Configuration
        ↓
Frequency Metrics Placeholder
        ↓
Pipeline Status Tracking
        ↓
PDF Report Generation
```

---

# Current Limitations

This project is currently a **software workflow prototype**.

The following features are intentionally not implemented yet:

* real DICOM parsing
* real EEG signal visualization
* PACS integration
* clinical interpretation
* signal processing pipelines
* authentication systems
* database integration

All displayed medical data are placeholders or synthetic examples.

---

# Possible Future Improvements

## Imaging

* Real DICOM parsing using DCMTK or GDCM
* MRI / CT modality detection
* Windowing controls
* Multi-slice thumbnail navigation
* Measurement tools

## EEG

* EDF parser integration
* Real EEG plotting
* FFT visualization
* Spectrogram generation
* Artifact detection pipeline

## Software Engineering

* Modular architecture refactor
* MVC pattern
* Database integration
* Logging system
* Unit testing
* Plugin architecture

---

# Screenshots

## Imaging Workflow

![Imaging Workflow](screenshots/imaging_workflow.png)

## EEG Workflow

![EEG Workflow](screenshots/eeg_workflow.png)

---

# Build Requirements

* Qt 6.x
* C++17 compatible compiler
* Qt Widgets module

Tested with:

* Visual Studio 2022
* Qt Creator
* Windows 11

---

# Disclaimer

This software is a biomedical software engineering prototype created for educational and portfolio purposes.

It is:

* NOT FDA approved
* NOT CE marked
* NOT intended for diagnosis
* NOT intended for clinical deployment

No patient data are included in this project.

---

# Author

Sara Quattrocelli

Biomedical Engineering
C++ | Qt | Medical Imaging | Neurophysiology | AI
