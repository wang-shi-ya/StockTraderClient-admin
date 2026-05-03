#pragma once

#include <QWidget>
#include <QList>
#include <QPair>
#include <QString>
#include <QColor>
#include <QRectF>

class BarChartWidget : public QWidget {
	Q_OBJECT

public:
	explicit BarChartWidget(QWidget *parent = nullptr);
	~BarChartWidget() override = default;

	void setData(const QList<QPair<QString, double>> &data);
	void setTitle(const QString &title);
	void setBarColor(const QColor &color);
	void setOrientation(Qt::Orientation orientation);
	void setShowValue(bool show);

protected:
	void paintEvent(QPaintEvent *event) override;
	void mouseMoveEvent(QMouseEvent *event) override;
	void leaveEvent(QEvent *event) override;

private:
	QList<QPair<QString, double>> m_data;
	QString m_title;
	QColor m_barColor;
	Qt::Orientation m_orientation;
	bool m_showValue;
	int m_hoveredIndex;  // -1 = none
	double m_maxValue;

	QColor barColorForValue(double value, double max) const;
	QRectF barRect(int index, const QRect &chartArea) const;
	void drawHorizontalBars(QPainter &painter, const QRect &area, int leftMargin);
	void drawVerticalBars(QPainter &painter, const QRect &area);
	void calculateMinHeight();
};
