//mainwindow.cpp
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QSqlRelation>
#include <QSqlQueryModel>
#include <QMessageBox>
#include <QDate>
#include <QDebug>
#include <QSqlRelationalDelegate>

// ----------------------------- Конструктор/деструктор -----------------------------
MainWindow::MainWindow(QWidget* parent)
	: QMainWindow(parent), ui(new Ui::MainWindow) {
	ui->setupUi(this);
	setupDatabase();
	setupModelsAndViews();
	refreshAll();
}

MainWindow::~MainWindow() {
	delete ui;
}

// ----------------------------- Ініціалізація БД -----------------------------
void MainWindow::setupDatabase() {
	db = QSqlDatabase::addDatabase("QSQLITE");
	db.setDatabaseName("deanoffice.db");
	if (!db.open()) {
		QMessageBox::critical(this, "Помилка БД", db.lastError().text());
		return;
	}

	QSqlQuery q;
	q.exec("PRAGMA foreign_keys = ON;");

	// Таблиці
	if (!q.exec(
		"CREATE TABLE IF NOT EXISTS Groups ("
		"  group_id   INTEGER PRIMARY KEY AUTOINCREMENT,"
		"  code       TEXT UNIQUE NOT NULL"
		");"
	)) qDebug() << q.lastError().text();

	if (!q.exec(
		"CREATE TABLE IF NOT EXISTS Students ("
		"  student_id   INTEGER PRIMARY KEY AUTOINCREMENT,"
		"  record_book  TEXT UNIQUE NOT NULL,"
		"  full_name    TEXT NOT NULL,"
		"  group_id     INTEGER,"
		"  is_active    INTEGER NOT NULL DEFAULT 1 CHECK(is_active IN (0,1)),"
		"  FOREIGN KEY(group_id) REFERENCES Groups(group_id) ON UPDATE CASCADE"
		");"
	)) qDebug() << q.lastError().text();

	if (!q.exec(
		"CREATE TABLE IF NOT EXISTS Disciplines ("
		"  discipline_id INTEGER PRIMARY KEY AUTOINCREMENT,"
		"  name          TEXT UNIQUE NOT NULL"
		");"
	)) qDebug() << q.lastError().text();

	if (!q.exec(
		"CREATE TABLE IF NOT EXISTS Grades ("
		"  grade_id      INTEGER PRIMARY KEY AUTOINCREMENT,"
		"  student_id    INTEGER NOT NULL,"
		"  discipline_id INTEGER NOT NULL,"
		"  grade         INTEGER NOT NULL CHECK(grade BETWEEN 0 AND 100),"
		"  date          TEXT NOT NULL,"
		"  FOREIGN KEY(student_id) REFERENCES Students(student_id) ON DELETE CASCADE,"
		"  FOREIGN KEY(discipline_id) REFERENCES Disciplines(discipline_id) ON DELETE CASCADE"
		");"
	)) qDebug() << q.lastError().text();

	// Індекси для швидкості
	q.exec("CREATE INDEX IF NOT EXISTS idx_students_group ON Students(group_id);");
	q.exec("CREATE INDEX IF NOT EXISTS idx_grades_student ON Grades(student_id);");
	q.exec("CREATE INDEX IF NOT EXISTS idx_grades_discipline ON Grades(discipline_id);");
}

