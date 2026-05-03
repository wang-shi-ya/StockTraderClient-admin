#include "heatmapwidget.h"
#include <QPainter>
#include <QDebug>
#include <QtMath>

HeatMapWidget::HeatMapWidget(QWidget *parent)
	: QWidget(parent)
	, m_minValue(0)
	, m_maxValue(100)
{
	setMinimumSize(400, 200);
}

HeatMapWidget::~HeatMapWidget() {}

void HeatMapWidget::setData(const QMap<QString, QMap<QString, double>> &data) {
	m_data = data;
	update();
}

void HeatMapWidget::setRowLabels(const QStringList &labels) {
	m_rowLabels = labels;
	update();
}

void HeatMapWidget::setColumnLabels(const QStringList &labels) {
	m_columnLabels = labels;
	update();
}

void HeatMapWidget::setTitle(const QString &title) {
	m_title = title;
	update();
}

void HeatMapWidget::setMinValue(double minVal) {
	m_minValue = minVal;
	update();
}

void HeatMapWidget::setMaxValue(double maxVal) {
	m_maxValue = maxVal;
	update();
}

QColor HeatMapWidget::getHeatColor(double value) const {
	if (m_maxValue == m_minValue) {
		return QColor(200, 200, 200);
	}

	double normalized = (value - m_minValue) / (m_maxValue - m_minValue);
	normalized = qBound(0.0, normalized, 1.0);

	int r, g, b;
	if (normalized < 0.5) {
		double t = normalized * 2;
		r = 255;
		g = static_cast<int>(255 * t);
		b = static_cast<int>(255 * (1 - t));
	} else {
		double t = (normalized - 0.5) * 2;
		r = static_cast<int>(255 * (1 - t));
		g = static_cast<int>(255 * (1 - t * 0.3));
		b = 0;
	}

	return QColor(r, g, b);
}

void HeatMapWidget::paintEvent(QPaintEvent *event) {
	Q_UNUSED(event)

	QPainter painter(this);
	painter.setRenderHint(QPainter::Antialiasing);

	int width = this->width();
	int height = this->height();

	int margin = 10;
	int titleHeight = m_title.isEmpty() ? 0 : 30;
	int labelWidth = 80;
	int labelHeight = 30;

	QRect titleRect(margin, margin, width - margin * 2, titleHeight);
	if (!m_title.isEmpty()) {
		painter.setFont(QFont("Microsoft YaHei", 12, QFont::Bold));
		painter.drawText(titleRect, Qt::AlignCenter, m_title);
	}

	QRect heatmapRect(margin + labelWidth, margin + titleHeight + labelHeight,
					  width - margin * 2 - labelWidth, height - margin * 2 - titleHeight - labelHeight * 2);

	if (heatmapRect.width() <= 0 || heatmapRect.height() <= 0) {
		return;
	}

	drawHeatMap(painter, heatmapRect);
	drawLabels(painter, heatmapRect);
}

void HeatMapWidget::resizeEvent(QResizeEvent *event) {
	QWidget::resizeEvent(event);
	update();
}

void HeatMapWidget::drawHeatMap(QPainter &painter, const QRect &rect) {
	if (m_data.isEmpty() || m_columnLabels.isEmpty()) {
		return;
	}

	int rows = m_rowLabels.size();
	int cols = m_columnLabels.size();
	if (rows == 0 || cols == 0) {
		return;
	}

	double cellWidth = static_cast<double>(rect.width()) / cols;
	double cellHeight = static_cast<double>(rect.height()) / rows;

	QMapIterator<QString, QMap<QString, double>> rowIt(m_data);
	int rowIndex = 0;
	while (rowIt.hasNext()) {
		rowIt.next();
		QMapIterator<QString, double> colIt(rowIt.value());
		int colIndex = 0;
		while (colIt.hasNext()) {
			colIt.next();
			double value = colIt.value();
			QColor color = getHeatColor(value);

			QRectF cellRect(rect.x() + colIndex * cellWidth, rect.y() + rowIndex * cellHeight,
							cellWidth, cellHeight);
			cellRect.adjust(1, 1, -1, -1);

			painter.fillRect(cellRect, color);

			painter.setPen(Qt::white);
			painter.setFont(QFont("Microsoft YaHei", 8));
			QString valueText = QString::number(value, 'f', 0);
			painter.drawText(cellRect, Qt::AlignCenter, valueText);

			colIndex++;
		}
		rowIndex++;
	}

	painter.setPen(Qt::gray);
	for (int i = 0; i <= cols; ++i) {
		double x = rect.x() + i * cellWidth;
		painter.drawLine(QPointF(x, rect.y()), QPointF(x, rect.y() + rect.height()));
	}
	for (int i = 0; i <= rows; ++i) {
		double y = rect.y() + i * cellHeight;
		painter.drawLine(QPointF(rect.x(), y), QPointF(rect.x() + rect.width(), y));
	}
}

