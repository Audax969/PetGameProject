#include "MainWindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include <QRadioButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui_(std::make_unique<Ui::MainWindow>()) {
    ui_->setupUi(this);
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
