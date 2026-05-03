#include "tablehelper.h"
#include "adminmainwindow.h"
#include <QAbstractItemView>

const QString TableHelper::DETAIL_BUTTON_STYLE = 
	"background-color: #3498db; color: white; border: none; padding: 2px 8px; font-size: 12px;";
const QString TableHelper::EDIT_BUTTON_STYLE = 
	"background-color: #f39c12; color: white; border: none; padding: 2px 8px; font-size: 12px;";
const QString TableHelper::DELETE_BUTTON_STYLE = 
	"background-color: #e74c3c; color: white; border: none; padding: 2px 8px; font-size: 12px;";
const QString TableHelper::STATUS_ACTIVE_STYLE = 
	"background-color: #27ae60; color: white; border: none; padding: 2px 8px; font-size: 12px;";
const QString TableHelper::STATUS_FROZEN_STYLE = 
	"background-color: #e74c3c; color: white; border: none; padding: 2px 8px; font-size: 12px;";

TableHelper::TableHelper(QTableWidget *table, QObject *parent)
	: QObject(parent)
	, m_table(table)
{
}

void TableHelper::setReadOnly(bool readOnly) {
	if (readOnly) {
		m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
	}
}

void TableHelper::setRowSelection() {
	m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
	m_table->setSelectionMode(QAbstractItemView::SingleSelection);
}

void TableHelper::setDefaultStyle() {
	m_table->setStyleSheet(
		"QTableWidget { background-color: white; } "
		"QTableWidget::item { background-color: white; color: black; } "
		"QTableWidget::item:selected { background-color: #e0e0e0; color: black; } "
	);
}

void TableHelper::setStatusDelegate(int column) {
	m_table->setItemDelegateForColumn(column, new StatusDelegate(m_table));
}

void TableHelper::clearTable() {
	m_table->setRowCount(0);
}

void TableHelper::setColumnWidths(const QList<int> &widths) {
	for (int i = 0; i < widths.size() && i < m_table->columnCount(); i++) {
		m_table->setColumnWidth(i, widths[i]);
	}
}

void TableHelper::addRow(const QList<QVariant> &data) {
	int row = m_table->rowCount();
	m_table->insertRow(row);

	for (int i = 0; i < data.size() && i < m_table->columnCount(); i++) {
		QTableWidgetItem *item = new QTableWidgetItem();
		const QVariant &value = data[i];

		if (value.typeId() == QMetaType::QDateTime) {
			item->setText(value.toDateTime().toString("yyyy-MM-dd HH:mm:ss"));
		} else if (value.typeId() == QMetaType::Int || value.typeId() == QMetaType::LongLong) {
			item->setText(QString::number(value.toInt()));
		} else if (value.typeId() == QMetaType::Double) {
			item->setText(QString::number(value.toDouble()));
		} else {
			item->setText(value.toString());
		}

		m_table->setItem(row, i, item);
	}
}

void TableHelper::setCellWidget(int row, int column, QWidget *widget) {
	m_table->setCellWidget(row, column, widget);
}

QWidget* TableHelper::createActionButtons(const QList<ButtonConfig> &buttons) {
	QWidget *widget = new QWidget();
	QHBoxLayout *layout = new QHBoxLayout(widget);
	layout->setContentsMargins(5, 0, 5, 0);

	for (const ButtonConfig &config : buttons) {
		QPushButton *btn = new QPushButton(config.text);
		btn->setStyleSheet(config.style);
		if (config.callback) {
			connect(btn, &QPushButton::clicked, config.callback);
		}
		layout->addWidget(btn);
	}

	return widget;
}

QWidget* TableHelper::createActionButtons(ButtonTypes types, const QMap<QString, std::function<void()>> &callbacks) {
	QWidget *widget = new QWidget();
	QHBoxLayout *layout = new QHBoxLayout(widget);
	layout->setContentsMargins(5, 0, 5, 0);

	if (types & DetailButton) {
		QPushButton *btn = new QPushButton("详情");
		btn->setStyleSheet(DETAIL_BUTTON_STYLE);
		if (callbacks.contains("detail")) {
			connect(btn, &QPushButton::clicked, callbacks["detail"]);
		}
		layout->addWidget(btn);
	}

	if (types & EditButton) {
		QPushButton *btn = new QPushButton("编辑");
		btn->setStyleSheet(EDIT_BUTTON_STYLE);
		if (callbacks.contains("edit")) {
			connect(btn, &QPushButton::clicked, callbacks["edit"]);
		}
		layout->addWidget(btn);
	}

	if (types & DeleteButton) {
		QPushButton *btn = new QPushButton("删除");
		btn->setStyleSheet(DELETE_BUTTON_STYLE);
		if (callbacks.contains("delete")) {
			connect(btn, &QPushButton::clicked, callbacks["delete"]);
		}
		layout->addWidget(btn);
	}

	if (types & StatusButton) {
		QPushButton *btn = new QPushButton("冻结");
		btn->setStyleSheet(DELETE_BUTTON_STYLE);
		if (callbacks.contains("status")) {
			connect(btn, &QPushButton::clicked, callbacks["status"]);
		}
		layout->addWidget(btn);
	}

	return widget;
}

QPushButton* TableHelper::createButton(const QString &text, const QString &style, std::function<void()> callback) {
	QPushButton *btn = new QPushButton(text);
	btn->setStyleSheet(style);
	if (callback) {
		connect(btn, &QPushButton::clicked, callback);
	}
	return btn;
}

QTableWidgetItem* TableHelper::createStatusItem(const QString &status) {
	QTableWidgetItem *item = new QTableWidgetItem(status);
	item->setFlags(item->flags() & ~Qt::ItemIsEditable);

	QColor bgColor, fgColor;
	if (status == "正常" || status == "发布") {
		bgColor = QColor(46, 204, 113);
		fgColor = Qt::white;
	} else if (status == "冻结" || status == "撤回") {
		bgColor = QColor(231, 76, 60);
		fgColor = Qt::white;
	} else if (status == "待发布") {
		bgColor = QColor(241, 196, 15);
		fgColor = Qt::black;
	} else {
		bgColor = Qt::white;
		fgColor = Qt::black;
	}

	item->setBackground(bgColor);
	item->setForeground(fgColor);
	item->setData(Qt::UserRole, bgColor);
	item->setData(Qt::UserRole + 1, fgColor);

	return item;
}

QTableWidgetItem* TableHelper::createDateTimeItem(const QDateTime &dateTime, const QString &format) {
	if (dateTime.isValid()) {
		return new QTableWidgetItem(dateTime.toString(format));
	}
	return new QTableWidgetItem("-");
}
