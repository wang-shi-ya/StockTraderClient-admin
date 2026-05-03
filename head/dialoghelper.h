#pragma once

#include <QObject>
#include <QDialog>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QLabel>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QTextEdit>
#include <QPushButton>
#include <QMap>
#include <QVariant>
#include <functional>

class DialogHelper : public QObject {
	Q_OBJECT

public:
	struct FieldConfig {
		QString label;
		QString type;
		QVariant defaultValue;
		QVariant min;
		QVariant max;
		int decimals = 0;
		bool readOnly = false;
		QString placeholder;
	};

	struct DialogResult {
		bool accepted;
		QMap<QString, QVariant> values;
	};

	explicit DialogHelper(QObject *parent = nullptr);

	static DialogResult showFormDialog(
		QWidget *parent,
		const QString &title,
		const QList<FieldConfig> &fields,
		const QMap<QString, QVariant> &initialValues = {}
	);

	static DialogResult showDetailDialog(
		QWidget *parent,
		const QString &title,
		const QMap<QString, QString> &data
	);

	static bool showConfirmDialog(
		QWidget *parent,
		const QString &title,
		const QString &message
	);

	static void showInfoDialog(
		QWidget *parent,
		const QString &title,
		const QString &message
	);

	static void showErrorDialog(
		QWidget *parent,
		const QString &title,
		const QString &message
	);

	static QDialog* createDialog(
		QWidget *parent,
		const QString &title,
		const QSize &size
	);

	static QHBoxLayout* createButtonLayout(
		const QList<QPushButton*> &buttons,
		bool addStretch = true
	);

	static QPushButton* createOkButton();
	static QPushButton* createCancelButton();
	static QPushButton* createButton(const QString &text, const QString &style = QString());
};
