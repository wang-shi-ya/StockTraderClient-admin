/********************************************************************************
** Form generated from reading UI file 'adminmainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADMINMAINWINDOW_H
#define UI_ADMINMAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AdminMainWindow
{
public:
    QWidget *centralWidget;
    QHBoxLayout *horizontalLayout;
    QWidget *navWidget;
    QVBoxLayout *verticalLayout_3;
    QLabel *label_3;
    QPushButton *btnCompanyManagement;
    QPushButton *btnStockManagement;
    QPushButton *btnAnnouncementManagement;
    QLabel *labelUser;
    QPushButton *btnUserManagement;
    QPushButton *btnAdminManagement;
    QLabel *labelSystem;
    QPushButton *btnDataStatistics;
    QPushButton *btnSystemLog;
    QSpacerItem *verticalSpacer;
    QWidget *contentWidget;
    QVBoxLayout *verticalLayout;
    QWidget *headerWidget;
    QHBoxLayout *horizontalLayout_2;
    QLabel *labelTitle;
    QSpacerItem *horizontalSpacer;
    QLabel *labelAdminInfo;
    QLabel *labelAvatar;
    QStackedWidget *contentStack;
    QWidget *pageCompanyManagement;
    QVBoxLayout *verticalLayout_2;
    QWidget *searchWidget;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *btnAddCompany;
    QLineEdit *lineEditCompanyName;
    QLineEdit *lineEditStockCode;
    QComboBox *comboBoxIndustry;
    QPushButton *btnSearch;
    QTableWidget *tableWidgetCompanies;
    QWidget *paginationWidget;
    QHBoxLayout *horizontalLayout_4;
    QLabel *labelTotal;
    QComboBox *comboBoxPageSize;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *btnPrevPage;
    QPushButton *btnPage1;
    QPushButton *btnPage2;
    QPushButton *btnPage3;
    QPushButton *btnPage4;
    QPushButton *btnPage5;
    QPushButton *btnNextPage;
    QLabel *labelGoTo;
    QLineEdit *lineEditPage;
    QWidget *pageStockManagement;
    QVBoxLayout *verticalLayout_5;
    QWidget *stockSearchWidget;
    QHBoxLayout *horizontalLayout_5;
    QPushButton *btnAddStock;
    QLineEdit *lineEditStockSymbol;
    QLineEdit *lineEditStockName;
    QPushButton *btnStockSearch;
    QTableWidget *tableWidgetStocks;
    QWidget *stockPaginationWidget;
    QHBoxLayout *horizontalLayout_6;
    QLabel *labelStockTotal;
    QComboBox *comboBoxStockPageSize;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *btnStockPrevPage;
    QPushButton *btnStockPage1;
    QPushButton *btnStockPage2;
    QPushButton *btnStockPage3;
    QPushButton *btnStockPage4;
    QPushButton *btnStockPage5;
    QPushButton *btnStockNextPage;
    QLabel *labelStockGoTo;
    QLineEdit *lineEditStockPage;
    QWidget *pageAnnouncementManagement;
    QVBoxLayout *verticalLayout_4;
    QWidget *announcementSearchWidget;
    QHBoxLayout *horizontalLayout_Ann1;
    QLineEdit *lineEditAnnouncementTitle;
    QComboBox *comboBoxAnnouncementCompany;
    QPushButton *btnAnnouncementSearch;
    QSpacerItem *horizontalSpacer_Ann1;
    QPushButton *btnAddAnnouncement;
    QTableWidget *tableWidgetAnnouncements;
    QWidget *announcementPaginationWidget;
    QHBoxLayout *horizontalLayout_Ann2;
    QComboBox *comboBoxAnnouncementPageSize;
    QPushButton *btnAnnouncementPrevPage;
    QPushButton *btnAnnouncementPage1;
    QPushButton *btnAnnouncementPage2;
    QPushButton *btnAnnouncementPage3;
    QPushButton *btnAnnouncementPage4;
    QPushButton *btnAnnouncementPage5;
    QPushButton *btnAnnouncementNextPage;
    QSpacerItem *horizontalSpacer_6;
    QLineEdit *lineEditAnnouncementPage;
    QLabel *labelAnnouncementTotal;
    QWidget *pageUserManagement;
    QVBoxLayout *verticalLayout_6;
    QWidget *userSearchWidget;
    QHBoxLayout *horizontalLayout_7;
    QLineEdit *lineEditUserUsername;
    QLineEdit *lineEditUserRealName;
    QPushButton *btnUserSearch;
    QTableWidget *tableWidgetUsers;
    QWidget *userPaginationWidget;
    QHBoxLayout *horizontalLayout_8;
    QLabel *labelUserTotal;
    QComboBox *comboBoxUserPageSize;
    QSpacerItem *horizontalSpacer_4;
    QPushButton *btnUserPrevPage;
    QPushButton *btnUserPage1;
    QPushButton *btnUserPage2;
    QPushButton *btnUserPage3;
    QPushButton *btnUserPage4;
    QPushButton *btnUserPage5;
    QPushButton *btnUserNextPage;
    QLabel *labelUserGoTo;
    QLineEdit *lineEditUserPage;
    QWidget *pageAdminManagement;
    QVBoxLayout *verticalLayout_7;
    QWidget *adminSearchWidget;
    QHBoxLayout *horizontalLayout_9;
    QLineEdit *lineEditAdminUsername;
    QLineEdit *lineEditAdminRealName;
    QPushButton *btnAdminSearch;
    QTableWidget *tableWidgetAdmins;
    QWidget *adminPaginationWidget;
    QHBoxLayout *horizontalLayout_10;
    QLabel *labelAdminTotal;
    QComboBox *comboBoxAdminPageSize;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *btnAdminPrevPage;
    QPushButton *btnAdminPage1;
    QPushButton *btnAdminPage2;
    QPushButton *btnAdminPage3;
    QPushButton *btnAdminPage4;
    QPushButton *btnAdminPage5;
    QPushButton *btnAdminNextPage;
    QLabel *labelAdminGoTo;
    QLineEdit *lineEditAdminPage;
    QWidget *pageDataStatistics;
    QVBoxLayout *verticalLayout_8;
    QWidget *statisticsHeaderWidget;
    QHBoxLayout *horizontalLayout_11;
    QLabel *labelStatisticsTitle;
    QSpacerItem *horizontalSpacer_61;
    QWidget *statisticsContentWidget;
    QVBoxLayout *verticalLayout_9;
    QWidget *statisticsCardsWidget;
    QHBoxLayout *horizontalLayout_12;
    QWidget *cardCompanies;
    QVBoxLayout *verticalLayout_10;
    QLabel *labelCompaniesTitle;
    QLabel *labelCompaniesCount;
    QWidget *cardStocks;
    QVBoxLayout *verticalLayout_11;
    QLabel *labelStocksTitle;
    QLabel *labelStocksCount;
    QWidget *cardUsers;
    QVBoxLayout *verticalLayout_12;
    QLabel *labelUsersTitle;
    QLabel *labelUsersCount;
    QWidget *cardAnnouncements;
    QVBoxLayout *verticalLayout_13;
    QLabel *labelAnnouncementsTitle;
    QLabel *labelAnnouncementsCount;
    QWidget *statisticsDetailsWidget;
    QVBoxLayout *verticalLayout_14;
    QLabel *labelDetailsTitle;
    QTableWidget *tableWidgetStatistics;
    QWidget *pageSystemLog;
    QVBoxLayout *verticalLayout_15;
    QWidget *systemLogSearchWidget;
    QHBoxLayout *horizontalLayout_13;
    QLineEdit *lineEditSystemLogOperator;
    QSpacerItem *horizontalSpacerSystemLog1;
    QLabel *labelSystemLogStartDate;
    QDateEdit *dateEditSystemLogStart;
    QLabel *labelSystemLogEndDate;
    QDateEdit *dateEditSystemLogEnd;
    QPushButton *btnSystemLogClearFilter;
    QSpacerItem *horizontalSpacerSystemLog2;
    QPushButton *btnSystemLogSearch;
    QTableWidget *tableWidgetSystemLogs;
    QWidget *systemLogPaginationWidget;
    QHBoxLayout *horizontalLayout_14;
    QComboBox *comboBoxSystemLogPageSize;
    QPushButton *btnSystemLogPrevPage;
    QPushButton *btnSystemLogPage1;
    QPushButton *btnSystemLogPage2;
    QPushButton *btnSystemLogPage3;
    QPushButton *btnSystemLogPage4;
    QPushButton *btnSystemLogPage5;
    QPushButton *btnSystemLogNextPage;
    QSpacerItem *horizontalSpacer_7;
    QLineEdit *lineEditSystemLogPage;
    QLabel *labelSystemLogTotal;
    QMenuBar *menuBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *AdminMainWindow)
    {
        if (AdminMainWindow->objectName().isEmpty())
            AdminMainWindow->setObjectName("AdminMainWindow");
        AdminMainWindow->resize(1000, 600);
        centralWidget = new QWidget(AdminMainWindow);
        centralWidget->setObjectName("centralWidget");
        horizontalLayout = new QHBoxLayout(centralWidget);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName("horizontalLayout");
        navWidget = new QWidget(centralWidget);
        navWidget->setObjectName("navWidget");
        navWidget->setMinimumSize(QSize(180, 16777215));
        navWidget->setMaximumSize(QSize(180, 16777215));
        navWidget->setStyleSheet(QString::fromUtf8("background-color: #2c3e50;"));
        verticalLayout_3 = new QVBoxLayout(navWidget);
        verticalLayout_3->setSpacing(6);
        verticalLayout_3->setContentsMargins(11, 11, 11, 11);
        verticalLayout_3->setObjectName("verticalLayout_3");
        label_3 = new QLabel(navWidget);
        label_3->setObjectName("label_3");
        label_3->setStyleSheet(QString::fromUtf8("color: #ecf0f1; font-size: 14px; font-weight: bold; padding: 10px;"));

        verticalLayout_3->addWidget(label_3);

        btnCompanyManagement = new QPushButton(navWidget);
        btnCompanyManagement->setObjectName("btnCompanyManagement");
        btnCompanyManagement->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #34495e; color: #ecf0f1; border: none; padding: 10px; text-align: left; } QPushButton:hover { background-color: #3498db; } QPushButton:pressed { background-color: #2980b9; }"));

        verticalLayout_3->addWidget(btnCompanyManagement);

        btnStockManagement = new QPushButton(navWidget);
        btnStockManagement->setObjectName("btnStockManagement");
        btnStockManagement->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #34495e; color: #ecf0f1; border: none; padding: 10px; text-align: left; } QPushButton:hover { background-color: #3498db; } QPushButton:pressed { background-color: #2980b9; }"));

        verticalLayout_3->addWidget(btnStockManagement);

        btnAnnouncementManagement = new QPushButton(navWidget);
        btnAnnouncementManagement->setObjectName("btnAnnouncementManagement");
        btnAnnouncementManagement->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #34495e; color: #ecf0f1; border: none; padding: 10px; text-align: left; } QPushButton:hover { background-color: #3498db; } QPushButton:pressed { background-color: #2980b9; }"));

        verticalLayout_3->addWidget(btnAnnouncementManagement);

        labelUser = new QLabel(navWidget);
        labelUser->setObjectName("labelUser");
        labelUser->setStyleSheet(QString::fromUtf8("color: #ecf0f1; font-size: 14px; font-weight: bold; padding: 10px; margin-top: 20px;"));

        verticalLayout_3->addWidget(labelUser);

        btnUserManagement = new QPushButton(navWidget);
        btnUserManagement->setObjectName("btnUserManagement");
        btnUserManagement->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #34495e; color: #ecf0f1; border: none; padding: 10px; text-align: left; } QPushButton:hover { background-color: #3498db; } QPushButton:pressed { background-color: #2980b9; }"));

        verticalLayout_3->addWidget(btnUserManagement);

        btnAdminManagement = new QPushButton(navWidget);
        btnAdminManagement->setObjectName("btnAdminManagement");
        btnAdminManagement->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #34495e; color: #ecf0f1; border: none; padding: 10px; text-align: left; } QPushButton:hover { background-color: #3498db; } QPushButton:pressed { background-color: #2980b9; }"));

        verticalLayout_3->addWidget(btnAdminManagement);

        labelSystem = new QLabel(navWidget);
        labelSystem->setObjectName("labelSystem");
        labelSystem->setStyleSheet(QString::fromUtf8("color: #ecf0f1; font-size: 14px; font-weight: bold; padding: 10px; margin-top: 20px;"));

        verticalLayout_3->addWidget(labelSystem);

        btnDataStatistics = new QPushButton(navWidget);
        btnDataStatistics->setObjectName("btnDataStatistics");
        btnDataStatistics->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #34495e; color: #ecf0f1; border: none; padding: 10px; text-align: left; } QPushButton:hover { background-color: #3498db; } QPushButton:pressed { background-color: #2980b9; }"));

        verticalLayout_3->addWidget(btnDataStatistics);

        btnSystemLog = new QPushButton(navWidget);
        btnSystemLog->setObjectName("btnSystemLog");
        btnSystemLog->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #34495e; color: #ecf0f1; border: none; padding: 10px; text-align: left; } QPushButton:hover { background-color: #3498db; } QPushButton:pressed { background-color: #2980b9; }"));

        verticalLayout_3->addWidget(btnSystemLog);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_3->addItem(verticalSpacer);


        horizontalLayout->addWidget(navWidget);

        contentWidget = new QWidget(centralWidget);
        contentWidget->setObjectName("contentWidget");
        contentWidget->setStyleSheet(QString::fromUtf8("background-color: #ecf0f1;"));
        verticalLayout = new QVBoxLayout(contentWidget);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        headerWidget = new QWidget(contentWidget);
        headerWidget->setObjectName("headerWidget");
        headerWidget->setStyleSheet(QString::fromUtf8("background-color: #3498db;"));
        horizontalLayout_2 = new QHBoxLayout(headerWidget);
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        labelTitle = new QLabel(headerWidget);
        labelTitle->setObjectName("labelTitle");
        labelTitle->setStyleSheet(QString::fromUtf8("color: white; font-size: 18px; font-weight: bold; padding: 10px;"));

        horizontalLayout_2->addWidget(labelTitle);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        labelAdminInfo = new QLabel(headerWidget);
        labelAdminInfo->setObjectName("labelAdminInfo");
        labelAdminInfo->setStyleSheet(QString::fromUtf8("color: white; padding: 10px;"));

        horizontalLayout_2->addWidget(labelAdminInfo);

        labelAvatar = new QLabel(headerWidget);
        labelAvatar->setObjectName("labelAvatar");
        labelAvatar->setMinimumSize(QSize(40, 40));
        labelAvatar->setMaximumSize(QSize(40, 40));
        labelAvatar->setStyleSheet(QString::fromUtf8("background-color: #2c3e50; border-radius: 20px; color: white; text-align: center; line-height: 40px;"));
        labelAvatar->setAlignment(Qt::AlignCenter);

        horizontalLayout_2->addWidget(labelAvatar);


        verticalLayout->addWidget(headerWidget);

        contentStack = new QStackedWidget(contentWidget);
        contentStack->setObjectName("contentStack");
        pageCompanyManagement = new QWidget();
        pageCompanyManagement->setObjectName("pageCompanyManagement");
        verticalLayout_2 = new QVBoxLayout(pageCompanyManagement);
        verticalLayout_2->setSpacing(6);
        verticalLayout_2->setContentsMargins(11, 11, 11, 11);
        verticalLayout_2->setObjectName("verticalLayout_2");
        searchWidget = new QWidget(pageCompanyManagement);
        searchWidget->setObjectName("searchWidget");
        searchWidget->setStyleSheet(QString::fromUtf8("background-color: white; padding: 10px;"));
        horizontalLayout_3 = new QHBoxLayout(searchWidget);
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        btnAddCompany = new QPushButton(searchWidget);
        btnAddCompany->setObjectName("btnAddCompany");
        btnAddCompany->setStyleSheet(QString::fromUtf8("background-color: #27ae60; color: white; border: none; padding: 5px 10px;"));

        horizontalLayout_3->addWidget(btnAddCompany);

        lineEditCompanyName = new QLineEdit(searchWidget);
        lineEditCompanyName->setObjectName("lineEditCompanyName");

        horizontalLayout_3->addWidget(lineEditCompanyName);

        lineEditStockCode = new QLineEdit(searchWidget);
        lineEditStockCode->setObjectName("lineEditStockCode");

        horizontalLayout_3->addWidget(lineEditStockCode);

        comboBoxIndustry = new QComboBox(searchWidget);
        comboBoxIndustry->setObjectName("comboBoxIndustry");
        comboBoxIndustry->setMinimumSize(QSize(200, 0));

        horizontalLayout_3->addWidget(comboBoxIndustry);

        btnSearch = new QPushButton(searchWidget);
        btnSearch->setObjectName("btnSearch");

        horizontalLayout_3->addWidget(btnSearch);


        verticalLayout_2->addWidget(searchWidget);

        tableWidgetCompanies = new QTableWidget(pageCompanyManagement);
        if (tableWidgetCompanies->columnCount() < 9)
            tableWidgetCompanies->setColumnCount(9);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableWidgetCompanies->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableWidgetCompanies->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tableWidgetCompanies->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tableWidgetCompanies->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tableWidgetCompanies->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        tableWidgetCompanies->setHorizontalHeaderItem(5, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        tableWidgetCompanies->setHorizontalHeaderItem(6, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        tableWidgetCompanies->setHorizontalHeaderItem(7, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        tableWidgetCompanies->setHorizontalHeaderItem(8, __qtablewidgetitem8);
        tableWidgetCompanies->setObjectName("tableWidgetCompanies");
        tableWidgetCompanies->setStyleSheet(QString::fromUtf8("background-color: white;"));

        verticalLayout_2->addWidget(tableWidgetCompanies);

        paginationWidget = new QWidget(pageCompanyManagement);
        paginationWidget->setObjectName("paginationWidget");
        paginationWidget->setStyleSheet(QString::fromUtf8("background-color: white; padding: 10px;"));
        horizontalLayout_4 = new QHBoxLayout(paginationWidget);
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        horizontalLayout_4->setContentsMargins(0, 0, 0, 0);
        labelTotal = new QLabel(paginationWidget);
        labelTotal->setObjectName("labelTotal");

        horizontalLayout_4->addWidget(labelTotal);

        comboBoxPageSize = new QComboBox(paginationWidget);
        comboBoxPageSize->addItem(QString());
        comboBoxPageSize->addItem(QString());
        comboBoxPageSize->addItem(QString());
        comboBoxPageSize->setObjectName("comboBoxPageSize");

        horizontalLayout_4->addWidget(comboBoxPageSize);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_2);

        btnPrevPage = new QPushButton(paginationWidget);
        btnPrevPage->setObjectName("btnPrevPage");

        horizontalLayout_4->addWidget(btnPrevPage);

        btnPage1 = new QPushButton(paginationWidget);
        btnPage1->setObjectName("btnPage1");
        btnPage1->setStyleSheet(QString::fromUtf8("background-color: #3498db; color: white;"));

        horizontalLayout_4->addWidget(btnPage1);

        btnPage2 = new QPushButton(paginationWidget);
        btnPage2->setObjectName("btnPage2");

        horizontalLayout_4->addWidget(btnPage2);

        btnPage3 = new QPushButton(paginationWidget);
        btnPage3->setObjectName("btnPage3");

        horizontalLayout_4->addWidget(btnPage3);

        btnPage4 = new QPushButton(paginationWidget);
        btnPage4->setObjectName("btnPage4");

        horizontalLayout_4->addWidget(btnPage4);

        btnPage5 = new QPushButton(paginationWidget);
        btnPage5->setObjectName("btnPage5");

        horizontalLayout_4->addWidget(btnPage5);

        btnNextPage = new QPushButton(paginationWidget);
        btnNextPage->setObjectName("btnNextPage");

        horizontalLayout_4->addWidget(btnNextPage);

        labelGoTo = new QLabel(paginationWidget);
        labelGoTo->setObjectName("labelGoTo");

        horizontalLayout_4->addWidget(labelGoTo);

        lineEditPage = new QLineEdit(paginationWidget);
        lineEditPage->setObjectName("lineEditPage");
        lineEditPage->setMaximumSize(QSize(40, 16777215));

        horizontalLayout_4->addWidget(lineEditPage);


        verticalLayout_2->addWidget(paginationWidget);

        contentStack->addWidget(pageCompanyManagement);
        pageStockManagement = new QWidget();
        pageStockManagement->setObjectName("pageStockManagement");
        verticalLayout_5 = new QVBoxLayout(pageStockManagement);
        verticalLayout_5->setSpacing(6);
        verticalLayout_5->setContentsMargins(11, 11, 11, 11);
        verticalLayout_5->setObjectName("verticalLayout_5");
        stockSearchWidget = new QWidget(pageStockManagement);
        stockSearchWidget->setObjectName("stockSearchWidget");
        stockSearchWidget->setStyleSheet(QString::fromUtf8("background-color: white; padding: 10px;"));
        horizontalLayout_5 = new QHBoxLayout(stockSearchWidget);
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        horizontalLayout_5->setContentsMargins(0, 0, 0, 0);
        btnAddStock = new QPushButton(stockSearchWidget);
        btnAddStock->setObjectName("btnAddStock");
        btnAddStock->setStyleSheet(QString::fromUtf8("background-color: #27ae60; color: white; border: none; padding: 5px 10px;"));

        horizontalLayout_5->addWidget(btnAddStock);

        lineEditStockSymbol = new QLineEdit(stockSearchWidget);
        lineEditStockSymbol->setObjectName("lineEditStockSymbol");

        horizontalLayout_5->addWidget(lineEditStockSymbol);

        lineEditStockName = new QLineEdit(stockSearchWidget);
        lineEditStockName->setObjectName("lineEditStockName");

        horizontalLayout_5->addWidget(lineEditStockName);

        btnStockSearch = new QPushButton(stockSearchWidget);
        btnStockSearch->setObjectName("btnStockSearch");

        horizontalLayout_5->addWidget(btnStockSearch);


        verticalLayout_5->addWidget(stockSearchWidget);

        tableWidgetStocks = new QTableWidget(pageStockManagement);
        if (tableWidgetStocks->columnCount() < 5)
            tableWidgetStocks->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        tableWidgetStocks->setHorizontalHeaderItem(0, __qtablewidgetitem9);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        tableWidgetStocks->setHorizontalHeaderItem(1, __qtablewidgetitem10);
        QTableWidgetItem *__qtablewidgetitem11 = new QTableWidgetItem();
        tableWidgetStocks->setHorizontalHeaderItem(2, __qtablewidgetitem11);
        QTableWidgetItem *__qtablewidgetitem12 = new QTableWidgetItem();
        tableWidgetStocks->setHorizontalHeaderItem(3, __qtablewidgetitem12);
        QTableWidgetItem *__qtablewidgetitem13 = new QTableWidgetItem();
        tableWidgetStocks->setHorizontalHeaderItem(4, __qtablewidgetitem13);
        tableWidgetStocks->setObjectName("tableWidgetStocks");
        tableWidgetStocks->setStyleSheet(QString::fromUtf8("background-color: white;"));

        verticalLayout_5->addWidget(tableWidgetStocks);

        stockPaginationWidget = new QWidget(pageStockManagement);
        stockPaginationWidget->setObjectName("stockPaginationWidget");
        stockPaginationWidget->setStyleSheet(QString::fromUtf8("background-color: white; padding: 10px;"));
        horizontalLayout_6 = new QHBoxLayout(stockPaginationWidget);
        horizontalLayout_6->setSpacing(6);
        horizontalLayout_6->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        horizontalLayout_6->setContentsMargins(0, 0, 0, 0);
        labelStockTotal = new QLabel(stockPaginationWidget);
        labelStockTotal->setObjectName("labelStockTotal");

        horizontalLayout_6->addWidget(labelStockTotal);

        comboBoxStockPageSize = new QComboBox(stockPaginationWidget);
        comboBoxStockPageSize->addItem(QString());
        comboBoxStockPageSize->addItem(QString());
        comboBoxStockPageSize->addItem(QString());
        comboBoxStockPageSize->setObjectName("comboBoxStockPageSize");

        horizontalLayout_6->addWidget(comboBoxStockPageSize);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_3);

        btnStockPrevPage = new QPushButton(stockPaginationWidget);
        btnStockPrevPage->setObjectName("btnStockPrevPage");

        horizontalLayout_6->addWidget(btnStockPrevPage);

        btnStockPage1 = new QPushButton(stockPaginationWidget);
        btnStockPage1->setObjectName("btnStockPage1");
        btnStockPage1->setStyleSheet(QString::fromUtf8("background-color: #3498db; color: white;"));

        horizontalLayout_6->addWidget(btnStockPage1);

        btnStockPage2 = new QPushButton(stockPaginationWidget);
        btnStockPage2->setObjectName("btnStockPage2");

        horizontalLayout_6->addWidget(btnStockPage2);

        btnStockPage3 = new QPushButton(stockPaginationWidget);
        btnStockPage3->setObjectName("btnStockPage3");

        horizontalLayout_6->addWidget(btnStockPage3);

        btnStockPage4 = new QPushButton(stockPaginationWidget);
        btnStockPage4->setObjectName("btnStockPage4");

        horizontalLayout_6->addWidget(btnStockPage4);

        btnStockPage5 = new QPushButton(stockPaginationWidget);
        btnStockPage5->setObjectName("btnStockPage5");

        horizontalLayout_6->addWidget(btnStockPage5);

        btnStockNextPage = new QPushButton(stockPaginationWidget);
        btnStockNextPage->setObjectName("btnStockNextPage");

        horizontalLayout_6->addWidget(btnStockNextPage);

        labelStockGoTo = new QLabel(stockPaginationWidget);
        labelStockGoTo->setObjectName("labelStockGoTo");

        horizontalLayout_6->addWidget(labelStockGoTo);

        lineEditStockPage = new QLineEdit(stockPaginationWidget);
        lineEditStockPage->setObjectName("lineEditStockPage");
        lineEditStockPage->setMaximumSize(QSize(40, 16777215));

        horizontalLayout_6->addWidget(lineEditStockPage);


        verticalLayout_5->addWidget(stockPaginationWidget);

        contentStack->addWidget(pageStockManagement);
        pageAnnouncementManagement = new QWidget();
        pageAnnouncementManagement->setObjectName("pageAnnouncementManagement");
        verticalLayout_4 = new QVBoxLayout(pageAnnouncementManagement);
        verticalLayout_4->setSpacing(6);
        verticalLayout_4->setContentsMargins(11, 11, 11, 11);
        verticalLayout_4->setObjectName("verticalLayout_4");
        announcementSearchWidget = new QWidget(pageAnnouncementManagement);
        announcementSearchWidget->setObjectName("announcementSearchWidget");
        announcementSearchWidget->setStyleSheet(QString::fromUtf8("background-color: white; padding: 10px;"));
        horizontalLayout_Ann1 = new QHBoxLayout(announcementSearchWidget);
        horizontalLayout_Ann1->setSpacing(6);
        horizontalLayout_Ann1->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_Ann1->setObjectName("horizontalLayout_Ann1");
        horizontalLayout_Ann1->setContentsMargins(0, 0, 0, 0);
        lineEditAnnouncementTitle = new QLineEdit(announcementSearchWidget);
        lineEditAnnouncementTitle->setObjectName("lineEditAnnouncementTitle");

        horizontalLayout_Ann1->addWidget(lineEditAnnouncementTitle);

        comboBoxAnnouncementCompany = new QComboBox(announcementSearchWidget);
        comboBoxAnnouncementCompany->setObjectName("comboBoxAnnouncementCompany");
        comboBoxAnnouncementCompany->setMinimumSize(QSize(200, 0));

        horizontalLayout_Ann1->addWidget(comboBoxAnnouncementCompany);

        btnAnnouncementSearch = new QPushButton(announcementSearchWidget);
        btnAnnouncementSearch->setObjectName("btnAnnouncementSearch");

        horizontalLayout_Ann1->addWidget(btnAnnouncementSearch);

        horizontalSpacer_Ann1 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_Ann1->addItem(horizontalSpacer_Ann1);

        btnAddAnnouncement = new QPushButton(announcementSearchWidget);
        btnAddAnnouncement->setObjectName("btnAddAnnouncement");
        btnAddAnnouncement->setStyleSheet(QString::fromUtf8("background-color: #27ae60; color: white; border: none; padding: 5px 15px; font-size: 14px;"));

        horizontalLayout_Ann1->addWidget(btnAddAnnouncement);


        verticalLayout_4->addWidget(announcementSearchWidget);

        tableWidgetAnnouncements = new QTableWidget(pageAnnouncementManagement);
        if (tableWidgetAnnouncements->columnCount() < 7)
            tableWidgetAnnouncements->setColumnCount(7);
        QTableWidgetItem *__qtablewidgetitem14 = new QTableWidgetItem();
        tableWidgetAnnouncements->setHorizontalHeaderItem(0, __qtablewidgetitem14);
        QTableWidgetItem *__qtablewidgetitem15 = new QTableWidgetItem();
        tableWidgetAnnouncements->setHorizontalHeaderItem(1, __qtablewidgetitem15);
        QTableWidgetItem *__qtablewidgetitem16 = new QTableWidgetItem();
        tableWidgetAnnouncements->setHorizontalHeaderItem(2, __qtablewidgetitem16);
        QTableWidgetItem *__qtablewidgetitem17 = new QTableWidgetItem();
        tableWidgetAnnouncements->setHorizontalHeaderItem(3, __qtablewidgetitem17);
        QTableWidgetItem *__qtablewidgetitem18 = new QTableWidgetItem();
        tableWidgetAnnouncements->setHorizontalHeaderItem(4, __qtablewidgetitem18);
        QTableWidgetItem *__qtablewidgetitem19 = new QTableWidgetItem();
        tableWidgetAnnouncements->setHorizontalHeaderItem(5, __qtablewidgetitem19);
        QTableWidgetItem *__qtablewidgetitem20 = new QTableWidgetItem();
        tableWidgetAnnouncements->setHorizontalHeaderItem(6, __qtablewidgetitem20);
        tableWidgetAnnouncements->setObjectName("tableWidgetAnnouncements");
        tableWidgetAnnouncements->setStyleSheet(QString::fromUtf8("background-color: white;"));

        verticalLayout_4->addWidget(tableWidgetAnnouncements);

        announcementPaginationWidget = new QWidget(pageAnnouncementManagement);
        announcementPaginationWidget->setObjectName("announcementPaginationWidget");
        announcementPaginationWidget->setStyleSheet(QString::fromUtf8("background-color: white; padding: 10px;"));
        horizontalLayout_Ann2 = new QHBoxLayout(announcementPaginationWidget);
        horizontalLayout_Ann2->setSpacing(6);
        horizontalLayout_Ann2->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_Ann2->setObjectName("horizontalLayout_Ann2");
        horizontalLayout_Ann2->setContentsMargins(0, 0, 0, 0);
        comboBoxAnnouncementPageSize = new QComboBox(announcementPaginationWidget);
        comboBoxAnnouncementPageSize->addItem(QString());
        comboBoxAnnouncementPageSize->addItem(QString());
        comboBoxAnnouncementPageSize->addItem(QString());
        comboBoxAnnouncementPageSize->setObjectName("comboBoxAnnouncementPageSize");

        horizontalLayout_Ann2->addWidget(comboBoxAnnouncementPageSize);

        btnAnnouncementPrevPage = new QPushButton(announcementPaginationWidget);
        btnAnnouncementPrevPage->setObjectName("btnAnnouncementPrevPage");

        horizontalLayout_Ann2->addWidget(btnAnnouncementPrevPage);

        btnAnnouncementPage1 = new QPushButton(announcementPaginationWidget);
        btnAnnouncementPage1->setObjectName("btnAnnouncementPage1");

        horizontalLayout_Ann2->addWidget(btnAnnouncementPage1);

        btnAnnouncementPage2 = new QPushButton(announcementPaginationWidget);
        btnAnnouncementPage2->setObjectName("btnAnnouncementPage2");

        horizontalLayout_Ann2->addWidget(btnAnnouncementPage2);

        btnAnnouncementPage3 = new QPushButton(announcementPaginationWidget);
        btnAnnouncementPage3->setObjectName("btnAnnouncementPage3");

        horizontalLayout_Ann2->addWidget(btnAnnouncementPage3);

        btnAnnouncementPage4 = new QPushButton(announcementPaginationWidget);
        btnAnnouncementPage4->setObjectName("btnAnnouncementPage4");

        horizontalLayout_Ann2->addWidget(btnAnnouncementPage4);

        btnAnnouncementPage5 = new QPushButton(announcementPaginationWidget);
        btnAnnouncementPage5->setObjectName("btnAnnouncementPage5");

        horizontalLayout_Ann2->addWidget(btnAnnouncementPage5);

        btnAnnouncementNextPage = new QPushButton(announcementPaginationWidget);
        btnAnnouncementNextPage->setObjectName("btnAnnouncementNextPage");

        horizontalLayout_Ann2->addWidget(btnAnnouncementNextPage);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_Ann2->addItem(horizontalSpacer_6);

        lineEditAnnouncementPage = new QLineEdit(announcementPaginationWidget);
        lineEditAnnouncementPage->setObjectName("lineEditAnnouncementPage");
        lineEditAnnouncementPage->setReadOnly(true);

        horizontalLayout_Ann2->addWidget(lineEditAnnouncementPage);

        labelAnnouncementTotal = new QLabel(announcementPaginationWidget);
        labelAnnouncementTotal->setObjectName("labelAnnouncementTotal");

        horizontalLayout_Ann2->addWidget(labelAnnouncementTotal);


        verticalLayout_4->addWidget(announcementPaginationWidget);

        contentStack->addWidget(pageAnnouncementManagement);
        pageUserManagement = new QWidget();
        pageUserManagement->setObjectName("pageUserManagement");
        verticalLayout_6 = new QVBoxLayout(pageUserManagement);
        verticalLayout_6->setSpacing(6);
        verticalLayout_6->setContentsMargins(11, 11, 11, 11);
        verticalLayout_6->setObjectName("verticalLayout_6");
        userSearchWidget = new QWidget(pageUserManagement);
        userSearchWidget->setObjectName("userSearchWidget");
        userSearchWidget->setStyleSheet(QString::fromUtf8("background-color: white; padding: 10px;"));
        horizontalLayout_7 = new QHBoxLayout(userSearchWidget);
        horizontalLayout_7->setSpacing(6);
        horizontalLayout_7->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        horizontalLayout_7->setContentsMargins(0, 0, 0, 0);
        lineEditUserUsername = new QLineEdit(userSearchWidget);
        lineEditUserUsername->setObjectName("lineEditUserUsername");

        horizontalLayout_7->addWidget(lineEditUserUsername);

        lineEditUserRealName = new QLineEdit(userSearchWidget);
        lineEditUserRealName->setObjectName("lineEditUserRealName");

        horizontalLayout_7->addWidget(lineEditUserRealName);

        btnUserSearch = new QPushButton(userSearchWidget);
        btnUserSearch->setObjectName("btnUserSearch");

        horizontalLayout_7->addWidget(btnUserSearch);


        verticalLayout_6->addWidget(userSearchWidget);

        tableWidgetUsers = new QTableWidget(pageUserManagement);
        if (tableWidgetUsers->columnCount() < 9)
            tableWidgetUsers->setColumnCount(9);
        QTableWidgetItem *__qtablewidgetitem21 = new QTableWidgetItem();
        tableWidgetUsers->setHorizontalHeaderItem(0, __qtablewidgetitem21);
        QTableWidgetItem *__qtablewidgetitem22 = new QTableWidgetItem();
        tableWidgetUsers->setHorizontalHeaderItem(1, __qtablewidgetitem22);
        QTableWidgetItem *__qtablewidgetitem23 = new QTableWidgetItem();
        tableWidgetUsers->setHorizontalHeaderItem(2, __qtablewidgetitem23);
        QTableWidgetItem *__qtablewidgetitem24 = new QTableWidgetItem();
        tableWidgetUsers->setHorizontalHeaderItem(3, __qtablewidgetitem24);
        QTableWidgetItem *__qtablewidgetitem25 = new QTableWidgetItem();
        tableWidgetUsers->setHorizontalHeaderItem(4, __qtablewidgetitem25);
        QTableWidgetItem *__qtablewidgetitem26 = new QTableWidgetItem();
        tableWidgetUsers->setHorizontalHeaderItem(5, __qtablewidgetitem26);
        QTableWidgetItem *__qtablewidgetitem27 = new QTableWidgetItem();
        tableWidgetUsers->setHorizontalHeaderItem(6, __qtablewidgetitem27);
        QTableWidgetItem *__qtablewidgetitem28 = new QTableWidgetItem();
        tableWidgetUsers->setHorizontalHeaderItem(7, __qtablewidgetitem28);
        QTableWidgetItem *__qtablewidgetitem29 = new QTableWidgetItem();
        tableWidgetUsers->setHorizontalHeaderItem(8, __qtablewidgetitem29);
        tableWidgetUsers->setObjectName("tableWidgetUsers");
        tableWidgetUsers->setStyleSheet(QString::fromUtf8("background-color: white;"));

        verticalLayout_6->addWidget(tableWidgetUsers);

        userPaginationWidget = new QWidget(pageUserManagement);
        userPaginationWidget->setObjectName("userPaginationWidget");
        userPaginationWidget->setStyleSheet(QString::fromUtf8("background-color: white; padding: 10px;"));
        horizontalLayout_8 = new QHBoxLayout(userPaginationWidget);
        horizontalLayout_8->setSpacing(6);
        horizontalLayout_8->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_8->setObjectName("horizontalLayout_8");
        horizontalLayout_8->setContentsMargins(0, 0, 0, 0);
        labelUserTotal = new QLabel(userPaginationWidget);
        labelUserTotal->setObjectName("labelUserTotal");

        horizontalLayout_8->addWidget(labelUserTotal);

        comboBoxUserPageSize = new QComboBox(userPaginationWidget);
        comboBoxUserPageSize->addItem(QString());
        comboBoxUserPageSize->addItem(QString());
        comboBoxUserPageSize->addItem(QString());
        comboBoxUserPageSize->setObjectName("comboBoxUserPageSize");

        horizontalLayout_8->addWidget(comboBoxUserPageSize);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_4);

        btnUserPrevPage = new QPushButton(userPaginationWidget);
        btnUserPrevPage->setObjectName("btnUserPrevPage");

        horizontalLayout_8->addWidget(btnUserPrevPage);

        btnUserPage1 = new QPushButton(userPaginationWidget);
        btnUserPage1->setObjectName("btnUserPage1");
        btnUserPage1->setStyleSheet(QString::fromUtf8("background-color: #3498db; color: white;"));

        horizontalLayout_8->addWidget(btnUserPage1);

        btnUserPage2 = new QPushButton(userPaginationWidget);
        btnUserPage2->setObjectName("btnUserPage2");

        horizontalLayout_8->addWidget(btnUserPage2);

        btnUserPage3 = new QPushButton(userPaginationWidget);
        btnUserPage3->setObjectName("btnUserPage3");

        horizontalLayout_8->addWidget(btnUserPage3);

        btnUserPage4 = new QPushButton(userPaginationWidget);
        btnUserPage4->setObjectName("btnUserPage4");

        horizontalLayout_8->addWidget(btnUserPage4);

        btnUserPage5 = new QPushButton(userPaginationWidget);
        btnUserPage5->setObjectName("btnUserPage5");

        horizontalLayout_8->addWidget(btnUserPage5);

        btnUserNextPage = new QPushButton(userPaginationWidget);
        btnUserNextPage->setObjectName("btnUserNextPage");

        horizontalLayout_8->addWidget(btnUserNextPage);

        labelUserGoTo = new QLabel(userPaginationWidget);
        labelUserGoTo->setObjectName("labelUserGoTo");

        horizontalLayout_8->addWidget(labelUserGoTo);

        lineEditUserPage = new QLineEdit(userPaginationWidget);
        lineEditUserPage->setObjectName("lineEditUserPage");
        lineEditUserPage->setMaximumSize(QSize(40, 16777215));

        horizontalLayout_8->addWidget(lineEditUserPage);


        verticalLayout_6->addWidget(userPaginationWidget);

        contentStack->addWidget(pageUserManagement);
        pageAdminManagement = new QWidget();
        pageAdminManagement->setObjectName("pageAdminManagement");
        verticalLayout_7 = new QVBoxLayout(pageAdminManagement);
        verticalLayout_7->setSpacing(6);
        verticalLayout_7->setContentsMargins(11, 11, 11, 11);
        verticalLayout_7->setObjectName("verticalLayout_7");
        adminSearchWidget = new QWidget(pageAdminManagement);
        adminSearchWidget->setObjectName("adminSearchWidget");
        adminSearchWidget->setStyleSheet(QString::fromUtf8("background-color: white; padding: 10px;"));
        horizontalLayout_9 = new QHBoxLayout(adminSearchWidget);
        horizontalLayout_9->setSpacing(6);
        horizontalLayout_9->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_9->setObjectName("horizontalLayout_9");
        horizontalLayout_9->setContentsMargins(0, 0, 0, 0);
        lineEditAdminUsername = new QLineEdit(adminSearchWidget);
        lineEditAdminUsername->setObjectName("lineEditAdminUsername");

        horizontalLayout_9->addWidget(lineEditAdminUsername);

        lineEditAdminRealName = new QLineEdit(adminSearchWidget);
        lineEditAdminRealName->setObjectName("lineEditAdminRealName");

        horizontalLayout_9->addWidget(lineEditAdminRealName);

        btnAdminSearch = new QPushButton(adminSearchWidget);
        btnAdminSearch->setObjectName("btnAdminSearch");

        horizontalLayout_9->addWidget(btnAdminSearch);


        verticalLayout_7->addWidget(adminSearchWidget);

        tableWidgetAdmins = new QTableWidget(pageAdminManagement);
        if (tableWidgetAdmins->columnCount() < 9)
            tableWidgetAdmins->setColumnCount(9);
        QTableWidgetItem *__qtablewidgetitem30 = new QTableWidgetItem();
        tableWidgetAdmins->setHorizontalHeaderItem(0, __qtablewidgetitem30);
        QTableWidgetItem *__qtablewidgetitem31 = new QTableWidgetItem();
        tableWidgetAdmins->setHorizontalHeaderItem(1, __qtablewidgetitem31);
        QTableWidgetItem *__qtablewidgetitem32 = new QTableWidgetItem();
        tableWidgetAdmins->setHorizontalHeaderItem(2, __qtablewidgetitem32);
        QTableWidgetItem *__qtablewidgetitem33 = new QTableWidgetItem();
        tableWidgetAdmins->setHorizontalHeaderItem(3, __qtablewidgetitem33);
        QTableWidgetItem *__qtablewidgetitem34 = new QTableWidgetItem();
        tableWidgetAdmins->setHorizontalHeaderItem(4, __qtablewidgetitem34);
        QTableWidgetItem *__qtablewidgetitem35 = new QTableWidgetItem();
        tableWidgetAdmins->setHorizontalHeaderItem(5, __qtablewidgetitem35);
        QTableWidgetItem *__qtablewidgetitem36 = new QTableWidgetItem();
        tableWidgetAdmins->setHorizontalHeaderItem(6, __qtablewidgetitem36);
        QTableWidgetItem *__qtablewidgetitem37 = new QTableWidgetItem();
        tableWidgetAdmins->setHorizontalHeaderItem(7, __qtablewidgetitem37);
        QTableWidgetItem *__qtablewidgetitem38 = new QTableWidgetItem();
        tableWidgetAdmins->setHorizontalHeaderItem(8, __qtablewidgetitem38);
        tableWidgetAdmins->setObjectName("tableWidgetAdmins");
        tableWidgetAdmins->setStyleSheet(QString::fromUtf8("background-color: white;"));

        verticalLayout_7->addWidget(tableWidgetAdmins);

        adminPaginationWidget = new QWidget(pageAdminManagement);
        adminPaginationWidget->setObjectName("adminPaginationWidget");
        adminPaginationWidget->setStyleSheet(QString::fromUtf8("background-color: white; padding: 10px;"));
        horizontalLayout_10 = new QHBoxLayout(adminPaginationWidget);
        horizontalLayout_10->setSpacing(6);
        horizontalLayout_10->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_10->setObjectName("horizontalLayout_10");
        horizontalLayout_10->setContentsMargins(0, 0, 0, 0);
        labelAdminTotal = new QLabel(adminPaginationWidget);
        labelAdminTotal->setObjectName("labelAdminTotal");

        horizontalLayout_10->addWidget(labelAdminTotal);

        comboBoxAdminPageSize = new QComboBox(adminPaginationWidget);
        comboBoxAdminPageSize->addItem(QString());
        comboBoxAdminPageSize->addItem(QString());
        comboBoxAdminPageSize->addItem(QString());
        comboBoxAdminPageSize->setObjectName("comboBoxAdminPageSize");

        horizontalLayout_10->addWidget(comboBoxAdminPageSize);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_10->addItem(horizontalSpacer_5);

        btnAdminPrevPage = new QPushButton(adminPaginationWidget);
        btnAdminPrevPage->setObjectName("btnAdminPrevPage");

        horizontalLayout_10->addWidget(btnAdminPrevPage);

        btnAdminPage1 = new QPushButton(adminPaginationWidget);
        btnAdminPage1->setObjectName("btnAdminPage1");
        btnAdminPage1->setStyleSheet(QString::fromUtf8("background-color: #3498db; color: white;"));

        horizontalLayout_10->addWidget(btnAdminPage1);

        btnAdminPage2 = new QPushButton(adminPaginationWidget);
        btnAdminPage2->setObjectName("btnAdminPage2");

        horizontalLayout_10->addWidget(btnAdminPage2);

        btnAdminPage3 = new QPushButton(adminPaginationWidget);
        btnAdminPage3->setObjectName("btnAdminPage3");

        horizontalLayout_10->addWidget(btnAdminPage3);

        btnAdminPage4 = new QPushButton(adminPaginationWidget);
        btnAdminPage4->setObjectName("btnAdminPage4");

        horizontalLayout_10->addWidget(btnAdminPage4);

        btnAdminPage5 = new QPushButton(adminPaginationWidget);
        btnAdminPage5->setObjectName("btnAdminPage5");

        horizontalLayout_10->addWidget(btnAdminPage5);

        btnAdminNextPage = new QPushButton(adminPaginationWidget);
        btnAdminNextPage->setObjectName("btnAdminNextPage");

        horizontalLayout_10->addWidget(btnAdminNextPage);

        labelAdminGoTo = new QLabel(adminPaginationWidget);
        labelAdminGoTo->setObjectName("labelAdminGoTo");

        horizontalLayout_10->addWidget(labelAdminGoTo);

        lineEditAdminPage = new QLineEdit(adminPaginationWidget);
        lineEditAdminPage->setObjectName("lineEditAdminPage");
        lineEditAdminPage->setMaximumSize(QSize(40, 16777215));

        horizontalLayout_10->addWidget(lineEditAdminPage);


        verticalLayout_7->addWidget(adminPaginationWidget);

        contentStack->addWidget(pageAdminManagement);
        pageDataStatistics = new QWidget();
        pageDataStatistics->setObjectName("pageDataStatistics");
        verticalLayout_8 = new QVBoxLayout(pageDataStatistics);
        verticalLayout_8->setSpacing(6);
        verticalLayout_8->setContentsMargins(11, 11, 11, 11);
        verticalLayout_8->setObjectName("verticalLayout_8");
        statisticsHeaderWidget = new QWidget(pageDataStatistics);
        statisticsHeaderWidget->setObjectName("statisticsHeaderWidget");
        statisticsHeaderWidget->setStyleSheet(QString::fromUtf8("background-color: #3498db; color: white; padding: 15px;"));
        horizontalLayout_11 = new QHBoxLayout(statisticsHeaderWidget);
        horizontalLayout_11->setSpacing(6);
        horizontalLayout_11->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_11->setObjectName("horizontalLayout_11");
        horizontalLayout_11->setContentsMargins(0, 0, 0, 0);
        labelStatisticsTitle = new QLabel(statisticsHeaderWidget);
        labelStatisticsTitle->setObjectName("labelStatisticsTitle");
        labelStatisticsTitle->setStyleSheet(QString::fromUtf8("font-size: 18px; font-weight: bold;"));

        horizontalLayout_11->addWidget(labelStatisticsTitle);

        horizontalSpacer_61 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_11->addItem(horizontalSpacer_61);


        verticalLayout_8->addWidget(statisticsHeaderWidget);

        statisticsContentWidget = new QWidget(pageDataStatistics);
        statisticsContentWidget->setObjectName("statisticsContentWidget");
        statisticsContentWidget->setStyleSheet(QString::fromUtf8("background-color: white; margin: 10px; padding: 20px; border-radius: 5px;"));
        verticalLayout_9 = new QVBoxLayout(statisticsContentWidget);
        verticalLayout_9->setSpacing(6);
        verticalLayout_9->setContentsMargins(11, 11, 11, 11);
        verticalLayout_9->setObjectName("verticalLayout_9");
        verticalLayout_9->setContentsMargins(0, 0, 0, 0);
        statisticsCardsWidget = new QWidget(statisticsContentWidget);
        statisticsCardsWidget->setObjectName("statisticsCardsWidget");
        horizontalLayout_12 = new QHBoxLayout(statisticsCardsWidget);
        horizontalLayout_12->setSpacing(6);
        horizontalLayout_12->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_12->setObjectName("horizontalLayout_12");
        horizontalLayout_12->setContentsMargins(0, 0, 0, 0);
        cardCompanies = new QWidget(statisticsCardsWidget);
        cardCompanies->setObjectName("cardCompanies");
        cardCompanies->setStyleSheet(QString::fromUtf8("background-color: #f8f9fa; border-radius: 8px; padding: 20px; border-left: 4px solid #3498db;"));
        verticalLayout_10 = new QVBoxLayout(cardCompanies);
        verticalLayout_10->setSpacing(6);
        verticalLayout_10->setContentsMargins(11, 11, 11, 11);
        verticalLayout_10->setObjectName("verticalLayout_10");
        verticalLayout_10->setContentsMargins(0, 0, 0, 0);
        labelCompaniesTitle = new QLabel(cardCompanies);
        labelCompaniesTitle->setObjectName("labelCompaniesTitle");
        labelCompaniesTitle->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #666;"));

        verticalLayout_10->addWidget(labelCompaniesTitle);

        labelCompaniesCount = new QLabel(cardCompanies);
        labelCompaniesCount->setObjectName("labelCompaniesCount");
        labelCompaniesCount->setStyleSheet(QString::fromUtf8("font-size: 24px; font-weight: bold; color: #3498db;"));

        verticalLayout_10->addWidget(labelCompaniesCount);


        horizontalLayout_12->addWidget(cardCompanies);

        cardStocks = new QWidget(statisticsCardsWidget);
        cardStocks->setObjectName("cardStocks");
        cardStocks->setStyleSheet(QString::fromUtf8("background-color: #f8f9fa; border-radius: 8px; padding: 20px; border-left: 4px solid #2ecc71;"));
        verticalLayout_11 = new QVBoxLayout(cardStocks);
        verticalLayout_11->setSpacing(6);
        verticalLayout_11->setContentsMargins(11, 11, 11, 11);
        verticalLayout_11->setObjectName("verticalLayout_11");
        verticalLayout_11->setContentsMargins(0, 0, 0, 0);
        labelStocksTitle = new QLabel(cardStocks);
        labelStocksTitle->setObjectName("labelStocksTitle");
        labelStocksTitle->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #666;"));

        verticalLayout_11->addWidget(labelStocksTitle);

        labelStocksCount = new QLabel(cardStocks);
        labelStocksCount->setObjectName("labelStocksCount");
        labelStocksCount->setStyleSheet(QString::fromUtf8("font-size: 24px; font-weight: bold; color: #2ecc71;"));

        verticalLayout_11->addWidget(labelStocksCount);


        horizontalLayout_12->addWidget(cardStocks);

        cardUsers = new QWidget(statisticsCardsWidget);
        cardUsers->setObjectName("cardUsers");
        cardUsers->setStyleSheet(QString::fromUtf8("background-color: #f8f9fa; border-radius: 8px; padding: 20px; border-left: 4px solid #e67e22;"));
        verticalLayout_12 = new QVBoxLayout(cardUsers);
        verticalLayout_12->setSpacing(6);
        verticalLayout_12->setContentsMargins(11, 11, 11, 11);
        verticalLayout_12->setObjectName("verticalLayout_12");
        verticalLayout_12->setContentsMargins(0, 0, 0, 0);
        labelUsersTitle = new QLabel(cardUsers);
        labelUsersTitle->setObjectName("labelUsersTitle");
        labelUsersTitle->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #666;"));

        verticalLayout_12->addWidget(labelUsersTitle);

        labelUsersCount = new QLabel(cardUsers);
        labelUsersCount->setObjectName("labelUsersCount");
        labelUsersCount->setStyleSheet(QString::fromUtf8("font-size: 24px; font-weight: bold; color: #e67e22;"));

        verticalLayout_12->addWidget(labelUsersCount);


        horizontalLayout_12->addWidget(cardUsers);

        cardAnnouncements = new QWidget(statisticsCardsWidget);
        cardAnnouncements->setObjectName("cardAnnouncements");
        cardAnnouncements->setStyleSheet(QString::fromUtf8("background-color: #f8f9fa; border-radius: 8px; padding: 20px; border-left: 4px solid #9b59b6;"));
        verticalLayout_13 = new QVBoxLayout(cardAnnouncements);
        verticalLayout_13->setSpacing(6);
        verticalLayout_13->setContentsMargins(11, 11, 11, 11);
        verticalLayout_13->setObjectName("verticalLayout_13");
        verticalLayout_13->setContentsMargins(0, 0, 0, 0);
        labelAnnouncementsTitle = new QLabel(cardAnnouncements);
        labelAnnouncementsTitle->setObjectName("labelAnnouncementsTitle");
        labelAnnouncementsTitle->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #666;"));

        verticalLayout_13->addWidget(labelAnnouncementsTitle);

        labelAnnouncementsCount = new QLabel(cardAnnouncements);
        labelAnnouncementsCount->setObjectName("labelAnnouncementsCount");
        labelAnnouncementsCount->setStyleSheet(QString::fromUtf8("font-size: 24px; font-weight: bold; color: #9b59b6;"));

        verticalLayout_13->addWidget(labelAnnouncementsCount);


        horizontalLayout_12->addWidget(cardAnnouncements);


        verticalLayout_9->addWidget(statisticsCardsWidget);

        statisticsDetailsWidget = new QWidget(statisticsContentWidget);
        statisticsDetailsWidget->setObjectName("statisticsDetailsWidget");
        statisticsDetailsWidget->setStyleSheet(QString::fromUtf8("background-color: #f8f9fa; margin-top: 15px; padding: 20px; border-radius: 5px;"));
        verticalLayout_14 = new QVBoxLayout(statisticsDetailsWidget);
        verticalLayout_14->setSpacing(6);
        verticalLayout_14->setContentsMargins(11, 11, 11, 11);
        verticalLayout_14->setObjectName("verticalLayout_14");
        verticalLayout_14->setContentsMargins(0, 0, 0, 0);
        labelDetailsTitle = new QLabel(statisticsDetailsWidget);
        labelDetailsTitle->setObjectName("labelDetailsTitle");
        labelDetailsTitle->setStyleSheet(QString::fromUtf8("font-size: 16px; font-weight: bold; margin-bottom: 15px;"));

        verticalLayout_14->addWidget(labelDetailsTitle);

        tableWidgetStatistics = new QTableWidget(statisticsDetailsWidget);
        if (tableWidgetStatistics->columnCount() < 3)
            tableWidgetStatistics->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem39 = new QTableWidgetItem();
        tableWidgetStatistics->setHorizontalHeaderItem(0, __qtablewidgetitem39);
        QTableWidgetItem *__qtablewidgetitem40 = new QTableWidgetItem();
        tableWidgetStatistics->setHorizontalHeaderItem(1, __qtablewidgetitem40);
        QTableWidgetItem *__qtablewidgetitem41 = new QTableWidgetItem();
        tableWidgetStatistics->setHorizontalHeaderItem(2, __qtablewidgetitem41);
        tableWidgetStatistics->setObjectName("tableWidgetStatistics");
        tableWidgetStatistics->setStyleSheet(QString::fromUtf8("background-color: white;"));

        verticalLayout_14->addWidget(tableWidgetStatistics);


        verticalLayout_9->addWidget(statisticsDetailsWidget);


        verticalLayout_8->addWidget(statisticsContentWidget);

        contentStack->addWidget(pageDataStatistics);
        pageSystemLog = new QWidget();
        pageSystemLog->setObjectName("pageSystemLog");
        verticalLayout_15 = new QVBoxLayout(pageSystemLog);
        verticalLayout_15->setSpacing(6);
        verticalLayout_15->setContentsMargins(11, 11, 11, 11);
        verticalLayout_15->setObjectName("verticalLayout_15");
        systemLogSearchWidget = new QWidget(pageSystemLog);
        systemLogSearchWidget->setObjectName("systemLogSearchWidget");
        systemLogSearchWidget->setStyleSheet(QString::fromUtf8("background-color: white; padding: 10px;"));
        horizontalLayout_13 = new QHBoxLayout(systemLogSearchWidget);
        horizontalLayout_13->setSpacing(6);
        horizontalLayout_13->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_13->setObjectName("horizontalLayout_13");
        horizontalLayout_13->setContentsMargins(0, 0, 0, 0);
        lineEditSystemLogOperator = new QLineEdit(systemLogSearchWidget);
        lineEditSystemLogOperator->setObjectName("lineEditSystemLogOperator");

        horizontalLayout_13->addWidget(lineEditSystemLogOperator);

        horizontalSpacerSystemLog1 = new QSpacerItem(15, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_13->addItem(horizontalSpacerSystemLog1);

        labelSystemLogStartDate = new QLabel(systemLogSearchWidget);
        labelSystemLogStartDate->setObjectName("labelSystemLogStartDate");

        horizontalLayout_13->addWidget(labelSystemLogStartDate);

        dateEditSystemLogStart = new QDateEdit(systemLogSearchWidget);
        dateEditSystemLogStart->setObjectName("dateEditSystemLogStart");
        dateEditSystemLogStart->setCalendarPopup(true);
        dateEditSystemLogStart->setMaximumWidth(130);

        horizontalLayout_13->addWidget(dateEditSystemLogStart);

        labelSystemLogEndDate = new QLabel(systemLogSearchWidget);
        labelSystemLogEndDate->setObjectName("labelSystemLogEndDate");

        horizontalLayout_13->addWidget(labelSystemLogEndDate);

        dateEditSystemLogEnd = new QDateEdit(systemLogSearchWidget);
        dateEditSystemLogEnd->setObjectName("dateEditSystemLogEnd");
        dateEditSystemLogEnd->setCalendarPopup(true);
        dateEditSystemLogEnd->setMaximumWidth(130);

        horizontalLayout_13->addWidget(dateEditSystemLogEnd);

        btnSystemLogClearFilter = new QPushButton(systemLogSearchWidget);
        btnSystemLogClearFilter->setObjectName("btnSystemLogClearFilter");
        btnSystemLogClearFilter->setStyleSheet(QString::fromUtf8("background-color: transparent; color: #3498db; border: 1px solid #3498db; padding: 5px 10px; border-radius: 3px;"));

        horizontalLayout_13->addWidget(btnSystemLogClearFilter);

        horizontalSpacerSystemLog2 = new QSpacerItem(20, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_13->addItem(horizontalSpacerSystemLog2);

        btnSystemLogSearch = new QPushButton(systemLogSearchWidget);
        btnSystemLogSearch->setObjectName("btnSystemLogSearch");

        horizontalLayout_13->addWidget(btnSystemLogSearch);


        verticalLayout_15->addWidget(systemLogSearchWidget);

        tableWidgetSystemLogs = new QTableWidget(pageSystemLog);
        if (tableWidgetSystemLogs->columnCount() < 5)
            tableWidgetSystemLogs->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem42 = new QTableWidgetItem();
        tableWidgetSystemLogs->setHorizontalHeaderItem(0, __qtablewidgetitem42);
        QTableWidgetItem *__qtablewidgetitem43 = new QTableWidgetItem();
        tableWidgetSystemLogs->setHorizontalHeaderItem(1, __qtablewidgetitem43);
        QTableWidgetItem *__qtablewidgetitem44 = new QTableWidgetItem();
        tableWidgetSystemLogs->setHorizontalHeaderItem(2, __qtablewidgetitem44);
        QTableWidgetItem *__qtablewidgetitem45 = new QTableWidgetItem();
        tableWidgetSystemLogs->setHorizontalHeaderItem(3, __qtablewidgetitem45);
        QTableWidgetItem *__qtablewidgetitem46 = new QTableWidgetItem();
        tableWidgetSystemLogs->setHorizontalHeaderItem(4, __qtablewidgetitem46);
        tableWidgetSystemLogs->setObjectName("tableWidgetSystemLogs");
        tableWidgetSystemLogs->setStyleSheet(QString::fromUtf8("background-color: white;"));

        verticalLayout_15->addWidget(tableWidgetSystemLogs);

        systemLogPaginationWidget = new QWidget(pageSystemLog);
        systemLogPaginationWidget->setObjectName("systemLogPaginationWidget");
        systemLogPaginationWidget->setStyleSheet(QString::fromUtf8("background-color: white; padding: 10px;"));
        horizontalLayout_14 = new QHBoxLayout(systemLogPaginationWidget);
        horizontalLayout_14->setSpacing(6);
        horizontalLayout_14->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_14->setObjectName("horizontalLayout_14");
        horizontalLayout_14->setContentsMargins(0, 0, 0, 0);
        comboBoxSystemLogPageSize = new QComboBox(systemLogPaginationWidget);
        comboBoxSystemLogPageSize->addItem(QString());
        comboBoxSystemLogPageSize->addItem(QString());
        comboBoxSystemLogPageSize->addItem(QString());
        comboBoxSystemLogPageSize->setObjectName("comboBoxSystemLogPageSize");

        horizontalLayout_14->addWidget(comboBoxSystemLogPageSize);

        btnSystemLogPrevPage = new QPushButton(systemLogPaginationWidget);
        btnSystemLogPrevPage->setObjectName("btnSystemLogPrevPage");

        horizontalLayout_14->addWidget(btnSystemLogPrevPage);

        btnSystemLogPage1 = new QPushButton(systemLogPaginationWidget);
        btnSystemLogPage1->setObjectName("btnSystemLogPage1");

        horizontalLayout_14->addWidget(btnSystemLogPage1);

        btnSystemLogPage2 = new QPushButton(systemLogPaginationWidget);
        btnSystemLogPage2->setObjectName("btnSystemLogPage2");

        horizontalLayout_14->addWidget(btnSystemLogPage2);

        btnSystemLogPage3 = new QPushButton(systemLogPaginationWidget);
        btnSystemLogPage3->setObjectName("btnSystemLogPage3");

        horizontalLayout_14->addWidget(btnSystemLogPage3);

        btnSystemLogPage4 = new QPushButton(systemLogPaginationWidget);
        btnSystemLogPage4->setObjectName("btnSystemLogPage4");

        horizontalLayout_14->addWidget(btnSystemLogPage4);

        btnSystemLogPage5 = new QPushButton(systemLogPaginationWidget);
        btnSystemLogPage5->setObjectName("btnSystemLogPage5");

        horizontalLayout_14->addWidget(btnSystemLogPage5);

        btnSystemLogNextPage = new QPushButton(systemLogPaginationWidget);
        btnSystemLogNextPage->setObjectName("btnSystemLogNextPage");

        horizontalLayout_14->addWidget(btnSystemLogNextPage);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_14->addItem(horizontalSpacer_7);

        lineEditSystemLogPage = new QLineEdit(systemLogPaginationWidget);
        lineEditSystemLogPage->setObjectName("lineEditSystemLogPage");
        lineEditSystemLogPage->setReadOnly(true);

        horizontalLayout_14->addWidget(lineEditSystemLogPage);

        labelSystemLogTotal = new QLabel(systemLogPaginationWidget);
        labelSystemLogTotal->setObjectName("labelSystemLogTotal");

        horizontalLayout_14->addWidget(labelSystemLogTotal);


        verticalLayout_15->addWidget(systemLogPaginationWidget);

        contentStack->addWidget(pageSystemLog);

        verticalLayout->addWidget(contentStack);


        horizontalLayout->addWidget(contentWidget);

        AdminMainWindow->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(AdminMainWindow);
        menuBar->setObjectName("menuBar");
        menuBar->setGeometry(QRect(0, 0, 1000, 21));
        AdminMainWindow->setMenuBar(menuBar);
        statusBar = new QStatusBar(AdminMainWindow);
        statusBar->setObjectName("statusBar");
        statusBar->setGeometry(QRect(0, 579, 1000, 21));
        AdminMainWindow->setStatusBar(statusBar);

        retranslateUi(AdminMainWindow);

        QMetaObject::connectSlotsByName(AdminMainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *AdminMainWindow)
    {
        AdminMainWindow->setWindowTitle(QCoreApplication::translate("AdminMainWindow", "\350\202\241\347\245\250\344\272\244\346\230\223\347\256\241\347\220\206\347\263\273\347\273\237", nullptr));
        label_3->setText(QCoreApplication::translate("AdminMainWindow", "\345\205\254\345\217\270\347\256\241\347\220\206", nullptr));
        btnCompanyManagement->setText(QCoreApplication::translate("AdminMainWindow", "\345\205\254\345\217\270\347\256\241\347\220\206", nullptr));
        btnStockManagement->setText(QCoreApplication::translate("AdminMainWindow", "\350\202\241\347\245\250\347\256\241\347\220\206", nullptr));
        btnAnnouncementManagement->setText(QCoreApplication::translate("AdminMainWindow", "\345\205\254\345\221\212\347\256\241\347\220\206", nullptr));
        labelUser->setText(QCoreApplication::translate("AdminMainWindow", "\347\224\250\346\210\267\347\256\241\347\220\206", nullptr));
        btnUserManagement->setText(QCoreApplication::translate("AdminMainWindow", "\347\224\250\346\210\267\347\256\241\347\220\206", nullptr));
        btnAdminManagement->setText(QCoreApplication::translate("AdminMainWindow", "\347\256\241\347\220\206\345\221\230\347\256\241\347\220\206", nullptr));
        labelSystem->setText(QCoreApplication::translate("AdminMainWindow", "\347\263\273\347\273\237\347\256\241\347\220\206", nullptr));
        btnDataStatistics->setText(QCoreApplication::translate("AdminMainWindow", "\346\225\260\346\215\256\347\273\237\350\256\241", nullptr));
        btnSystemLog->setText(QCoreApplication::translate("AdminMainWindow", "\347\263\273\347\273\237\346\227\245\345\277\227", nullptr));
        labelTitle->setText(QCoreApplication::translate("AdminMainWindow", "\350\202\241\347\245\250\344\272\244\346\230\223\347\256\241\347\220\206\347\263\273\347\273\237", nullptr));
        labelAdminInfo->setText(QCoreApplication::translate("AdminMainWindow", "\347\256\241\347\220\206\345\221\230", nullptr));
        labelAvatar->setText(QCoreApplication::translate("AdminMainWindow", "\347\256\241", nullptr));
        btnAddCompany->setText(QCoreApplication::translate("AdminMainWindow", "\346\226\260\345\242\236\345\205\254\345\217\270", nullptr));
        lineEditCompanyName->setPlaceholderText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242\345\205\254\345\217\270\345\220\215\347\247\260", nullptr));
        lineEditStockCode->setPlaceholderText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242\350\202\241\347\245\250\344\273\243\347\240\201", nullptr));
        comboBoxIndustry->setPlaceholderText(QCoreApplication::translate("AdminMainWindow", "\347\255\233\351\200\211\350\241\214\344\270\232", nullptr));
        btnSearch->setText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableWidgetCompanies->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("AdminMainWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableWidgetCompanies->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("AdminMainWindow", "\350\202\241\347\245\250\344\273\243\347\240\201", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tableWidgetCompanies->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("AdminMainWindow", "\345\205\254\345\217\270\345\220\215\347\247\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tableWidgetCompanies->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("AdminMainWindow", "\350\241\214\344\270\232", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tableWidgetCompanies->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("AdminMainWindow", "\346\235\277\345\235\227", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = tableWidgetCompanies->horizontalHeaderItem(5);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("AdminMainWindow", "\346\200\273\345\270\202\345\200\274", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = tableWidgetCompanies->horizontalHeaderItem(6);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("AdminMainWindow", "\345\270\202\347\233\210\347\216\207", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = tableWidgetCompanies->horizontalHeaderItem(7);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("AdminMainWindow", "\345\270\202\345\207\200\347\216\207", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = tableWidgetCompanies->horizontalHeaderItem(8);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("AdminMainWindow", "\346\223\215\344\275\234", nullptr));
        labelTotal->setText(QCoreApplication::translate("AdminMainWindow", "Total 47", nullptr));
        comboBoxPageSize->setItemText(0, QCoreApplication::translate("AdminMainWindow", "10\346\235\241/\351\241\265", nullptr));
        comboBoxPageSize->setItemText(1, QCoreApplication::translate("AdminMainWindow", "20\346\235\241/\351\241\265", nullptr));
        comboBoxPageSize->setItemText(2, QCoreApplication::translate("AdminMainWindow", "50\346\235\241/\351\241\265", nullptr));

        btnPrevPage->setText(QCoreApplication::translate("AdminMainWindow", "<", nullptr));
        btnPage1->setText(QCoreApplication::translate("AdminMainWindow", "1", nullptr));
        btnPage2->setText(QCoreApplication::translate("AdminMainWindow", "2", nullptr));
        btnPage3->setText(QCoreApplication::translate("AdminMainWindow", "3", nullptr));
        btnPage4->setText(QCoreApplication::translate("AdminMainWindow", "4", nullptr));
        btnPage5->setText(QCoreApplication::translate("AdminMainWindow", "5", nullptr));
        btnNextPage->setText(QCoreApplication::translate("AdminMainWindow", ">", nullptr));
        labelGoTo->setText(QCoreApplication::translate("AdminMainWindow", "Go to", nullptr));
        lineEditPage->setText(QCoreApplication::translate("AdminMainWindow", "1", nullptr));
        btnAddStock->setText(QCoreApplication::translate("AdminMainWindow", "\346\226\260\345\242\236\350\202\241\347\245\250", nullptr));
        lineEditStockSymbol->setPlaceholderText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242\350\202\241\347\245\250\344\273\243\347\240\201", nullptr));
        lineEditStockName->setPlaceholderText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242\350\202\241\347\245\250\345\220\215\347\247\260", nullptr));
        btnStockSearch->setText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242", nullptr));
        QTableWidgetItem *___qtablewidgetitem9 = tableWidgetStocks->horizontalHeaderItem(0);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("AdminMainWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem10 = tableWidgetStocks->horizontalHeaderItem(1);
        ___qtablewidgetitem10->setText(QCoreApplication::translate("AdminMainWindow", "\350\202\241\347\245\250\344\273\243\347\240\201", nullptr));
        QTableWidgetItem *___qtablewidgetitem11 = tableWidgetStocks->horizontalHeaderItem(2);
        ___qtablewidgetitem11->setText(QCoreApplication::translate("AdminMainWindow", "\350\202\241\347\245\250\345\220\215\347\247\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem12 = tableWidgetStocks->horizontalHeaderItem(3);
        ___qtablewidgetitem12->setText(QCoreApplication::translate("AdminMainWindow", "\346\233\264\346\226\260\346\227\266\351\227\264", nullptr));
        QTableWidgetItem *___qtablewidgetitem13 = tableWidgetStocks->horizontalHeaderItem(4);
        ___qtablewidgetitem13->setText(QCoreApplication::translate("AdminMainWindow", "\346\223\215\344\275\234", nullptr));
        labelStockTotal->setText(QCoreApplication::translate("AdminMainWindow", "Total 0", nullptr));
        comboBoxStockPageSize->setItemText(0, QCoreApplication::translate("AdminMainWindow", "10\346\235\241/\351\241\265", nullptr));
        comboBoxStockPageSize->setItemText(1, QCoreApplication::translate("AdminMainWindow", "20\346\235\241/\351\241\265", nullptr));
        comboBoxStockPageSize->setItemText(2, QCoreApplication::translate("AdminMainWindow", "50\346\235\241/\351\241\265", nullptr));

        btnStockPrevPage->setText(QCoreApplication::translate("AdminMainWindow", "<", nullptr));
        btnStockPage1->setText(QCoreApplication::translate("AdminMainWindow", "1", nullptr));
        btnStockPage2->setText(QCoreApplication::translate("AdminMainWindow", "2", nullptr));
        btnStockPage3->setText(QCoreApplication::translate("AdminMainWindow", "3", nullptr));
        btnStockPage4->setText(QCoreApplication::translate("AdminMainWindow", "4", nullptr));
        btnStockPage5->setText(QCoreApplication::translate("AdminMainWindow", "5", nullptr));
        btnStockNextPage->setText(QCoreApplication::translate("AdminMainWindow", ">", nullptr));
        labelStockGoTo->setText(QCoreApplication::translate("AdminMainWindow", "Go to", nullptr));
        lineEditStockPage->setText(QCoreApplication::translate("AdminMainWindow", "1", nullptr));
        lineEditAnnouncementTitle->setPlaceholderText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242\345\205\254\345\221\212\346\240\207\351\242\230", nullptr));
        comboBoxAnnouncementCompany->setPlaceholderText(QCoreApplication::translate("AdminMainWindow", "\351\200\211\346\213\251\345\205\254\345\217\270", nullptr));
        btnAnnouncementSearch->setText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242", nullptr));
        btnAddAnnouncement->setText(QCoreApplication::translate("AdminMainWindow", "\345\217\221\345\270\203\345\205\254\345\221\212", nullptr));
        QTableWidgetItem *___qtablewidgetitem14 = tableWidgetAnnouncements->horizontalHeaderItem(0);
        ___qtablewidgetitem14->setText(QCoreApplication::translate("AdminMainWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem15 = tableWidgetAnnouncements->horizontalHeaderItem(1);
        ___qtablewidgetitem15->setText(QCoreApplication::translate("AdminMainWindow", "\345\205\254\345\217\270", nullptr));
        QTableWidgetItem *___qtablewidgetitem16 = tableWidgetAnnouncements->horizontalHeaderItem(2);
        ___qtablewidgetitem16->setText(QCoreApplication::translate("AdminMainWindow", "\346\240\207\351\242\230", nullptr));
        QTableWidgetItem *___qtablewidgetitem17 = tableWidgetAnnouncements->horizontalHeaderItem(3);
        ___qtablewidgetitem17->setText(QCoreApplication::translate("AdminMainWindow", "\345\206\205\345\256\271", nullptr));
        QTableWidgetItem *___qtablewidgetitem18 = tableWidgetAnnouncements->horizontalHeaderItem(4);
        ___qtablewidgetitem18->setText(QCoreApplication::translate("AdminMainWindow", "\345\217\221\345\270\203\346\227\266\351\227\264", nullptr));
        QTableWidgetItem *___qtablewidgetitem19 = tableWidgetAnnouncements->horizontalHeaderItem(5);
        ___qtablewidgetitem19->setText(QCoreApplication::translate("AdminMainWindow", "\347\212\266\346\200\201", nullptr));
        QTableWidgetItem *___qtablewidgetitem20 = tableWidgetAnnouncements->horizontalHeaderItem(6);
        ___qtablewidgetitem20->setText(QCoreApplication::translate("AdminMainWindow", "\346\223\215\344\275\234", nullptr));
        comboBoxAnnouncementPageSize->setItemText(0, QCoreApplication::translate("AdminMainWindow", "10\346\235\241/\351\241\265", nullptr));
        comboBoxAnnouncementPageSize->setItemText(1, QCoreApplication::translate("AdminMainWindow", "20\346\235\241/\351\241\265", nullptr));
        comboBoxAnnouncementPageSize->setItemText(2, QCoreApplication::translate("AdminMainWindow", "50\346\235\241/\351\241\265", nullptr));

        btnAnnouncementPrevPage->setText(QCoreApplication::translate("AdminMainWindow", "\344\270\212\344\270\200\351\241\265", nullptr));
        btnAnnouncementPage1->setText(QCoreApplication::translate("AdminMainWindow", "1", nullptr));
        btnAnnouncementPage2->setText(QCoreApplication::translate("AdminMainWindow", "2", nullptr));
        btnAnnouncementPage3->setText(QCoreApplication::translate("AdminMainWindow", "3", nullptr));
        btnAnnouncementPage4->setText(QCoreApplication::translate("AdminMainWindow", "4", nullptr));
        btnAnnouncementPage5->setText(QCoreApplication::translate("AdminMainWindow", "5", nullptr));
        btnAnnouncementNextPage->setText(QCoreApplication::translate("AdminMainWindow", "\344\270\213\344\270\200\351\241\265", nullptr));
        lineEditAnnouncementPage->setPlaceholderText(QCoreApplication::translate("AdminMainWindow", "\351\241\265\347\240\201", nullptr));
        labelAnnouncementTotal->setText(QCoreApplication::translate("AdminMainWindow", "\345\205\261 0 \346\235\241", nullptr));
        lineEditUserUsername->setPlaceholderText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242\347\224\250\346\210\267\345\220\215", nullptr));
        lineEditUserRealName->setPlaceholderText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242\347\234\237\345\256\236\345\247\223\345\220\215", nullptr));
        btnUserSearch->setText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242", nullptr));
        QTableWidgetItem *___qtablewidgetitem21 = tableWidgetUsers->horizontalHeaderItem(0);
        ___qtablewidgetitem21->setText(QCoreApplication::translate("AdminMainWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem22 = tableWidgetUsers->horizontalHeaderItem(1);
        ___qtablewidgetitem22->setText(QCoreApplication::translate("AdminMainWindow", "\347\224\250\346\210\267\345\220\215", nullptr));
        QTableWidgetItem *___qtablewidgetitem23 = tableWidgetUsers->horizontalHeaderItem(2);
        ___qtablewidgetitem23->setText(QCoreApplication::translate("AdminMainWindow", "\347\234\237\345\256\236\345\247\223\345\220\215", nullptr));
        QTableWidgetItem *___qtablewidgetitem24 = tableWidgetUsers->horizontalHeaderItem(3);
        ___qtablewidgetitem24->setText(QCoreApplication::translate("AdminMainWindow", "\351\202\256\347\256\261", nullptr));
        QTableWidgetItem *___qtablewidgetitem25 = tableWidgetUsers->horizontalHeaderItem(4);
        ___qtablewidgetitem25->setText(QCoreApplication::translate("AdminMainWindow", "\347\224\265\350\257\235", nullptr));
        QTableWidgetItem *___qtablewidgetitem26 = tableWidgetUsers->horizontalHeaderItem(5);
        ___qtablewidgetitem26->setText(QCoreApplication::translate("AdminMainWindow", "\346\263\250\345\206\214\346\227\266\351\227\264", nullptr));
        QTableWidgetItem *___qtablewidgetitem27 = tableWidgetUsers->horizontalHeaderItem(6);
        ___qtablewidgetitem27->setText(QCoreApplication::translate("AdminMainWindow", "\346\234\200\345\220\216\347\231\273\345\275\225", nullptr));
        QTableWidgetItem *___qtablewidgetitem28 = tableWidgetUsers->horizontalHeaderItem(7);
        ___qtablewidgetitem28->setText(QCoreApplication::translate("AdminMainWindow", "\347\212\266\346\200\201", nullptr));
        QTableWidgetItem *___qtablewidgetitem29 = tableWidgetUsers->horizontalHeaderItem(8);
        ___qtablewidgetitem29->setText(QCoreApplication::translate("AdminMainWindow", "\346\223\215\344\275\234", nullptr));
        labelUserTotal->setText(QCoreApplication::translate("AdminMainWindow", "Total 0", nullptr));
        comboBoxUserPageSize->setItemText(0, QCoreApplication::translate("AdminMainWindow", "10\346\235\241/\351\241\265", nullptr));
        comboBoxUserPageSize->setItemText(1, QCoreApplication::translate("AdminMainWindow", "20\346\235\241/\351\241\265", nullptr));
        comboBoxUserPageSize->setItemText(2, QCoreApplication::translate("AdminMainWindow", "50\346\235\241/\351\241\265", nullptr));

        btnUserPrevPage->setText(QCoreApplication::translate("AdminMainWindow", "<", nullptr));
        btnUserPage1->setText(QCoreApplication::translate("AdminMainWindow", "1", nullptr));
        btnUserPage2->setText(QCoreApplication::translate("AdminMainWindow", "2", nullptr));
        btnUserPage3->setText(QCoreApplication::translate("AdminMainWindow", "3", nullptr));
        btnUserPage4->setText(QCoreApplication::translate("AdminMainWindow", "4", nullptr));
        btnUserPage5->setText(QCoreApplication::translate("AdminMainWindow", "5", nullptr));
        btnUserNextPage->setText(QCoreApplication::translate("AdminMainWindow", ">", nullptr));
        labelUserGoTo->setText(QCoreApplication::translate("AdminMainWindow", "Go to", nullptr));
        lineEditUserPage->setText(QCoreApplication::translate("AdminMainWindow", "1", nullptr));
        lineEditAdminUsername->setPlaceholderText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242\347\224\250\346\210\267\345\220\215", nullptr));
        lineEditAdminRealName->setPlaceholderText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242\347\234\237\345\256\236\345\247\223\345\220\215", nullptr));
        btnAdminSearch->setText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242", nullptr));
        QTableWidgetItem *___qtablewidgetitem30 = tableWidgetAdmins->horizontalHeaderItem(0);
        ___qtablewidgetitem30->setText(QCoreApplication::translate("AdminMainWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem31 = tableWidgetAdmins->horizontalHeaderItem(1);
        ___qtablewidgetitem31->setText(QCoreApplication::translate("AdminMainWindow", "\347\224\250\346\210\267\345\220\215", nullptr));
        QTableWidgetItem *___qtablewidgetitem32 = tableWidgetAdmins->horizontalHeaderItem(2);
        ___qtablewidgetitem32->setText(QCoreApplication::translate("AdminMainWindow", "\347\234\237\345\256\236\345\247\223\345\220\215", nullptr));
        QTableWidgetItem *___qtablewidgetitem33 = tableWidgetAdmins->horizontalHeaderItem(3);
        ___qtablewidgetitem33->setText(QCoreApplication::translate("AdminMainWindow", "\351\202\256\347\256\261", nullptr));
        QTableWidgetItem *___qtablewidgetitem34 = tableWidgetAdmins->horizontalHeaderItem(4);
        ___qtablewidgetitem34->setText(QCoreApplication::translate("AdminMainWindow", "\347\224\265\350\257\235", nullptr));
        QTableWidgetItem *___qtablewidgetitem35 = tableWidgetAdmins->horizontalHeaderItem(5);
        ___qtablewidgetitem35->setText(QCoreApplication::translate("AdminMainWindow", "\345\210\233\345\273\272\346\227\266\351\227\264", nullptr));
        QTableWidgetItem *___qtablewidgetitem36 = tableWidgetAdmins->horizontalHeaderItem(6);
        ___qtablewidgetitem36->setText(QCoreApplication::translate("AdminMainWindow", "\346\234\200\345\220\216\347\231\273\345\275\225", nullptr));
        QTableWidgetItem *___qtablewidgetitem37 = tableWidgetAdmins->horizontalHeaderItem(7);
        ___qtablewidgetitem37->setText(QCoreApplication::translate("AdminMainWindow", "\347\212\266\346\200\201", nullptr));
        QTableWidgetItem *___qtablewidgetitem38 = tableWidgetAdmins->horizontalHeaderItem(8);
        ___qtablewidgetitem38->setText(QCoreApplication::translate("AdminMainWindow", "\346\223\215\344\275\234", nullptr));
        labelAdminTotal->setText(QCoreApplication::translate("AdminMainWindow", "Total 0", nullptr));
        comboBoxAdminPageSize->setItemText(0, QCoreApplication::translate("AdminMainWindow", "10\346\235\241/\351\241\265", nullptr));
        comboBoxAdminPageSize->setItemText(1, QCoreApplication::translate("AdminMainWindow", "20\346\235\241/\351\241\265", nullptr));
        comboBoxAdminPageSize->setItemText(2, QCoreApplication::translate("AdminMainWindow", "50\346\235\241/\351\241\265", nullptr));

        btnAdminPrevPage->setText(QCoreApplication::translate("AdminMainWindow", "<", nullptr));
        btnAdminPage1->setText(QCoreApplication::translate("AdminMainWindow", "1", nullptr));
        btnAdminPage2->setText(QCoreApplication::translate("AdminMainWindow", "2", nullptr));
        btnAdminPage3->setText(QCoreApplication::translate("AdminMainWindow", "3", nullptr));
        btnAdminPage4->setText(QCoreApplication::translate("AdminMainWindow", "4", nullptr));
        btnAdminPage5->setText(QCoreApplication::translate("AdminMainWindow", "5", nullptr));
        btnAdminNextPage->setText(QCoreApplication::translate("AdminMainWindow", ">", nullptr));
        labelAdminGoTo->setText(QCoreApplication::translate("AdminMainWindow", "Go to", nullptr));
        lineEditAdminPage->setText(QCoreApplication::translate("AdminMainWindow", "1", nullptr));
        labelStatisticsTitle->setText(QCoreApplication::translate("AdminMainWindow", "\346\225\260\346\215\256\347\273\237\350\256\241", nullptr));
        labelCompaniesTitle->setText(QCoreApplication::translate("AdminMainWindow", "\345\205\254\345\217\270\346\200\273\346\225\260", nullptr));
        labelCompaniesCount->setText(QCoreApplication::translate("AdminMainWindow", "0", nullptr));
        labelStocksTitle->setText(QCoreApplication::translate("AdminMainWindow", "\350\202\241\347\245\250\346\200\273\346\225\260", nullptr));
        labelStocksCount->setText(QCoreApplication::translate("AdminMainWindow", "0", nullptr));
        labelUsersTitle->setText(QCoreApplication::translate("AdminMainWindow", "\347\224\250\346\210\267\346\200\273\346\225\260", nullptr));
        labelUsersCount->setText(QCoreApplication::translate("AdminMainWindow", "0", nullptr));
        labelAnnouncementsTitle->setText(QCoreApplication::translate("AdminMainWindow", "\345\205\254\345\221\212\346\200\273\346\225\260", nullptr));
        labelAnnouncementsCount->setText(QCoreApplication::translate("AdminMainWindow", "0", nullptr));
        labelDetailsTitle->setText(QCoreApplication::translate("AdminMainWindow", "\350\257\246\347\273\206\347\273\237\350\256\241", nullptr));
        QTableWidgetItem *___qtablewidgetitem39 = tableWidgetStatistics->horizontalHeaderItem(0);
        ___qtablewidgetitem39->setText(QCoreApplication::translate("AdminMainWindow", "\347\273\237\350\256\241\351\241\271", nullptr));
        QTableWidgetItem *___qtablewidgetitem40 = tableWidgetStatistics->horizontalHeaderItem(1);
        ___qtablewidgetitem40->setText(QCoreApplication::translate("AdminMainWindow", "\346\225\260\351\207\217", nullptr));
        QTableWidgetItem *___qtablewidgetitem41 = tableWidgetStatistics->horizontalHeaderItem(2);
        ___qtablewidgetitem41->setText(QCoreApplication::translate("AdminMainWindow", "\345\215\240\346\257\224", nullptr));
        lineEditSystemLogOperator->setPlaceholderText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242\346\223\215\344\275\234\345\221\230", nullptr));
        labelSystemLogStartDate->setText(QCoreApplication::translate("AdminMainWindow", "\345\274\200\345\247\213:", nullptr));
        dateEditSystemLogStart->setDisplayFormat(QCoreApplication::translate("AdminMainWindow", "yyyy-MM-dd", nullptr));
        labelSystemLogEndDate->setText(QCoreApplication::translate("AdminMainWindow", "\350\207\263", nullptr));
        dateEditSystemLogEnd->setDisplayFormat(QCoreApplication::translate("AdminMainWindow", "yyyy-MM-dd", nullptr));
        btnSystemLogClearFilter->setText(QCoreApplication::translate("AdminMainWindow", "\346\270\205\351\231\244", nullptr));
        btnSystemLogSearch->setText(QCoreApplication::translate("AdminMainWindow", "\346\220\234\347\264\242", nullptr));
        QTableWidgetItem *___qtablewidgetitem42 = tableWidgetSystemLogs->horizontalHeaderItem(0);
        ___qtablewidgetitem42->setText(QCoreApplication::translate("AdminMainWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem43 = tableWidgetSystemLogs->horizontalHeaderItem(1);
        ___qtablewidgetitem43->setText(QCoreApplication::translate("AdminMainWindow", "\346\223\215\344\275\234\345\221\230", nullptr));
        QTableWidgetItem *___qtablewidgetitem44 = tableWidgetSystemLogs->horizontalHeaderItem(2);
        ___qtablewidgetitem44->setText(QCoreApplication::translate("AdminMainWindow", "\346\223\215\344\275\234\347\261\273\345\236\213", nullptr));
        QTableWidgetItem *___qtablewidgetitem45 = tableWidgetSystemLogs->horizontalHeaderItem(3);
        ___qtablewidgetitem45->setText(QCoreApplication::translate("AdminMainWindow", "\346\223\215\344\275\234\346\227\266\351\227\264", nullptr));
        QTableWidgetItem *___qtablewidgetitem46 = tableWidgetSystemLogs->horizontalHeaderItem(4);
        ___qtablewidgetitem46->setText(QCoreApplication::translate("AdminMainWindow", "IP\345\234\260\345\235\200", nullptr));
        comboBoxSystemLogPageSize->setItemText(0, QCoreApplication::translate("AdminMainWindow", "10\346\235\241/\351\241\265", nullptr));
        comboBoxSystemLogPageSize->setItemText(1, QCoreApplication::translate("AdminMainWindow", "20\346\235\241/\351\241\265", nullptr));
        comboBoxSystemLogPageSize->setItemText(2, QCoreApplication::translate("AdminMainWindow", "50\346\235\241/\351\241\265", nullptr));

        btnSystemLogPrevPage->setText(QCoreApplication::translate("AdminMainWindow", "\344\270\212\344\270\200\351\241\265", nullptr));
        btnSystemLogPage1->setText(QCoreApplication::translate("AdminMainWindow", "1", nullptr));
        btnSystemLogPage2->setText(QCoreApplication::translate("AdminMainWindow", "2", nullptr));
        btnSystemLogPage3->setText(QCoreApplication::translate("AdminMainWindow", "3", nullptr));
        btnSystemLogPage4->setText(QCoreApplication::translate("AdminMainWindow", "4", nullptr));
        btnSystemLogPage5->setText(QCoreApplication::translate("AdminMainWindow", "5", nullptr));
        btnSystemLogNextPage->setText(QCoreApplication::translate("AdminMainWindow", "\344\270\213\344\270\200\351\241\265", nullptr));
        lineEditSystemLogPage->setPlaceholderText(QCoreApplication::translate("AdminMainWindow", "\351\241\265\347\240\201", nullptr));
        labelSystemLogTotal->setText(QCoreApplication::translate("AdminMainWindow", "\345\205\261 0 \346\235\241", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AdminMainWindow: public Ui_AdminMainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADMINMAINWINDOW_H
