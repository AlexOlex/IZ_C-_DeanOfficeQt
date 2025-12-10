//mainwindow.h
#pragma once
#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlRelationalTableModel>
#include <QComboBox>
#include <QTableView>
#include <QPlainTextEdit>
#include <QSpinBox>
#include <QDateEdit>
#include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow* ui;
    QSqlDatabase db;

    // Моделі
    QSqlTableModel* modelGroups = nullptr;
    QSqlTableModel* modelStudents = nullptr;          // фільтр is_active=1
    QSqlTableModel* modelDisciplines = nullptr;
    QSqlRelationalTableModel* modelGrades = nullptr;  // з відношеннями

    // Допоміжні заповнювачі комбо
    void populateGroupsCombos();
    void populateStudentsCombo();
    void populateDisciplinesCombo();

    void setupDatabase();
    void setupModelsAndViews();
    void refreshAll();

    // Утиліти вибору
    int currentSelectedId(QTableView* tv, const QString& idFieldName) const;

private slots:
    // Групи
    void on_btnAddGroup_clicked();
    void on_btnDeleteGroup_clicked();

    // Студенти
    void on_btnAddStudent_clicked();
    void on_btnExpelStudent_clicked();
    void on_btnTransferStudent_clicked();

    // Дисципліни
    void on_btnAddDiscipline_clicked();
    void on_btnDeleteDiscipline_clicked();

    // Оцінки
    void on_btnAddGrade_clicked();
    void on_btnDeleteGrade_clicked();

    // Звіти
    void on_btnReportStudentAvg_clicked();
    void on_btnReportGroupAvg_clicked();
    void on_btnReportUnderperform_clicked();
};
