/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_root;
    QTabWidget *tabWidget;
    QWidget *tabGroups;
    QVBoxLayout *vl_groups;
    QHBoxLayout *hl_groups_input;
    QLineEdit *leGroupCode;
    QPushButton *btnAddGroup;
    QPushButton *btnDeleteGroup;
    QTableView *tvGroups;
    QWidget *tabStudents;
    QVBoxLayout *vl_students;
    QGroupBox *gb_add_student;
    QHBoxLayout *hl_add_student;
    QLineEdit *leRecordBook;
    QLineEdit *leStudentName;
    QComboBox *cbStudentGroup;
    QPushButton *btnAddStudent;
    QHBoxLayout *hl_student_actions;
    QPushButton *btnExpelStudent;
    QComboBox *cbTransferToGroup;
    QPushButton *btnTransferStudent;
    QTableView *tvStudents;
    QWidget *tabDisciplines;
    QVBoxLayout *vl_disciplines;
    QHBoxLayout *hl_disc_input;
    QLineEdit *leDisciplineName;
    QPushButton *btnAddDiscipline;
    QPushButton *btnDeleteDiscipline;
    QTableView *tvDisciplines;
    QWidget *tabGrades;
    QVBoxLayout *vl_grades;
    QHBoxLayout *hl_grade_input;
    QComboBox *cbGradeStudent;
    QComboBox *cbGradeDiscipline;
    QSpinBox *spinGrade;
    QDateEdit *dateGrade;
    QPushButton *btnAddGrade;
    QPushButton *btnDeleteGrade;
    QTableView *tvGrades;
    QWidget *tabReports;
    QVBoxLayout *vl_reports;
    QGroupBox *gb_student_avg;
    QHBoxLayout *hboxLayout;
    QComboBox *cbReportStudent;
    QPushButton *btnReportStudentAvg;
    QGroupBox *gb_group_avg;
    QHBoxLayout *hboxLayout1;
    QComboBox *cbReportGroup;
    QPushButton *btnReportGroupAvg;
    QGroupBox *gb_underperform;
    QHBoxLayout *hboxLayout2;
    QSpinBox *spinUnderThreshold;
    QPushButton *btnReportUnderperform;
    QPlainTextEdit *txtReport;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(980, 720);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_root = new QVBoxLayout(centralwidget);
        verticalLayout_root->setObjectName("verticalLayout_root");
        tabWidget = new QTabWidget(centralwidget);
        tabWidget->setObjectName("tabWidget");
        tabWidget->setTabPosition(QTabWidget::North);
        tabGroups = new QWidget();
        tabGroups->setObjectName("tabGroups");
        vl_groups = new QVBoxLayout(tabGroups);
        vl_groups->setObjectName("vl_groups");
        hl_groups_input = new QHBoxLayout();
        hl_groups_input->setObjectName("hl_groups_input");
        leGroupCode = new QLineEdit(tabGroups);
        leGroupCode->setObjectName("leGroupCode");

        hl_groups_input->addWidget(leGroupCode);

        btnAddGroup = new QPushButton(tabGroups);
        btnAddGroup->setObjectName("btnAddGroup");

        hl_groups_input->addWidget(btnAddGroup);

        btnDeleteGroup = new QPushButton(tabGroups);
        btnDeleteGroup->setObjectName("btnDeleteGroup");

        hl_groups_input->addWidget(btnDeleteGroup);


        vl_groups->addLayout(hl_groups_input);

        tvGroups = new QTableView(tabGroups);
        tvGroups->setObjectName("tvGroups");

        vl_groups->addWidget(tvGroups);

        tabWidget->addTab(tabGroups, QString());
        tabStudents = new QWidget();
        tabStudents->setObjectName("tabStudents");
        vl_students = new QVBoxLayout(tabStudents);
        vl_students->setObjectName("vl_students");
        gb_add_student = new QGroupBox(tabStudents);
        gb_add_student->setObjectName("gb_add_student");
        hl_add_student = new QHBoxLayout(gb_add_student);
        hl_add_student->setObjectName("hl_add_student");
        leRecordBook = new QLineEdit(gb_add_student);
        leRecordBook->setObjectName("leRecordBook");

        hl_add_student->addWidget(leRecordBook);

        leStudentName = new QLineEdit(gb_add_student);
        leStudentName->setObjectName("leStudentName");

        hl_add_student->addWidget(leStudentName);

        cbStudentGroup = new QComboBox(gb_add_student);
        cbStudentGroup->setObjectName("cbStudentGroup");

        hl_add_student->addWidget(cbStudentGroup);

        btnAddStudent = new QPushButton(gb_add_student);
        btnAddStudent->setObjectName("btnAddStudent");

        hl_add_student->addWidget(btnAddStudent);


        vl_students->addWidget(gb_add_student);

        hl_student_actions = new QHBoxLayout();
        hl_student_actions->setObjectName("hl_student_actions");
        btnExpelStudent = new QPushButton(tabStudents);
        btnExpelStudent->setObjectName("btnExpelStudent");

        hl_student_actions->addWidget(btnExpelStudent);

        cbTransferToGroup = new QComboBox(tabStudents);
        cbTransferToGroup->setObjectName("cbTransferToGroup");

        hl_student_actions->addWidget(cbTransferToGroup);

        btnTransferStudent = new QPushButton(tabStudents);
        btnTransferStudent->setObjectName("btnTransferStudent");

        hl_student_actions->addWidget(btnTransferStudent);


        vl_students->addLayout(hl_student_actions);

        tvStudents = new QTableView(tabStudents);
        tvStudents->setObjectName("tvStudents");

        vl_students->addWidget(tvStudents);

        tabWidget->addTab(tabStudents, QString());
        tabDisciplines = new QWidget();
        tabDisciplines->setObjectName("tabDisciplines");
        vl_disciplines = new QVBoxLayout(tabDisciplines);
        vl_disciplines->setObjectName("vl_disciplines");
        hl_disc_input = new QHBoxLayout();
        hl_disc_input->setObjectName("hl_disc_input");
        leDisciplineName = new QLineEdit(tabDisciplines);
        leDisciplineName->setObjectName("leDisciplineName");

        hl_disc_input->addWidget(leDisciplineName);

        btnAddDiscipline = new QPushButton(tabDisciplines);
        btnAddDiscipline->setObjectName("btnAddDiscipline");

        hl_disc_input->addWidget(btnAddDiscipline);

        btnDeleteDiscipline = new QPushButton(tabDisciplines);
        btnDeleteDiscipline->setObjectName("btnDeleteDiscipline");

        hl_disc_input->addWidget(btnDeleteDiscipline);


        vl_disciplines->addLayout(hl_disc_input);

        tvDisciplines = new QTableView(tabDisciplines);
        tvDisciplines->setObjectName("tvDisciplines");

        vl_disciplines->addWidget(tvDisciplines);

        tabWidget->addTab(tabDisciplines, QString());
        tabGrades = new QWidget();
        tabGrades->setObjectName("tabGrades");
        vl_grades = new QVBoxLayout(tabGrades);
        vl_grades->setObjectName("vl_grades");
        hl_grade_input = new QHBoxLayout();
        hl_grade_input->setObjectName("hl_grade_input");
        cbGradeStudent = new QComboBox(tabGrades);
        cbGradeStudent->setObjectName("cbGradeStudent");

        hl_grade_input->addWidget(cbGradeStudent);

        cbGradeDiscipline = new QComboBox(tabGrades);
        cbGradeDiscipline->setObjectName("cbGradeDiscipline");

        hl_grade_input->addWidget(cbGradeDiscipline);

        spinGrade = new QSpinBox(tabGrades);
        spinGrade->setObjectName("spinGrade");
        spinGrade->setMaximum(100);
        spinGrade->setMinimum(0);
        spinGrade->setValue(60);

        hl_grade_input->addWidget(spinGrade);

        dateGrade = new QDateEdit(tabGrades);
        dateGrade->setObjectName("dateGrade");
        dateGrade->setCalendarPopup(true);

        hl_grade_input->addWidget(dateGrade);

        btnAddGrade = new QPushButton(tabGrades);
        btnAddGrade->setObjectName("btnAddGrade");

        hl_grade_input->addWidget(btnAddGrade);

        btnDeleteGrade = new QPushButton(tabGrades);
        btnDeleteGrade->setObjectName("btnDeleteGrade");

        hl_grade_input->addWidget(btnDeleteGrade);


        vl_grades->addLayout(hl_grade_input);

        tvGrades = new QTableView(tabGrades);
        tvGrades->setObjectName("tvGrades");

        vl_grades->addWidget(tvGrades);

        tabWidget->addTab(tabGrades, QString());
        tabReports = new QWidget();
        tabReports->setObjectName("tabReports");
        vl_reports = new QVBoxLayout(tabReports);
        vl_reports->setObjectName("vl_reports");
        gb_student_avg = new QGroupBox(tabReports);
        gb_student_avg->setObjectName("gb_student_avg");
        hboxLayout = new QHBoxLayout(gb_student_avg);
        hboxLayout->setObjectName("hboxLayout");
        cbReportStudent = new QComboBox(gb_student_avg);
        cbReportStudent->setObjectName("cbReportStudent");

        hboxLayout->addWidget(cbReportStudent);

        btnReportStudentAvg = new QPushButton(gb_student_avg);
        btnReportStudentAvg->setObjectName("btnReportStudentAvg");

        hboxLayout->addWidget(btnReportStudentAvg);


        vl_reports->addWidget(gb_student_avg);

        gb_group_avg = new QGroupBox(tabReports);
        gb_group_avg->setObjectName("gb_group_avg");
        hboxLayout1 = new QHBoxLayout(gb_group_avg);
        hboxLayout1->setObjectName("hboxLayout1");
        cbReportGroup = new QComboBox(gb_group_avg);
        cbReportGroup->setObjectName("cbReportGroup");

        hboxLayout1->addWidget(cbReportGroup);

        btnReportGroupAvg = new QPushButton(gb_group_avg);
        btnReportGroupAvg->setObjectName("btnReportGroupAvg");

        hboxLayout1->addWidget(btnReportGroupAvg);


        vl_reports->addWidget(gb_group_avg);

        gb_underperform = new QGroupBox(tabReports);
        gb_underperform->setObjectName("gb_underperform");
        hboxLayout2 = new QHBoxLayout(gb_underperform);
        hboxLayout2->setObjectName("hboxLayout2");
        spinUnderThreshold = new QSpinBox(gb_underperform);
        spinUnderThreshold->setObjectName("spinUnderThreshold");
        spinUnderThreshold->setMinimum(0);
        spinUnderThreshold->setMaximum(100);
        spinUnderThreshold->setValue(60);

        hboxLayout2->addWidget(spinUnderThreshold);

        btnReportUnderperform = new QPushButton(gb_underperform);
        btnReportUnderperform->setObjectName("btnReportUnderperform");

        hboxLayout2->addWidget(btnReportUnderperform);


        vl_reports->addWidget(gb_underperform);

        txtReport = new QPlainTextEdit(tabReports);
        txtReport->setObjectName("txtReport");
        txtReport->setReadOnly(true);

        vl_reports->addWidget(txtReport);

        tabWidget->addTab(tabReports, QString());

        verticalLayout_root->addWidget(tabWidget);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\224\320\265\320\272\320\260\320\275\320\260\321\202 \342\200\224 \320\236\320\261\320\273\321\226\320\272 \321\201\321\202\321\203\320\264\320\265\320\275\321\202\321\226\320\262 \321\202\320\260 \321\203\321\201\320\277\321\226\321\210\320\275\320\276\321\201\321\202\321\226", nullptr));
        leGroupCode->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\250\320\270\321\204\321\200 \320\263\321\200\321\203\320\277\320\270 (\320\275\320\260\320\277\321\200. \320\232\320\235-23)", nullptr));
        btnAddGroup->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\264\320\260\321\202\320\270 \320\263\321\200\321\203\320\277\321\203", nullptr));
        btnDeleteGroup->setText(QCoreApplication::translate("MainWindow", "\320\222\320\270\320\264\320\260\320\273\320\270\321\202\320\270 \320\262\320\270\320\261\321\200\320\260\320\275\321\203", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabGroups), QCoreApplication::translate("MainWindow", "\320\223\321\200\321\203\320\277\320\270", nullptr));
        gb_add_student->setTitle(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\264\320\260\320\262\320\260\320\275\320\275\321\217 \321\201\321\202\321\203\320\264\320\265\320\275\321\202\320\260", nullptr));
        leRecordBook->setPlaceholderText(QCoreApplication::translate("MainWindow", "\342\204\226 \320\267\320\260\320\273\321\226\320\272\320\276\320\262\320\276\321\227", nullptr));
        leStudentName->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\237\320\206\320\221", nullptr));
        btnAddStudent->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\264\320\260\321\202\320\270", nullptr));
        btnExpelStudent->setText(QCoreApplication::translate("MainWindow", "\320\222\321\226\320\264\321\200\320\260\321\205\321\203\320\262\320\260\321\202\320\270 (\320\277\320\276\320\274\321\226\321\202\320\270\321\202\320\270 \320\275\320\265\320\260\320\272\321\202\320\270\320\262\320\275\320\270\320\274)", nullptr));
        btnTransferStudent->setText(QCoreApplication::translate("MainWindow", "\320\237\320\265\321\200\320\265\320\262\320\265\321\201\321\202\320\270 \320\264\320\276 \320\263\321\200\321\203\320\277\320\270", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabStudents), QCoreApplication::translate("MainWindow", "\320\241\321\202\321\203\320\264\320\265\320\275\321\202\320\270", nullptr));
        leDisciplineName->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\267\320\262\320\260 \320\264\320\270\321\201\321\206\320\270\320\277\320\273\321\226\320\275\320\270", nullptr));
        btnAddDiscipline->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\264\320\260\321\202\320\270", nullptr));
        btnDeleteDiscipline->setText(QCoreApplication::translate("MainWindow", "\320\222\320\270\320\264\320\260\320\273\320\270\321\202\320\270 \320\262\320\270\320\261\321\200\320\260\320\275\321\203", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabDisciplines), QCoreApplication::translate("MainWindow", "\320\224\320\270\321\201\321\206\320\270\320\277\320\273\321\226\320\275\320\270", nullptr));
        btnAddGrade->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\264\320\260\321\202\320\270 \320\276\321\206\321\226\320\275\320\272\321\203", nullptr));
        btnDeleteGrade->setText(QCoreApplication::translate("MainWindow", "\320\222\320\270\320\264\320\260\320\273\320\270\321\202\320\270 \320\262\320\270\320\261\321\200\320\260\320\275\321\203", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabGrades), QCoreApplication::translate("MainWindow", "\320\236\321\206\321\226\320\275\320\272\320\270", nullptr));
        gb_student_avg->setTitle(QCoreApplication::translate("MainWindow", "\320\241\320\265\321\200\320\265\320\264\320\275\321\217 \321\203\321\201\320\277\321\226\321\210\320\275\321\226\321\201\321\202\321\214 \321\201\321\202\321\203\320\264\320\265\320\275\321\202\320\260", nullptr));
        btnReportStudentAvg->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\321\207\320\270\321\201\320\273\320\270\321\202\320\270", nullptr));
        gb_group_avg->setTitle(QCoreApplication::translate("MainWindow", "\320\241\320\265\321\200\320\265\320\264\320\275\321\217 \321\203\321\201\320\277\321\226\321\210\320\275\321\226\321\201\321\202\321\214 \320\263\321\200\321\203\320\277\320\270", nullptr));
        btnReportGroupAvg->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\321\207\320\270\321\201\320\273\320\270\321\202\320\270", nullptr));
        gb_underperform->setTitle(QCoreApplication::translate("MainWindow", "\320\235\320\265\320\262\321\201\321\202\320\270\320\263\320\260\321\216\321\207\321\226", nullptr));
        btnReportUnderperform->setText(QCoreApplication::translate("MainWindow", "\320\241\321\204\320\276\321\200\320\274\321\203\320\262\320\260\321\202\320\270 \321\201\320\277\320\270\321\201\320\276\320\272", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabReports), QCoreApplication::translate("MainWindow", "\320\227\320\262\321\226\321\202\320\270", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
