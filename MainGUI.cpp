
#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>

#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QWidget menu;
    menu.setWindowTitle("Smart Business Management");
    menu.resize(450, 300);

    auto* layout = new QVBoxLayout(&menu);

    auto* title = new QLabel(
        "Smart Business Management", &menu);
    title->setAlignment(Qt::AlignCenter);

    auto* inputButton = new QPushButton("INPUT", &menu);
    auto* outputButton = new QPushButton("OUTPUT", &menu);

    layout->addWidget(title);
    layout->addWidget(inputButton);
    layout->addWidget(outputButton);

    QObject::connect(inputButton, &QPushButton::clicked,
        [&]() {
            auto* window = new MainWindow(false);
            window->setAttribute(Qt::WA_DeleteOnClose);
            window->show();
        });

    QObject::connect(outputButton, &QPushButton::clicked,
        [&]() {
            auto* window = new MainWindow(true);
            window->setAttribute(Qt::WA_DeleteOnClose);
            window->show();
        });

    menu.show();
    return app.exec();
}
