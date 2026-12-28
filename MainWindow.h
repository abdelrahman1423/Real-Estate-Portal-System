#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include "RealEstatePortalSystem.h"

class MainWindow : public QMainWindow {
    Q_OBJECT  // Enables Qt's meta-object features (signals/slots)

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    RealEstatePortalSystem *portal;
    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    
    void setupUI();
    void createActions();

private slots:
    void onLoginClicked();
    void onRegisterClicked();
    void onViewPropertiesClicked();
};

#endif // MAINWINDOW_H
