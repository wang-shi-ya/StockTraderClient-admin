#pragma once

#include <QMainWindow>
#include <QStackedWidget>
#include <QStyledItemDelegate>
#include <QScrollArea>
#include <QEvent>
#include <QLabel>

#include "barchartwidget.h"
#include "paginationhelper.h"
#include "tablehelper.h"
#include "dialoghelper.h"

QT_BEGIN_NAMESPACE
namespace Ui { class AdminMainWindow; }
QT_END_NAMESPACE

// 自定义委托类，用于处理状态列的显示
class StatusDelegate : public QStyledItemDelegate {
public:
	explicit StatusDelegate(QObject *parent = nullptr);
	void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};

class AdminDbManager;

class AdminMainWindow : public QMainWindow {
	Q_OBJECT
public:
	explicit AdminMainWindow(const QString &username, const QString &realName, QWidget *parent = nullptr);
	~AdminMainWindow() override;

private slots:
	void onNavItemClicked();
	void onAnnouncementCompanyChanged(int companyId);
	void onLogout();
	void onAvatarClicked();
	void editProfile();
	void changePassword();

signals:
	void logoutRequested();

protected:
	bool eventFilter(QObject *obj, QEvent *event) override;

private:
	void setupUi();
	void setupConnections();
	void loadCompanyData();
	void editCompany(int companyId);
	void showCompanyDetail(int companyId);
	void deleteCompany(int companyId, const QString &companyName);
	void addCompany();
	
	QString getClientIP();

	void loadStockData();
	void editStock(int stockId);
	void showStockDetail(int stockId);
	void deleteStock(int stockId, const QString &stockName);
	void addStock();

	void loadUserData();
	void showUserDetail(int userId);
	void updateUserStatus(int userId, const QString &currentStatus);

	void loadAdminData();
	void showAdminDetail(int adminId);

	void initAnnouncementCompanyCombo();
	void loadAnnouncementData();
	void showAnnouncementDetail(int announcementId);
	void addAnnouncement();
	void deleteAnnouncement(int announcementId, const QString &announcementTitle);

	void loadStatisticsData();

	void loadSystemLogData();

	Ui::AdminMainWindow *ui;
	AdminDbManager *m_dbManager;
	QString m_username;
	QString m_realName;

	PaginationHelper *m_companyPagination;
	PaginationHelper *m_stockPagination;
	PaginationHelper *m_userPagination;
	PaginationHelper *m_adminPagination;
	PaginationHelper *m_announcementPagination;
	PaginationHelper *m_systemLogPagination;
	int m_selectedAnnouncementCompanyId;
	QList<QMap<QString, QVariant>> m_cachedCompanies;

	// 数据统计图表组件
	BarChartWidget *m_chartIndustry;
	BarChartWidget *m_chartUserTrend;
	BarChartWidget *m_chartAnnouncementTrend;
	QLabel *m_industryTitle;
};
