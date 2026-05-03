#include "dialoghelper.h"
#include <QMessageBox>

DialogHelper::DialogHelper(QObject *parent)
	: QObject(parent)
{
}

DialogHelper::DialogResult DialogHelper::showFormDialog(
	QWidget *parent,
	const QString &title,
	const QList<FieldConfig> &fields,
	const QMap<QString, QVariant> &initialValues)
{
	DialogResult result;
	result.accepted = false;

	QDialog dialog(parent);
	dialog.setWindowTitle(title);
	dialog.resize(400, 300);

	QFormLayout *layout = new QFormLayout(&dialog);
	QMap<QString, QWidget*> inputWidgets;

	for (const FieldConfig &field : fields) {
		QWidget *inputWidget = nullptr;
		QString key = field.label;

		if (field.type == "lineedit") {
			QLineEdit *edit = new QLineEdit();
			edit->setText(initialValues.value(key, field.defaultValue).toString());
			edit->setReadOnly(field.readOnly);
			if (!field.placeholder.isEmpty()) {
				edit->setPlaceholderText(field.placeholder);
			}
			if (field.readOnly) {
				edit->setStyleSheet("background-color: #f0f0f0;");
			}
			inputWidget = edit;
		} else if (field.type == "spinbox") {
			QDoubleSpinBox *spin = new QDoubleSpinBox();
			spin->setRange(field.min.toDouble(), field.max.toDouble());
			spin->setDecimals(field.decimals);
			spin->setValue(initialValues.value(key, field.defaultValue).toDouble());
			inputWidget = spin;
		} else if (field.type == "combobox") {
			QComboBox *combo = new QComboBox();
			inputWidget = combo;
		} else if (field.type == "textedit") {
			QTextEdit *textEdit = new QTextEdit();
			textEdit->setPlainText(initialValues.value(key, field.defaultValue).toString());
			if (!field.placeholder.isEmpty()) {
				textEdit->setPlaceholderText(field.placeholder);
			}
			inputWidget = textEdit;
		} else if (field.type == "label") {
			QLabel *label = new QLabel(initialValues.value(key, field.defaultValue).toString());
			inputWidget = label;
		}

		if (inputWidget) {
			layout->addRow(field.label + ":", inputWidget);
			inputWidgets[key] = inputWidget;
		}
	}

	QHBoxLayout *buttonLayout = new QHBoxLayout();
	QPushButton *okButton = new QPushButton("确定");
	QPushButton *cancelButton = new QPushButton("取消");
	buttonLayout->addStretch();
	buttonLayout->addWidget(okButton);
	buttonLayout->addWidget(cancelButton);
	layout->addRow(buttonLayout);

	connect(okButton, &QPushButton::clicked, &dialog, &QDialog::accept);
	connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);

	if (dialog.exec() == QDialog::Accepted) {
		result.accepted = true;
		for (auto it = inputWidgets.begin(); it != inputWidgets.end(); ++it) {
			QWidget *widget = it.value();
			if (QLineEdit *edit = qobject_cast<QLineEdit*>(widget)) {
				result.values[it.key()] = edit->text();
			} else if (QDoubleSpinBox *spin = qobject_cast<QDoubleSpinBox*>(widget)) {
				result.values[it.key()] = spin->value();
			} else if (QComboBox *combo = qobject_cast<QComboBox*>(widget)) {
				result.values[it.key()] = combo->currentText();
			} else if (QTextEdit *textEdit = qobject_cast<QTextEdit*>(widget)) {
				result.values[it.key()] = textEdit->toPlainText();
			} else if (QLabel *label = qobject_cast<QLabel*>(widget)) {
				result.values[it.key()] = label->text();
			}
		}
	}

	return result;
}

DialogHelper::DialogResult DialogHelper::showDetailDialog(
	QWidget *parent,
	const QString &title,
	const QMap<QString, QString> &data)
{
	DialogResult result;
	result.accepted = false;

	QDialog dialog(parent);
	dialog.setWindowTitle(title);
	dialog.resize(400, 300);

	QVBoxLayout *layout = new QVBoxLayout(&dialog);
	QFormLayout *formLayout = new QFormLayout();

	for (auto it = data.begin(); it != data.end(); ++it) {
		formLayout->addRow(it.key() + ":", new QLabel(it.value()));
	}

	layout->addLayout(formLayout);

	QPushButton *okButton = new QPushButton("确定");
	connect(okButton, &QPushButton::clicked, &dialog, &QDialog::accept);
	layout->addWidget(okButton, 0, Qt::AlignCenter);

	dialog.exec();
	result.accepted = true;
	return result;
}

bool DialogHelper::showConfirmDialog(
	QWidget *parent,
	const QString &title,
	const QString &message)
{
	return QMessageBox::question(parent, title, message, QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes;
}

void DialogHelper::showInfoDialog(
	QWidget *parent,
	const QString &title,
	const QString &message)
{
	QMessageBox::information(parent, title, message);
}

void DialogHelper::showErrorDialog(
	QWidget *parent,
	const QString &title,
	const QString &message)
{
	QMessageBox::warning(parent, title, message);
}

QDialog* DialogHelper::createDialog(
	QWidget *parent,
	const QString &title,
	const QSize &size)
{
	QDialog *dialog = new QDialog(parent);
	dialog->setWindowTitle(title);
	dialog->resize(size);
	return dialog;
}

QHBoxLayout* DialogHelper::createButtonLayout(
	const QList<QPushButton*> &buttons,
	bool addStretch)
{
	QHBoxLayout *layout = new QHBoxLayout();
	if (addStretch) {
		layout->addStretch();
	}
	for (QPushButton *btn : buttons) {
		layout->addWidget(btn);
	}
	return layout;
}

QPushButton* DialogHelper::createOkButton() {
	return new QPushButton("确定");
}

QPushButton* DialogHelper::createCancelButton() {
	return new QPushButton("取消");
}

QPushButton* DialogHelper::createButton(const QString &text, const QString &style) {
	QPushButton *btn = new QPushButton(text);
	if (!style.isEmpty()) {
		btn->setStyleSheet(style);
	}
	return btn;
}