// ----------------------------- Моделі/представлення -----------------------------
void MainWindow::setupModelsAndViews() {
	// Groups
	modelGroups = new QSqlTableModel(this, db);
	modelGroups->setTable("Groups");
	modelGroups->setEditStrategy(QSqlTableModel::OnFieldChange);
	modelGroups->select();
	ui->tvGroups->setModel(modelGroups);
	ui->tvGroups->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tvGroups->setSelectionMode(QAbstractItemView::SingleSelection);
	ui->tvGroups->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked);

	// Students (лише активні)
	modelStudents = new QSqlTableModel(this, db);
	modelStudents->setTable("Students");
	modelStudents->setEditStrategy(QSqlTableModel::OnFieldChange);
	modelStudents->setFilter("is_active = 1");
	modelStudents->select();
	ui->tvStudents->setModel(modelStudents);
	ui->tvStudents->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tvStudents->setSelectionMode(QAbstractItemView::SingleSelection);
	ui->tvStudents->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked);

	// Disciplines
	modelDisciplines = new QSqlTableModel(this, db);
	modelDisciplines->setTable("Disciplines");
	modelDisciplines->setEditStrategy(QSqlTableModel::OnFieldChange);
	modelDisciplines->select();
	ui->tvDisciplines->setModel(modelDisciplines);
	ui->tvDisciplines->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tvDisciplines->setSelectionMode(QAbstractItemView::SingleSelection);
	ui->tvDisciplines->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked);

	// Grades з реляційними полями
	modelGrades = new QSqlRelationalTableModel(this, db);
	modelGrades->setTable("Grades");
	modelGrades->setEditStrategy(QSqlTableModel::OnFieldChange);
	modelGrades->setRelation(modelGrades->fieldIndex("student_id"), QSqlRelation("Students", "student_id", "full_name"));
	modelGrades->setRelation(modelGrades->fieldIndex("discipline_id"), QSqlRelation("Disciplines", "discipline_id", "name"));
	modelGrades->select();
	ui->tvGrades->setModel(modelGrades);
	ui->tvGrades->setItemDelegate(new QSqlRelationalDelegate(ui->tvGrades));
	ui->tvGrades->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tvGrades->setSelectionMode(QAbstractItemView::SingleSelection);
	ui->tvGrades->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked);

	// Спіни/дати
	ui->spinGrade->setRange(0, 100);
	ui->dateGrade->setDate(QDate::currentDate());
}

// ----------------------------- Допоміжні -----------------------------
void MainWindow::populateGroupsCombos() {
	// Заповнення комбо для призначення/переведення груп
	ui->cbStudentGroup->clear();
	ui->cbTransferToGroup->clear();
	QSqlQuery q("SELECT group_id, code FROM Groups ORDER BY code ASC");
	while (q.next()) {
		int id = q.value(0).toInt();
		QString code = q.value(1).toString();
		ui->cbStudentGroup->addItem(code, id);
		ui->cbTransferToGroup->addItem(code, id);
	}

	// Для звіту середньої успішності групи
	ui->cbReportGroup->clear();
	QSqlQuery q2("SELECT group_id, code FROM Groups ORDER BY code ASC");
	while (q2.next()) {
		ui->cbReportGroup->addItem(q2.value(1).toString(), q2.value(0).toInt());
	}
}

void MainWindow::populateStudentsCombo() {
	ui->cbGradeStudent->clear();
	ui->cbReportStudent->clear();
	QSqlQuery q("SELECT student_id, full_name FROM Students WHERE is_active=1 ORDER BY full_name ASC");
	while (q.next()) {
		ui->cbGradeStudent->addItem(q.value(1).toString(), q.value(0).toInt());
		ui->cbReportStudent->addItem(q.value(1).toString(), q.value(0).toInt());
	}
}

void MainWindow::populateDisciplinesCombo() {
	ui->cbGradeDiscipline->clear();
	QSqlQuery q("SELECT discipline_id, name FROM Disciplines ORDER BY name ASC");
	while (q.next()) {
		ui->cbGradeDiscipline->addItem(q.value(1).toString(), q.value(0).toInt());
	}
}

void MainWindow::refreshAll() {
	if (modelGroups) modelGroups->select();
	if (modelStudents) { modelStudents->setFilter("is_active = 1"); modelStudents->select(); }
	if (modelDisciplines) modelDisciplines->select();
	if (modelGrades) modelGrades->select();
	populateGroupsCombos();
	populateStudentsCombo();
	populateDisciplinesCombo();
}

int MainWindow::currentSelectedId(QTableView* tv, const QString& idFieldName) const {
	auto* m = qobject_cast<QSqlTableModel*>(tv->model());
	if (!m) return -1;
	QModelIndex idx = tv->currentIndex();
	if (!idx.isValid()) return -1;
	int row = idx.row();
	int idCol = m->fieldIndex(idFieldName);
	return m->record(row).value(idCol).toInt();
}

// ----------------------------- Групи -----------------------------
void MainWindow::on_btnAddGroup_clicked() {
	QString code = ui->leGroupCode->text().trimmed();
	if (code.isEmpty()) {
		QMessageBox::warning(this, "Валідація", "Введіть шифр групи.");
		return;
	}
	QSqlQuery q;
	q.prepare("INSERT INTO Groups(code) VALUES(?)");
	q.addBindValue(code);
	if (!q.exec()) {
		QMessageBox::warning(this, "Помилка", q.lastError().text());
		return;
	}
	ui->leGroupCode->clear();
	refreshAll();
}

