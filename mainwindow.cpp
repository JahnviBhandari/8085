#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "Parser.h"
#include "Program.h"
#include "Emulator.h"

#include <QString>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Default sample program

    ui->codeEditor_3->setPlainText(
        "MVI A,05\n"
        "MOV B,A\n"
        "ADD B"
        );
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnRun_3_clicked()
{
    QString code =
        ui->codeEditor_3->toPlainText();

    Parser parser;

    Program program =
        parser.parseProgram(
            code.toStdString());

    Emulator emulator;

    emulator.execute(program);

    // Registers

    ui->lblA_3->setText(
        QString::number(emulator.cpu.A));

    ui->lblB_3->setText(
        QString::number(emulator.cpu.B));

    ui->lblC_3->setText(
        QString::number(emulator.cpu.C));

    ui->lblD_3->setText(
        QString::number(emulator.cpu.D));

    ui->lblE_3->setText(
        QString::number(emulator.cpu.E));

    ui->lblH_3->setText(
        QString::number(emulator.cpu.H));

    ui->lblL_3->setText(
        QString::number(emulator.cpu.L));

    // Flags

    ui->lblZ_3->setText(
        emulator.cpu.Z ? "1" : "0");

    ui->lblS_3->setText(
        emulator.cpu.S ? "1" : "0");

    ui->lblP_3->setText(
        emulator.cpu.P ? "1" : "0");

    ui->lblCY_3->setText(
        emulator.cpu.CY ? "1" : "0");

    // Output

    ui->outputBox_3->appendPlainText(
        "Program Executed Successfully");

    ui->outputBox_3->appendPlainText(
        "A = " + QString::number(emulator.cpu.A));

    ui->outputBox_3->appendPlainText(
        "B = " + QString::number(emulator.cpu.B));

    ui->outputBox_3->appendPlainText(
        "C = " + QString::number(emulator.cpu.C));

    ui->outputBox_3->appendPlainText(
        "---------------------------");
}

void MainWindow::on_btnReset_3_clicked()
{
    ui->codeEditor_3->clear();

    ui->lblA_3->setText("00");
    ui->lblB_3->setText("00");
    ui->lblC_3->setText("00");
    ui->lblD_3->setText("00");
    ui->lblE_3->setText("00");
    ui->lblH_3->setText("00");
    ui->lblL_3->setText("00");

    ui->lblZ_3->setText("0");
    ui->lblS_3->setText("0");
    ui->lblP_3->setText("0");
    ui->lblCY_3->setText("0");

    ui->outputBox_3->clear();
}
