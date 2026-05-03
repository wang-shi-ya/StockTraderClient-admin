#include "barchartwidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QToolTip>
#include <QtMath>

BarChartWidget::BarChartWidget(QWidget *parent)
	: QWidget(parent)
	, m_barColor(QColor(52, 152, 219))
	, m_orientation(Qt::Vertical)
	, m_showValue(true)
	, m_hoveredIndex(-1)
	, m_maxValue(0)
{
	setMinimumSize(100, 80);  // 减小最小尺寸限制，允许窗口缩小时卡片也随之缩小
	setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
	setMouseTracking(true);
}

void BarChartWidget::setData(const QList<QPair<QString, double>> &data) {
	m_data = data;
	m_maxValue = 0;
	for (const auto &pair : data) {
		if (pair.second > m_maxValue) m_maxValue = pair.second;
	}
	if (m_maxValue == 0) m_maxValue = 1;

	// 根据数据量和字体大小计算最小高度
	calculateMinHeight();

	update();
}

void BarChartWidget::calculateMinHeight() {
	if (m_data.isEmpty()) {
		setMinimumSize(300, 220);
		return;
	}

	// 使用字体大小来计算行高，确保每行能容纳文字
	QFont font("Microsoft YaHei", 10);
	QFontMetrics fm(font);
	int fontHeight = fm.height();  // 获取字体高度
	
	// 每行高度 = 字体高度 * 1.5（留出一些间距）
	int rowHeight = static_cast<int>(fontHeight * 1.5);
	
	// 计算左边距（已有的逻辑）
	int maxLabelLen = 0;
	for (const auto &pair : m_data) {
		if (pair.first.length() > maxLabelLen) maxLabelLen = pair.first.length();
	}
	int leftMargin = qMax(80, maxLabelLen * 12 + 20);
	
	// 计算最小宽度（左边距 + 图表区域）
	int minWidth = leftMargin + 200;  // 至少保留200px给条形图
	
	// 计算最小高度（标题高度 + 数据行数 * 行高 + 边距）
	int titleH = m_title.isEmpty() ? 0 : 32;
	int minHeight = titleH + m_data.size() * rowHeight + 20;  // 20是上下边距
	
	// 设置最小尺寸
	setMinimumSize(minWidth, minHeight);
}

void BarChartWidget::setTitle(const QString &title) {
	m_title = title;
	update();
}

void BarChartWidget::setBarColor(const QColor &color) {
	m_barColor = color;
	update();
}

void BarChartWidget::setOrientation(Qt::Orientation orientation) {
	m_orientation = orientation;
	update();
}

void BarChartWidget::setShowValue(bool show) {
	m_showValue = show;
	update();
}

QColor BarChartWidget::barColorForValue(double value, double max) const {
	double ratio = max > 0 ? (value / max) : 0;
	ratio = qBound(0.0, ratio, 1.0);
	int r, g, b;
	if (ratio < 0.5) {
		double t = ratio * 2;
		r = static_cast<int>(m_barColor.red() * (1 - t) + 41 * t);
		g = static_cast<int>(m_barColor.green() * (1 - t) + 128 * t);
		b = static_cast<int>(m_barColor.blue() * (1 - t) + 185 * t);
	} else {
		double t = (ratio - 0.5) * 2;
		r = static_cast<int>(41 * (1 - t) + 231 * t);
		g = static_cast<int>(128 * (1 - t) + 76 * t);
		b = static_cast<int>(185 * (1 - t) + 60 * t);
	}
	return QColor(r, g, b);
}

QRectF BarChartWidget::barRect(int index, const QRect &area) const {
	if (m_orientation == Qt::Horizontal) {
		double rowH = static_cast<double>(area.height()) / m_data.size();
		double barW = (m_data[index].second / m_maxValue) * area.width();
		return QRectF(area.x(), area.y() + index * rowH + 2, barW, rowH - 4);
	} else {
		double colW = static_cast<double>(area.width()) / m_data.size();
		double barH = (m_data[index].second / m_maxValue) * area.height();
		return QRectF(area.x() + index * colW + 2,
		              area.y() + area.height() - barH,
		              colW - 4, barH);
	}
}

void BarChartWidget::paintEvent(QPaintEvent *) {
	QPainter painter(this);
	painter.setRenderHint(QPainter::Antialiasing);

	int w = width();
	int h = height();
	int margin = 10;
	int titleH = m_title.isEmpty() ? 0 : 28;

	// Title
	if (!m_title.isEmpty()) {
		painter.setFont(QFont("Microsoft YaHei", 12, QFont::Bold));
		painter.setPen(QColor("#2c3e50"));
		painter.drawText(QRect(margin, margin, w - margin * 2, titleH),
		                 Qt::AlignLeft | Qt::AlignVCenter, m_title);
	}

	// Chart area — dynamic left margin for horizontal mode
	int leftMargin = 5;
	if (m_orientation == Qt::Horizontal && !m_data.isEmpty()) {
		int maxLabelLen = 0;
		for (const auto &pair : m_data) {
			if (pair.first.length() > maxLabelLen) maxLabelLen = pair.first.length();
		}
		// 根据最长标签长度动态计算左边距，每个汉字约12px
		leftMargin = qMax(80, maxLabelLen * 12 + 20);
	}

	QRect chartArea(margin + leftMargin, margin + titleH + 5,
	                w - margin * 2 - leftMargin - 5, h - margin * 2 - titleH - 10);

	if (m_data.isEmpty()) {
		painter.setFont(QFont("Microsoft YaHei", 10));
		painter.setPen(QColor("#999"));
		painter.drawText(chartArea, Qt::AlignCenter, QString::fromUtf8("暂无数据"));
		return;
	}

	// Background
	painter.fillRect(chartArea, QColor(250, 250, 250));
	painter.setPen(QColor(230, 230, 230));
	painter.drawRect(chartArea);

	if (m_orientation == Qt::Horizontal)
		drawHorizontalBars(painter, chartArea, leftMargin);
	else
		drawVerticalBars(painter, chartArea);
}