void MainWindow::on_btnDeleteGroup_clicked() {
	int groupId = currentSelectedId(ui->tvGroups, "group_id");
	if (groupId < 0) {
		QMessageBox::information(this, "title", "Information");//(this, "Вибір", "Оберіть групу у таблиці.");
		return;
	}
	// Перевірка наявності студентів у групі
	QSqlQuery qc;
	qc.prepare("SELECT COUNT(*) FROM Students WHERE group_id=? AND is_active=1");
	qc.addBindValue(groupId);
	qc.exec(); qc.next();
	if (qc.value(0).toInt() > 0) {
		QMessageBox::warning(this, "Обмеження", "Не можна видалити групу, доки у ній є активні студенти.");
		return;
	}
	QSqlQuery q;
	q.prepare("DELETE FROM Groups WHERE group_id=?");
	q.addBindValue(groupId);
	if (!q.exec()) {
		QMessageBox::warning(this, "Помилка", q.lastError().text());
		return;
	}
	refreshAll();
}

// ----------------------------- Студенти -----------------------------
void MainWindow::on_btnAddStudent_clicked() {
	QString record = ui->leRecordBook->text().trimmed();
	QString name = ui->leStudentName->text().trimmed();
	int groupId = ui->cbStudentGroup->currentData().toInt();

	if (record.isEmpty() || name.isEmpty()) {
		QMessageBox::warning(this, "Валідація", "Введіть номер залікової та ПІБ.");
		return;
	}
	QSqlQuery q;
	q.prepare("INSERT INTO Students(record_book, full_name, group_id, is_active) VALUES(?,?,?,1)");
	q.addBindValue(record);
	q.addBindValue(name);
	q.addBindValue(groupId);
	if (!q.exec()) {
		QMessageBox::warning(this, "Помилка", q.lastError().text());
		return;
	}
	ui->leRecordBook->clear();
	ui->leStudentName->clear();
	refreshAll();
}

void MainWindow::on_btnExpelStudent_clicked() {
	int studentId = currentSelectedId(ui->tvStudents, "student_id");
	if (studentId < 0) {
		QMessageBox::information(this, "title", "Information");//(this, "Вибір", "Оберіть студента у таблиці.");
		return;
	}
	QSqlQuery q;
	q.prepare("UPDATE Students SET is_active=0 WHERE student_id=?");
	q.addBindValue(studentId);
	if (!q.exec()) {
		QMessageBox::warning(this, "Помилка", q.lastError().text());
		return;
	}
	refreshAll();
}

void MainWindow::on_btnTransferStudent_clicked() {
	int studentId = currentSelectedId(ui->tvStudents, "student_id");
	if (studentId < 0) {
		QMessageBox::information(this, "title", "Information");//(this, "Вибір", "Оберіть студента у таблиці для переведення.");
		return;
	}
	int newGroupId = ui->cbTransferToGroup->currentData().toInt();
	QSqlQuery q;
	q.prepare("UPDATE Students SET group_id=? WHERE student_id=?");
	q.addBindValue(newGroupId);
	q.addBindValue(studentId);
	if (!q.exec()) {
		QMessageBox::warning(this, "Помилка", q.lastError().text());
		return;
	}
	refreshAll();
}

// ----------------------------- Дисципліни -----------------------------
void MainWindow::on_btnAddDiscipline_clicked() {
	QString name = ui->leDisciplineName->text().trimmed();
	if (name.isEmpty()) {
		QMessageBox::warning(this, "Валідація", "Введіть назву дисципліни.");
		return;
	}
	QSqlQuery q;
	q.prepare("INSERT INTO Disciplines(name) VALUES(?)");
	q.addBindValue(name);
	if (!q.exec()) {
		QMessageBox::warning(this, "Помилка", q.lastError().text());
		return;
	}
	ui->leDisciplineName->clear();
	refreshAll();
}

void MainWindow::on_btnDeleteDiscipline_clicked() {
	int id = currentSelectedId(ui->tvDisciplines, "discipline_id");
	if (id < 0) {
		QMessageBox::information(this, "title", "Information");//(this, "Вибір", "Оберіть дисципліну у таблиці.");
		return;
	}
	QSqlQuery q;
	q.prepare("DELETE FROM Disciplines WHERE discipline_id=?");
	q.addBindValue(id);
	if (!q.exec()) {
		QMessageBox::warning(this, "Помилка", q.lastError().text());
		return;
	}
	refreshAll();
}