void HeatMapWidget::drawLabels(QPainter &painter, const QRect &heatmapRect) {
	if (m_columnLabels.isEmpty()) {
		return;
	}

	int cols = m_columnLabels.size();
	double cellWidth = static_cast<double>(heatmapRect.width()) / cols;

	painter.setPen(Qt::black);
	painter.setFont(QFont("Microsoft YaHei", 9));

	for (int i = 0; i < cols; ++i) {
		QRectF labelRect(heatmapRect.x() + i * cellWidth, heatmapRect.y() - 25, cellWidth, 20);
		painter.drawText(labelRect, Qt::AlignCenter, m_columnLabels[i]);
	}

	int rows = m_rowLabels.size();
	if (rows == 0) {
		return;
	}
	double cellHeight = static_cast<double>(heatmapRect.height()) / rows;

	for (int i = 0; i < rows; ++i) {
		QRectF labelRect(heatmapRect.x() - 75, heatmapRect.y() + i * cellHeight, 70, cellHeight);
		painter.drawText(labelRect, Qt::AlignRight | Qt::AlignVCenter, m_rowLabels[i]);
	}
}

QMap<QString, QMap<QString, double>> HeatMapData::generateMockTradingHeat() {
	QMap<QString, QMap<QString, double>> data;

	QStringList products = {"股票A", "股票B", "股票C", "股票D", "股票E"};
	QStringList timeSlots = {"9:30", "10:00", "10:30", "11:00", "11:30", "13:00", "13:30", "14:00", "14:30", "15:00"};

	QMap<QString, double> productA;
	productA["9:30"] = 45; productA["10:00"] = 78; productA["10:30"] = 92; productA["11:00"] = 65;
	productA["11:30"] = 55; productA["13:00"] = 48; productA["13:30"] = 82; productA["14:00"] = 88;
	productA["14:30"] = 71; productA["15:00"] = 35;
	data["股票A"] = productA;

	QMap<QString, double> productB;
	productB["9:30"] = 32; productB["10:00"] = 56; productB["10:30"] = 68; productB["11:00"] = 75;
	productB["11:30"] = 62; productB["13:00"] = 45; productB["13:30"] = 58; productB["14:00"] = 72;
	productB["14:30"] = 66; productB["15:00"] = 28;
	data["股票B"] = productB;

	QMap<QString, double> productC;
	productC["9:30"] = 28; productC["10:00"] = 42; productC["10:30"] = 55; productC["11:00"] = 48;
	productC["11:30"] = 38; productC["13:00"] = 32; productC["13:30"] = 45; productC["14:00"] = 52;
	productC["14:30"] = 42; productC["15:00"] = 22;
	data["股票C"] = productC;

	QMap<QString, double> productD;
	productD["9:30"] = 65; productD["10:00"] = 88; productD["10:30"] = 95; productD["11:00"] = 82;
	productD["11:30"] = 72; productD["13:00"] = 68; productD["13:30"] = 85; productD["14:00"] = 92;
	productD["14:30"] = 78; productD["15:00"] = 55;
	data["股票D"] = productD;

	QMap<QString, double> productE;
	productE["9:30"] = 18; productE["10:00"] = 35; productE["10:30"] = 42; productE["11:00"] = 38;
	productE["11:30"] = 28; productE["13:00"] = 22; productE["13:30"] = 32; productE["14:00"] = 40;
	productE["14:30"] = 35; productE["15:00"] = 15;
	data["股票E"] = productE;

	Q_UNUSED(products);
	Q_UNUSED(timeSlots);

	return data;
}

QMap<QString, QMap<QString, double>> HeatMapData::generateMockOrderStats() {
	QMap<QString, QMap<QString, double>> data;

	QStringList modules = {"用户端", "交易模块", "行情模块", "风控模块", "结算模块"};
	QStringList metrics = {"延迟(ms)", "错误率(%)"};

	QMap<QString, double> userMetrics;
	userMetrics["延迟(ms)"] = 125;
	userMetrics["错误率(%)"] = 2.3;
	data["用户端"] = userMetrics;

	QMap<QString, double> tradeMetrics;
	tradeMetrics["延迟(ms)"] = 45;
	tradeMetrics["错误率(%)"] = 0.8;
	data["交易模块"] = tradeMetrics;

	QMap<QString, double> quoteMetrics;
	quoteMetrics["延迟(ms)"] = 15;
	quoteMetrics["错误率(%)"] = 0.2;
	data["行情模块"] = quoteMetrics;

	QMap<QString, double> riskMetrics;
	riskMetrics["延迟(ms)"] = 38;
	riskMetrics["错误率(%)"] = 0.5;
	data["风控模块"] = riskMetrics;

	QMap<QString, double> settleMetrics;
	settleMetrics["延迟(ms)"] = 250;
	settleMetrics["错误率(%)"] = 1.2;
	data["结算模块"] = settleMetrics;

	Q_UNUSED(modules);
	Q_UNUSED(metrics);

	return data;
}