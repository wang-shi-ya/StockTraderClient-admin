#pragma once

#include <QWidget>
#include <QMap>
#include <QColor>
#include <QVector>

class HeatMapWidget : public QWidget {
	Q_OBJECT

public:
	explicit HeatMapWidget(QWidget *parent = nullptr);
	~HeatMapWidget() override;

	void setData(const QMap<QString, QMap<QString, double>> &data);
	void setRowLabels(const QStringList &labels);
	void setColumnLabels(const QStringList &labels);
	void setTitle(const QString &title);
	void setMinValue(double minVal);
	void setMaxValue(double maxVal);

protected:
	void paintEvent(QPaintEvent *event) override;
	void resizeEvent(QResizeEvent *event) override;

private:
	QMap<QString, QMap<QString, double>> m_data;
	QStringList m_rowLabels;
	QStringList m_columnLabels;
	QString m_title;
	double m_minValue;
	double m_maxValue;

	QColor getHeatColor(double value) const;
	void drawHeatMap(QPainter &painter, const QRect &rect);
	void drawLabels(QPainter &painter, const QRect &heatmapRect);
};

class HeatMapData {
public:
	static QMap<QString, QMap<QString, double>> generateMockTradingHeat();
	static QMap<QString, QMap<QString, double>> generateMockOrderStats();
};