// ----------------------------- Оцінки -----------------------------
void MainWindow::on_btnAddGrade_clicked() {
	int studentId = ui->cbGradeStudent->currentData().toInt();
	int disciplineId = ui->cbGradeDiscipline->currentData().toInt();
	int grade = ui->spinGrade->value();
	QString date = ui->dateGrade->date().toString("yyyy-MM-dd");

	QSqlQuery q;
	q.prepare("INSERT INTO Grades(student_id, discipline_id, grade, date) VALUES(?,?,?,?)");
	q.addBindValue(studentId);
	q.addBindValue(disciplineId);
	q.addBindValue(grade);
	q.addBindValue(date);
	if (!q.exec()) {
		QMessageBox::warning(this, "Помилка", q.lastError().text());
		return;
	}
	refreshAll();
}

void MainWindow::on_btnDeleteGrade_clicked() {
	// Видалення за вибраним рядком у таблиці оцінок
	auto* m = qobject_cast<QSqlTableModel*>(ui->tvGrades->model());
	if (!m) return;
	QModelIndex idx = ui->tvGrades->currentIndex();
	if (!idx.isValid()) {
		QMessageBox::information(this, "Вибір", "Оберіть оцінку у таблиці.");
		return;
	}
	int row = idx.row();
	int idCol = m->fieldIndex("grade_id");
	int gradeId = m->record(row).value(idCol).toInt();

	QSqlQuery q;
	q.prepare("DELETE FROM Grades WHERE grade_id=?");
	q.addBindValue(gradeId);
	if (!q.exec()) {
		QMessageBox::warning(this, "Помилка", q.lastError().text());
		return;
	}
	refreshAll();
}

// ----------------------------- Звіти -----------------------------
void MainWindow::on_btnReportStudentAvg_clicked() {
	int studentId = ui->cbReportStudent->currentData().toInt();
	QSqlQuery q;
	q.prepare("SELECT AVG(grade) FROM Grades WHERE student_id=?");
	q.addBindValue(studentId);
	if (!q.exec() || !q.next()) {
		QMessageBox::warning(this, "Помилка", q.lastError().text());
		return;
	}
	double avg = q.value(0).toDouble();
	ui->txtReport->appendPlainText(
		QString("Середня успішність студента: %1").arg(avg, 0, 'f', 2)
	);
}

void MainWindow::on_btnReportGroupAvg_clicked() {
	int groupId = ui->cbReportGroup->currentData().toInt();
	QSqlQuery q(
		"SELECT AVG(grade) "
		"FROM Grades g "
		"JOIN Students s ON s.student_id=g.student_id "
		"WHERE s.group_id=? AND s.is_active=1"
	);
	q.addBindValue(groupId);
	if (!q.exec() || !q.next()) {
		QMessageBox::warning(this, "Помилка", q.lastError().text());
		return;
	}
	double avg = q.value(0).toDouble();
	ui->txtReport->appendPlainText(
		QString("Середня успішність групи: %1").arg(avg, 0, 'f', 2)
	);
}

void MainWindow::on_btnReportUnderperform_clicked() {
	int threshold = ui->spinUnderThreshold->value();
	// Список студентів із середнім балом < threshold
	QSqlQuery q;
	q.prepare(
		"SELECT s.full_name, IFNULL(AVG(g.grade),0) AS avg_grade "
		"FROM Students s "
		"LEFT JOIN Grades g ON g.student_id=s.student_id "
		"WHERE s.is_active=1 "
		"GROUP BY s.student_id "
		"HAVING avg_grade < ? "
		"ORDER BY avg_grade ASC"
	);
	q.addBindValue(threshold);
	if (!q.exec()) {
		QMessageBox::warning(this, "Помилка", q.lastError().text());
		return;
	}
	ui->txtReport->appendPlainText("Невстигаючі (середній бал нижче порога):");
	while (q.next()) {
		ui->txtReport->appendPlainText(
			QString(" • %1 — %2")
			.arg(q.value(0).toString())
			.arg(q.value(1).toDouble(), 0, 'f', 2)
		);
	}
}