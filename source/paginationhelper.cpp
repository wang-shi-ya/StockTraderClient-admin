#include "paginationhelper.h"

const QString PaginationHelper::ACTIVE_STYLE = 
	"background-color: #3498db; color: white; border: none; padding: 2px 8px;";
const QString PaginationHelper::INACTIVE_STYLE = 
	"background-color: #ecf0f1; color: #333; border: 1px solid #ccc; padding: 2px 8px;";

PaginationHelper::PaginationHelper(QObject *parent)
	: QObject(parent)
{
}

void PaginationHelper::setPageButtons(const QList<QPushButton*> &buttons) {
	for (QPushButton *btn : m_pageButtons) {
		if (btn) disconnect(btn, nullptr, this, nullptr);
	}
	m_pageButtons = buttons;
	for (QPushButton *btn : m_pageButtons) {
		if (btn) {
			connect(btn, &QPushButton::clicked, this, [this]() {
				QPushButton *b = qobject_cast<QPushButton*>(sender());
				if (b) goToPage(b->property("pageNumber").toInt());
			});
		}
	}
}

void PaginationHelper::setPrevButton(QPushButton *button) {
	if (m_prevButton) disconnect(m_prevButton, nullptr, this, nullptr);
	m_prevButton = button;
	if (m_prevButton) connect(m_prevButton, &QPushButton::clicked, this, &PaginationHelper::prevPage);
}

void PaginationHelper::setNextButton(QPushButton *button) {
	if (m_nextButton) disconnect(m_nextButton, nullptr, this, nullptr);
	m_nextButton = button;
	if (m_nextButton) connect(m_nextButton, &QPushButton::clicked, this, &PaginationHelper::nextPage);
}

void PaginationHelper::setPageEdit(QLineEdit *edit) {
	if (m_pageEdit) disconnect(m_pageEdit, nullptr, this, nullptr);
	m_pageEdit = edit;
	if (m_pageEdit) {
		connect(m_pageEdit, &QLineEdit::returnPressed, this, [this]() {
			if (!m_pageEdit) return;
			QString text = m_pageEdit->text().trimmed();
			// Format is "currentPage / totalPages" — extract just the number before "/"
			int slashIdx = text.indexOf('/');
			if (slashIdx >= 0) text = text.left(slashIdx).trimmed();
			if (!text.isEmpty()) {
				bool ok;
				int page = text.toInt(&ok);
				if (ok) goToPage(page);
			}
		});
	}
}

void PaginationHelper::setTotalLabel(QLabel *label) {
	m_totalLabel = label;
}

void PaginationHelper::setPageSize(int size) {
	m_state.pageSize = size;
}

void PaginationHelper::setTotalCount(int count) {
	m_state.totalCount = count;
}

void PaginationHelper::setCurrentPage(int page) {
	m_state.currentPage = page;
}

int PaginationHelper::currentPage() const {
	return m_state.currentPage;
}

int PaginationHelper::pageSize() const {
	return m_state.pageSize;
}

int PaginationHelper::totalCount() const {
	return m_state.totalCount;
}

int PaginationHelper::totalPages() const {
	int pages = (m_state.totalCount + m_state.pageSize - 1) / m_state.pageSize;
	return qMax(1, pages);
}

void PaginationHelper::updateUI() {
	updatePageButtons();
	updateNavigationButtons();
	updatePageInfo();
}

void PaginationHelper::reset() {
	m_state.currentPage = 1;
	updateUI();
}

void PaginationHelper::nextPage() {
	if (m_state.currentPage < totalPages()) {
		m_state.currentPage++;
		emit pageChanged(m_state.currentPage);
	}
}

void PaginationHelper::prevPage() {
	if (m_state.currentPage > 1) {
		m_state.currentPage--;
		emit pageChanged(m_state.currentPage);
	}
}

void PaginationHelper::goToPage(int page) {
	if (page >= 1 && page <= totalPages() && page != m_state.currentPage) {
		m_state.currentPage = page;
		emit pageChanged(m_state.currentPage);
	}
}

void PaginationHelper::updatePageButtons() {
	int total = totalPages();
	int startPage = m_state.currentPage;
	int endPage = m_state.currentPage + 4;

	if (endPage > total) {
		endPage = total;
		startPage = qMax(1, endPage - 4);
	}

	int pageNumber = startPage;
	for (int i = 0; i < m_pageButtons.size(); i++) {
		if (pageNumber <= endPage) {
			m_pageButtons[i]->setText(QString::number(pageNumber));
			m_pageButtons[i]->setProperty("pageNumber", pageNumber);
			m_pageButtons[i]->setVisible(true);
			m_pageButtons[i]->setStyleSheet(pageNumber == m_state.currentPage ? ACTIVE_STYLE : INACTIVE_STYLE);
			pageNumber++;
		} else {
			m_pageButtons[i]->setVisible(false);
		}
	}
}

void PaginationHelper::updateNavigationButtons() {
	if (m_prevButton) {
		m_prevButton->setEnabled(m_state.currentPage > 1);
	}
	if (m_nextButton) {
		m_nextButton->setEnabled(m_state.currentPage < totalPages());
	}
}

void PaginationHelper::updatePageInfo() {
	if (m_pageEdit) {
		m_pageEdit->setText(QString::number(m_state.currentPage) + " / " + QString::number(totalPages()));
	}
	if (m_totalLabel) {
		m_totalLabel->setText(QString("共 %1 条").arg(m_state.totalCount));
	}
}
