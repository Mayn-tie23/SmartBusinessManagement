#pragma once

#pragma once

#include <QWidget>
#include <QString>

class DemoWindow : public QWidget {
public:
    explicit DemoWindow(
        const QString& section,
        QWidget* parent = nullptr
    );
};
