#pragma once

#include "controller/GameController.h"
#include "model/GameModel.h"
#include <QMainWindow>
#include <memory>

namespace Ui {
class MainWindow;
}

class MainWindow final : public QMainWindow {
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    std::unique_ptr<Ui::MainWindow> ui_;
    GameModel model_;
    std::unique_ptr<GameController> controller_;
};