void BarChartWidget::drawHorizontalBars(QPainter &painter, const QRect &area, int leftMargin) {
	int n = m_data.size();
	for (int i = 0; i < n; i++) {
		QRectF r = barRect(i, area);

		QColor color = barColorForValue(m_data[i].second, m_maxValue);
		if (i == m_hoveredIndex) color = color.lighter(120);
		painter.fillRect(r, color);

		// Label on the left with proper spacing and larger font
		painter.setFont(QFont("Microsoft YaHei", 10));
		painter.setPen(QColor("#333"));
		QRectF labelR(area.x() - leftMargin + 5, r.y(), leftMargin - 10, r.height());
		painter.drawText(labelR, Qt::AlignRight | Qt::AlignVCenter,
		                 m_data[i].first);

		// Value on the bar
		if (m_showValue && r.width() > 30) {
			painter.setPen(Qt::white);
			painter.drawText(r.adjusted(4, 0, -4, 0),
			                 Qt::AlignLeft | Qt::AlignVCenter,
			                 QString::number(m_data[i].second, 'f', 0));
		}
	}
}

void BarChartWidget::drawVerticalBars(QPainter &painter, const QRect &area) {
	int n = m_data.size();
	for (int i = 0; i < n; i++) {
		QRectF r = barRect(i, area);

		QColor color = barColorForValue(m_data[i].second, m_maxValue);
		if (i == m_hoveredIndex) color = color.lighter(120);
		painter.fillRect(r, color);

		// X-axis label
		painter.setFont(QFont("Microsoft YaHei", 8));
		painter.setPen(QColor("#555"));
		QRectF labelR(r.x(), area.y() + area.height() + 2, r.width(), 20);

		// Show abbreviated date (e.g., "04-25")
		QString label = m_data[i].first;
		if (label.length() == 10)  // yyyy-MM-dd
			label = label.mid(5);   // MM-dd
		painter.drawText(labelR, Qt::AlignCenter, label);

		// Value on top of bar
		if (m_showValue && m_data[i].second > 0) {
			painter.setPen(QColor("#333"));
			painter.setFont(QFont("Microsoft YaHei", 8));
			QRectF valR(r.x(), r.y() - 14, r.width(), 14);
			painter.drawText(valR, Qt::AlignCenter,
			                 QString::number(m_data[i].second, 'f', 0));
		}
	}

	// Baseline
	painter.setPen(QColor(200, 200, 200));
	painter.drawLine(area.x(), area.y() + area.height(),
	                 area.x() + area.width(), area.y() + area.height());
}

void BarChartWidget::mouseMoveEvent(QMouseEvent *event) {
	if (m_data.isEmpty()) {
		QWidget::mouseMoveEvent(event);
		return;
	}

	QPoint pos = event->pos();
	int margin = 10;
	int titleH = m_title.isEmpty() ? 0 : 28;
	int leftMargin = 5;
	if (m_orientation == Qt::Horizontal && !m_data.isEmpty()) {
		int maxLabelLen = 0;
		for (const auto &pair : m_data) {
			if (pair.first.length() > maxLabelLen) maxLabelLen = pair.first.length();
		}
		leftMargin = qMax(80, maxLabelLen * 12 + 20);
	}
	QRect chartArea(margin + leftMargin, margin + titleH + 5,
	                width() - margin * 2 - leftMargin - 5, height() - margin * 2 - titleH - 10);

	if (!chartArea.contains(pos)) {
		if (m_hoveredIndex != -1) {
			m_hoveredIndex = -1;
			update();
		}
		QWidget::mouseMoveEvent(event);
		return;
	}

	int newIndex = -1;
	if (m_orientation == Qt::Horizontal) {
		double rowH = static_cast<double>(chartArea.height()) / m_data.size();
		newIndex = static_cast<int>((pos.y() - chartArea.y()) / rowH);
	} else {
		double colW = static_cast<double>(chartArea.width()) / m_data.size();
		newIndex = static_cast<int>((pos.x() - chartArea.x()) / colW);
	}

	if (newIndex < 0 || newIndex >= m_data.size()) newIndex = -1;

	if (newIndex != m_hoveredIndex) {
		m_hoveredIndex = newIndex;
		update();
	}

	if (m_hoveredIndex >= 0) {
		QToolTip::showText(event->globalPosition().toPoint(),
			QString("%1: %2").arg(m_data[m_hoveredIndex].first)
			                  .arg(m_data[m_hoveredIndex].second, 0, 'f', 0),
			this);
	} else {
		QToolTip::hideText();
	}

	QWidget::mouseMoveEvent(event);
}

void BarChartWidget::leaveEvent(QEvent *) {
	m_hoveredIndex = -1;
	QToolTip::hideText();
	update();
}
