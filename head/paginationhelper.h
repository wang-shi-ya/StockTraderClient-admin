#pragma once

#include <QObject>
#include <QList>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <functional>

class PaginationHelper : public QObject {
	Q_OBJECT

public:
	struct PaginationState {
		int currentPage = 1;
		int pageSize = 10;
		int totalCount = 0;
	};

	explicit PaginationHelper(QObject *parent = nullptr);

	void setPageButtons(const QList<QPushButton*> &buttons);
	void setPrevButton(QPushButton *button);
	void setNextButton(QPushButton *button);
	void setPageEdit(QLineEdit *edit);
	void setTotalLabel(QLabel *label);
	void setPageSize(int size);
	void setTotalCount(int count);
	void setCurrentPage(int page);

	int currentPage() const;
	int pageSize() const;
	int totalCount() const;
	int totalPages() const;

	void updateUI();
	void reset();

signals:
	void pageChanged(int newPage);

public slots:
	void nextPage();
	void prevPage();
	void goToPage(int page);

private:
	void updatePageButtons();
	void updateNavigationButtons();
	void updatePageInfo();

	PaginationState m_state;
	QList<QPushButton*> m_pageButtons;
	QPushButton *m_prevButton = nullptr;
	QPushButton *m_nextButton = nullptr;
	QLineEdit *m_pageEdit = nullptr;
	QLabel *m_totalLabel = nullptr;

	static const QString ACTIVE_STYLE;
	static const QString INACTIVE_STYLE;
};
