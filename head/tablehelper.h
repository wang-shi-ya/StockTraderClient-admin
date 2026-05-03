#pragma once

#include <QObject>
#include <QTableWidget>
#include <QPushButton>
#include <QHBoxLayout>
#include <QWidget>
#include <QTableWidgetItem>
#include <QDateTime>
#include <functional>

class TableHelper : public QObject {
	Q_OBJECT

public:
	enum ButtonType {
		DetailButton = 0x01,
		EditButton = 0x02,
		DeleteButton = 0x04,
		StatusButton = 0x08,
		AllButtons = DetailButton | EditButton | DeleteButton
	};
	Q_DECLARE_FLAGS(ButtonTypes, ButtonType)

	struct ButtonConfig {
		QString text;
		QString style;
		std::function<void()> callback;
	};

	explicit TableHelper(QTableWidget *table, QObject *parent = nullptr);

	void setReadOnly(bool readOnly);
	void setRowSelection();
	void setDefaultStyle();
	void setStatusDelegate(int column);
	void clearTable();

	void setColumnWidths(const QList<int> &widths);
	void addRow(const QList<QVariant> &data);
	void setCellWidget(int row, int column, QWidget *widget);

	QWidget* createActionButtons(const QList<ButtonConfig> &buttons);
	QWidget* createActionButtons(ButtonTypes types, const QMap<QString, std::function<void()>> &callbacks);

	static QPushButton* createButton(const QString &text, const QString &style, std::function<void()> callback);
	static QTableWidgetItem* createStatusItem(const QString &status);
	static QTableWidgetItem* createDateTimeItem(const QDateTime &dateTime, const QString &format = "yyyy-MM-dd HH:mm:ss");

	static const QString DETAIL_BUTTON_STYLE;
	static const QString EDIT_BUTTON_STYLE;
	static const QString DELETE_BUTTON_STYLE;
	static const QString STATUS_ACTIVE_STYLE;
	static const QString STATUS_FROZEN_STYLE;

private:
	QTableWidget *m_table;
};
Q_DECLARE_OPERATORS_FOR_FLAGS(TableHelper::ButtonTypes)
