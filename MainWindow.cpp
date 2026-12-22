#include "MainWindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include <QRadioButton>
#include <QFont>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui_(std::make_unique<Ui::MainWindow>()) {
    ui_->setupUi(this);
    setStyleSheet(QStringLiteral(
        "QMainWindow, QWidget#centralwidget { background: #101827; }"
        "QRadioButton { color: #e2e8f0; background: #1b2738; border: 1px solid #344256;"
        " border-radius: 10px; padding: 10px 14px; spacing: 9px; font-size: 13px; }"
        "QRadioButton:hover { background: #263449; border-color: #64748b; }"
        "QRadioButton::indicator { width: 16px; height: 16px; border-radius: 8px;"
        " border: 2px solid #94a3b8; background: #101827; }"
        "QRadioButton::indicator:checked { border-color: #38bdf8; background: #38bdf8; }"
        "QPushButton { color: #e2e8f0; background: #1b2738; border: 1px solid #344256;"
        " border-radius: 10px; padding: 9px 16px; font-size: 13px; font-weight: 600; }"
        "QPushButton:hover { background: #263449; border-color: #64748b; }"
        "QPushButton:checked { color: #ecfeff; background: #075985; border-color: #38bdf8; }"));
    ui_->gameWidget->setModel(&model_);
    controller_ = std::make_unique<GameController>(model_, *ui_->gameWidget);
    connect(ui_->invertedControlsRadio, &QRadioButton::toggled,
            controller_.get(), &GameController::setInvertedControls);
    connect(ui_->gravityButton, &QPushButton::toggled,
        controller_.get(), &GameController::setInvertedGravity);
    connect(ui_->gravityButton, &QPushButton::toggled, this, [this](bool Gravity) {
        ui_->gravityButton->setText(Gravity ? QStringLiteral("Нормальная гравитация") : QStringLiteral("Инвертированная гравитация"));
    });

    connect(ui_->pauseButton, &QPushButton::toggled,
            controller_.get(), &GameController::setManualPaused);
    connect(ui_->pauseButton, &QPushButton::toggled, this, [this](bool paused) {
        ui_->pauseButton->setText(paused ? QStringLiteral("Продолжить") : QStringLiteral("Пауза"));
    });
    connect(controller_.get(), &GameController::manualPauseChanged,
            ui_->pauseButton, &QPushButton::setChecked);
    ui_->gameWidget->setFocus();
}

MainWindow::~MainWindow() = default;
