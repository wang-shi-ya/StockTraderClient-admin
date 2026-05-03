#include "adminmainwindow.h"
#include "ui_adminmainwindow.h"
#include "admindbmanager.h"
#include <QMessageBox>
#include <QDebug>
#include <QTableWidgetItem>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDialog>
#include <QInputDialog>
#include <QFormLayout>
#include <QPainter>
#include <QBrush>
#include <QColor>
#include <QDoubleSpinBox>
#include <QTextEdit>
#include <QFileDialog>
#include <QImage>
#include <QBuffer>
#include <QByteArray>
#include <QLabel>
#include <QCompleter>
#include <QNetworkInterface>
#include <QHostAddress>
#include <QCalendarWidget>
#include <QMenu>
#include <QMouseEvent>

StatusDelegate::StatusDelegate(QObject *parent) : QStyledItemDelegate(parent) {
}

void StatusDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const {
	// 获取单元格数据
	QString status = index.data(Qt::DisplayRole).toString();
	
	// 保存原始的选项
	QStyleOptionViewItem opt = option;
	
	// 重置选中状态的背景色，使用原始的背景色
	opt.state &= ~QStyle::State_Selected;
	
	// 调用基类的paint方法
	QStyledItemDelegate::paint(painter, opt, index);
	
	// 绘制状态颜色
	QColor bgColor;
	if (status == "正常") {
		bgColor = QColor(46, 204, 113);
	} else if (status == "冻结") {
		bgColor = QColor(231, 76, 60);
	} else if (status == "已发布" || status == "发布") {
		bgColor = QColor(46, 204, 113);
	} else if (status == "撤回") {
		bgColor = QColor(231, 76, 60);
	} else if (status == "待发布") {
		bgColor = QColor(241, 196, 15);
	} else {
		bgColor = Qt::white;
	}

	// 绘制背景
	painter->fillRect(option.rect, bgColor);

	// 绘制文本
	QColor textColor = (bgColor == Qt::white || bgColor == QColor(241, 196, 15)) ? Qt::black : Qt::white;
	painter->setPen(textColor);
	painter->drawText(option.rect, Qt::AlignCenter, status);
}

AdminMainWindow::AdminMainWindow(const QString &username, const QString &realName, QWidget *parent)
	: QMainWindow(parent)
	, ui(new Ui::AdminMainWindow)
	, m_dbManager(new AdminDbManager(this))
	, m_username(username)
	, m_realName(realName)
	, m_companyPagination(new PaginationHelper(this))
	, m_stockPagination(new PaginationHelper(this))
	, m_userPagination(new PaginationHelper(this))
	, m_adminPagination(new PaginationHelper(this))
	, m_announcementPagination(new PaginationHelper(this))
	, m_systemLogPagination(new PaginationHelper(this))
	, m_selectedAnnouncementCompanyId(0)
	, m_chartIndustry(nullptr)
	, m_chartUserTrend(nullptr)
	, m_chartAnnouncementTrend(nullptr)
{
	ui->setupUi(this);

	setWindowTitle("股票交易管理系统");
    setWindowIcon(QIcon(":/icons/app.ico"));
	setMinimumSize(1000, 600);

	// 设置管理员信息
	ui->labelAdminInfo->setText(realName + " (" + username + ")");

	// 初始化数据库连接
	m_dbManager->initialize();

	// 初始化行业下拉框
	ui->comboBoxIndustry->addItem("全部行业");
	QStringList industries = m_dbManager->getIndustries();
	for (const QString &industry : industries) {
		ui->comboBoxIndustry->addItem(industry);
	}

	// 初始化数据统计热力图
	m_chartIndustry = new BarChartWidget(ui->pageDataStatistics);
	m_chartIndustry->setOrientation(Qt::Horizontal);
	m_chartIndustry->setBarColor(QColor(52, 152, 219));
	m_chartUserTrend = new BarChartWidget(ui->pageDataStatistics);
	m_chartUserTrend->setTitle(QString::fromUtf8("近14天新增用户"));
	m_chartUserTrend->setOrientation(Qt::Vertical);
	m_chartUserTrend->setBarColor(QColor(46, 204, 113));

	m_chartAnnouncementTrend = new BarChartWidget(ui->pageDataStatistics);
	m_chartAnnouncementTrend->setTitle(QString::fromUtf8("近14天公告发布"));
	m_chartAnnouncementTrend->setOrientation(Qt::Vertical);
	m_chartAnnouncementTrend->setBarColor(QColor(155, 89, 182));

	QHBoxLayout *trendLayout = new QHBoxLayout();
	trendLayout->addWidget(m_chartUserTrend);
	trendLayout->addWidget(m_chartAnnouncementTrend);

	QWidget *trendContainer = new QWidget();
	trendContainer->setLayout(trendLayout);
	trendContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);  // 宽度扩展，高度首选
	trendContainer->setStyleSheet("background-color: #f8f9fa; padding: 15px; border-radius: 5px;");

	// 行业分布图表单独放在带滚动的容器中，标题固定在滚动区域外
	m_industryTitle = new QLabel(QString::fromUtf8("行业分布"));
	m_industryTitle->setStyleSheet("font-size: 14px; font-weight: bold; color: #2c3e50;");
	m_industryTitle->setParent(ui->pageDataStatistics);
	m_industryTitle->show();

	QScrollArea *industryScrollArea = new QScrollArea();
	industryScrollArea->setWidgetResizable(true);
	industryScrollArea->setMinimumHeight(200);  // 增加最小高度，能显示更多行业
	industryScrollArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);  // 宽度扩展，高度首选
	industryScrollArea->setStyleSheet("QScrollArea { border: none; background-color: #f8f9fa; }");

	QWidget *industryContainer = new QWidget();
	industryContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);  // 宽度扩展，高度也扩展
	QVBoxLayout *industryLayout = new QVBoxLayout(industryContainer);
	industryLayout->setContentsMargins(0, 0, 0, 0);
	industryLayout->addWidget(m_industryTitle);             // 标题直接在图表容器顶部
	industryLayout->addWidget(m_chartIndustry);
	industryScrollArea->setWidget(industryContainer);

	QWidget *industryCard = new QWidget();
	QVBoxLayout *industryCardLayout = new QVBoxLayout(industryCard);
	industryCardLayout->setContentsMargins(0, 0, 0, 0);
	industryCardLayout->addWidget(industryScrollArea);
	industryCard->setStyleSheet("background-color: #f8f9fa; margin-top: 10px; padding: 15px; border-radius: 5px;");
	industryCard->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);  // 宽度扩展，高度也扩展

	QHBoxLayout *refreshLayout = new QHBoxLayout();
	QPushButton *btnRefresh = new QPushButton(QString::fromUtf8("刷新数据"));
	btnRefresh->setStyleSheet(
		"QPushButton { background-color: #3498db; color: white; border: none; "
		"padding: 6px 16px; border-radius: 3px; }"
		"QPushButton:hover { background-color: #2980b9; }");
	QLabel *labelLastUpdate = new QLabel();
	labelLastUpdate->setObjectName("labelLastUpdate");
	labelLastUpdate->setStyleSheet("color: #999; font-size: 12px;");
	refreshLayout->addStretch();
	refreshLayout->addWidget(labelLastUpdate);
	refreshLayout->addWidget(btnRefresh);
	connect(btnRefresh, &QPushButton::clicked, this, &AdminMainWindow::loadStatisticsData);

	// 为数据统计页面添加滚动功能
	QScrollArea *scrollArea = new QScrollArea(ui->pageDataStatistics);
	scrollArea->setWidgetResizable(true);  // 开启自动拉伸，让内容随窗口变化
	scrollArea->setStyleSheet("QScrollArea { border: none; }");

	QWidget *scrollContent = new QWidget();
	scrollContent->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);  // 宽度扩展，高度首选
	QVBoxLayout *scrollLayout = new QVBoxLayout(scrollContent);

	// 将卡片、刷新按钮、图表全部放入滚动区域
	scrollLayout->addWidget(ui->statisticsCardsWidget);
	scrollLayout->addLayout(refreshLayout);
	scrollLayout->addWidget(industryCard);           // 行业分布单独一个卡片
	scrollLayout->addWidget(trendContainer);        // 用户趋势和公告趋势一个卡片

	// 隐藏旧的详细统计表格不再需要
	ui->statisticsDetailsWidget->setVisible(false);

	scrollArea->setWidget(scrollContent);

	// 替换 statisticsContentWidget：把 scrollArea 直接放到 verticalLayout_8 中
	ui->verticalLayout_8->removeWidget(ui->statisticsContentWidget);
	ui->statisticsContentWidget->setVisible(false);
	ui->verticalLayout_8->addWidget(scrollArea);

	// 设置头像可点击
	ui->labelAvatar->setCursor(Qt::PointingHandCursor);
	ui->labelAvatar->installEventFilter(this);

	setupConnections();
	loadCompanyData();
	loadStockData();
	loadUserData();
	loadAdminData();
	loadCompanyData();
	initAnnouncementCompanyCombo();
	loadAnnouncementData();
}

AdminMainWindow::~AdminMainWindow() {
	delete ui;
}

void AdminMainWindow::setupConnections() {
	// 导航按钮连接
	connect(ui->btnCompanyManagement, &QPushButton::clicked, this, &AdminMainWindow::onNavItemClicked);
	connect(ui->btnStockManagement, &QPushButton::clicked, this, &AdminMainWindow::onNavItemClicked);
	connect(ui->btnAnnouncementManagement, &QPushButton::clicked, this, &AdminMainWindow::onNavItemClicked);
	connect(ui->btnUserManagement, &QPushButton::clicked, this, &AdminMainWindow::onNavItemClicked);
	connect(ui->btnAdminManagement, &QPushButton::clicked, this, &AdminMainWindow::onNavItemClicked);
	connect(ui->btnDataStatistics, &QPushButton::clicked, this, &AdminMainWindow::onNavItemClicked);
	connect(ui->btnSystemLog, &QPushButton::clicked, this, &AdminMainWindow::onNavItemClicked);

	// 公司管理分页初始化
	m_companyPagination->setPageButtons({ui->btnPage1, ui->btnPage2, ui->btnPage3, ui->btnPage4, ui->btnPage5});
	m_companyPagination->setPrevButton(ui->btnPrevPage);
	m_companyPagination->setNextButton(ui->btnNextPage);
	m_companyPagination->setPageEdit(ui->lineEditPage);
	connect(m_companyPagination, &PaginationHelper::pageChanged, this, [this](int) { loadCompanyData(); });
	connect(ui->btnSearch, &QPushButton::clicked, this, [this]() { m_companyPagination->reset(); loadCompanyData(); });
	connect(ui->comboBoxPageSize, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
		QString text = ui->comboBoxPageSize->currentText();
		m_companyPagination->setPageSize(text.left(text.indexOf("条")).toInt());
		m_companyPagination->reset();
		loadCompanyData();
	});
	connect(ui->btnAddCompany, &QPushButton::clicked, this, &AdminMainWindow::addCompany);
	connect(ui->lineEditCompanyName, &QLineEdit::returnPressed, this, [this]() { m_companyPagination->reset(); loadCompanyData(); });
	connect(ui->lineEditStockCode, &QLineEdit::returnPressed, this, [this]() { m_companyPagination->reset(); loadCompanyData(); });

	// 股票管理分页初始化
	m_stockPagination->setPageButtons({ui->btnStockPage1, ui->btnStockPage2, ui->btnStockPage3, ui->btnStockPage4, ui->btnStockPage5});
	m_stockPagination->setPrevButton(ui->btnStockPrevPage);
	m_stockPagination->setNextButton(ui->btnStockNextPage);
	m_stockPagination->setPageEdit(ui->lineEditStockPage);
	m_stockPagination->setTotalLabel(ui->labelStockTotal);
	connect(m_stockPagination, &PaginationHelper::pageChanged, this, [this](int) { loadStockData(); });
	connect(ui->btnStockSearch, &QPushButton::clicked, this, [this]() { m_stockPagination->reset(); loadStockData(); });
	connect(ui->comboBoxStockPageSize, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
		QString text = ui->comboBoxStockPageSize->currentText();
		m_stockPagination->setPageSize(text.left(text.indexOf("条")).toInt());
		m_stockPagination->reset();
		loadStockData();
	});
	connect(ui->btnAddStock, &QPushButton::clicked, this, &AdminMainWindow::addStock);
	connect(ui->lineEditStockSymbol, &QLineEdit::returnPressed, this, [this]() { m_stockPagination->reset(); loadStockData(); });
	connect(ui->lineEditStockName, &QLineEdit::returnPressed, this, [this]() { m_stockPagination->reset(); loadStockData(); });

	// 用户管理分页初始化
	m_userPagination->setPageButtons({ui->btnUserPage1, ui->btnUserPage2, ui->btnUserPage3, ui->btnUserPage4, ui->btnUserPage5});
	m_userPagination->setPrevButton(ui->btnUserPrevPage);
	m_userPagination->setNextButton(ui->btnUserNextPage);
	m_userPagination->setPageEdit(ui->lineEditUserPage);
	m_userPagination->setTotalLabel(ui->labelUserTotal);
	connect(m_userPagination, &PaginationHelper::pageChanged, this, [this](int) { loadUserData(); });
	connect(ui->btnUserSearch, &QPushButton::clicked, this, [this]() { m_userPagination->reset(); loadUserData(); });
	connect(ui->comboBoxUserPageSize, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
		QString text = ui->comboBoxUserPageSize->currentText();
		m_userPagination->setPageSize(text.left(text.indexOf("条")).toInt());
		m_userPagination->reset();
		loadUserData();
	});
	connect(ui->lineEditUserUsername, &QLineEdit::returnPressed, this, [this]() { m_userPagination->reset(); loadUserData(); });
	connect(ui->lineEditUserRealName, &QLineEdit::returnPressed, this, [this]() { m_userPagination->reset(); loadUserData(); });

	// 管理员管理分页初始化
	m_adminPagination->setPageButtons({ui->btnAdminPage1, ui->btnAdminPage2, ui->btnAdminPage3, ui->btnAdminPage4, ui->btnAdminPage5});
	m_adminPagination->setPrevButton(ui->btnAdminPrevPage);
	m_adminPagination->setNextButton(ui->btnAdminNextPage);
	m_adminPagination->setPageEdit(ui->lineEditAdminPage);
	m_adminPagination->setTotalLabel(ui->labelAdminTotal);
	connect(m_adminPagination, &PaginationHelper::pageChanged, this, [this](int) { loadAdminData(); });
	connect(ui->btnAdminSearch, &QPushButton::clicked, this, [this]() { m_adminPagination->reset(); loadAdminData(); });
	connect(ui->comboBoxAdminPageSize, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
		QString text = ui->comboBoxAdminPageSize->currentText();
		m_adminPagination->setPageSize(text.left(text.indexOf("条")).toInt());
		m_adminPagination->reset();
		loadAdminData();
	});
	connect(ui->lineEditAdminUsername, &QLineEdit::returnPressed, this, [this]() { m_adminPagination->reset(); loadAdminData(); });
	connect(ui->lineEditAdminRealName, &QLineEdit::returnPressed, this, [this]() { m_adminPagination->reset(); loadAdminData(); });

	// 公告管理分页初始化
	m_announcementPagination->setPageButtons({ui->btnAnnouncementPage1, ui->btnAnnouncementPage2, ui->btnAnnouncementPage3, ui->btnAnnouncementPage4, ui->btnAnnouncementPage5});
	m_announcementPagination->setPrevButton(ui->btnAnnouncementPrevPage);
	m_announcementPagination->setNextButton(ui->btnAnnouncementNextPage);
	m_announcementPagination->setPageEdit(ui->lineEditAnnouncementPage);
	m_announcementPagination->setTotalLabel(ui->labelAnnouncementTotal);
	connect(m_announcementPagination, &PaginationHelper::pageChanged, this, [this](int) { loadAnnouncementData(); });
	connect(ui->btnAnnouncementSearch, &QPushButton::clicked, this, [this]() { m_announcementPagination->reset(); loadAnnouncementData(); });
	connect(ui->comboBoxAnnouncementPageSize, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
		QString text = ui->comboBoxAnnouncementPageSize->currentText();
		m_announcementPagination->setPageSize(text.left(text.indexOf("条")).toInt());
		m_announcementPagination->reset();
		loadAnnouncementData();
	});
	connect(ui->lineEditAnnouncementTitle, &QLineEdit::returnPressed, this, [this]() { m_announcementPagination->reset(); loadAnnouncementData(); });
	connect(ui->btnAddAnnouncement, &QPushButton::clicked, this, &AdminMainWindow::addAnnouncement);
	connect(ui->comboBoxAnnouncementCompany, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &AdminMainWindow::onAnnouncementCompanyChanged);

	// 系统日志分页初始化
	m_systemLogPagination->setPageButtons({ui->btnSystemLogPage1, ui->btnSystemLogPage2, ui->btnSystemLogPage3, ui->btnSystemLogPage4, ui->btnSystemLogPage5});
	m_systemLogPagination->setPrevButton(ui->btnSystemLogPrevPage);
	m_systemLogPagination->setNextButton(ui->btnSystemLogNextPage);
	m_systemLogPagination->setPageEdit(ui->lineEditSystemLogPage);
	m_systemLogPagination->setTotalLabel(ui->labelSystemLogTotal);
	connect(m_systemLogPagination, &PaginationHelper::pageChanged, this, [this](int) { loadSystemLogData(); });
	connect(ui->btnSystemLogSearch, &QPushButton::clicked, this, [this]() { m_systemLogPagination->reset(); loadSystemLogData(); });
	connect(ui->comboBoxSystemLogPageSize, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
		QString text = ui->comboBoxSystemLogPageSize->currentText();
		m_systemLogPagination->setPageSize(text.left(text.indexOf("条")).toInt());
		m_systemLogPagination->reset();
		loadSystemLogData();
	});
	connect(ui->lineEditSystemLogOperator, &QLineEdit::returnPressed, this, [this]() { m_systemLogPagination->reset(); loadSystemLogData(); });
	connect(ui->btnSystemLogClearFilter, &QPushButton::clicked, this, [this]() {
		ui->lineEditSystemLogOperator->clear();
		ui->dateEditSystemLogStart->setDate(QDate::currentDate().addDays(-30));
		ui->dateEditSystemLogEnd->setDate(QDate::currentDate());
		m_systemLogPagination->reset();
		loadSystemLogData();
	});
	ui->dateEditSystemLogStart->setDate(QDate::currentDate().addDays(-30));
	auto setupCalendar = [](QCalendarWidget *cal) {
		cal->setNavigationBarVisible(true);
		cal->setStyleSheet(
			"QCalendarWidget QWidget#qt_calendar_navigationbar { background: #f5f5f5; }"
			"QCalendarWidget QToolButton { color: #333; background: transparent; }"
			"QCalendarWidget QToolButton:hover { background: #e0e0e0; border-radius: 3px; }"
			"QCalendarWidget QToolButton::menu-indicator { width: 0px; }"
			"QCalendarWidget QSpinBox { color: #333; }"
			"QCalendarWidget QMenu { color: #333; }"
		);
	};
	QCalendarWidget *startCal = new QCalendarWidget();
	setupCalendar(startCal);
	ui->dateEditSystemLogStart->setCalendarWidget(startCal);
	QCalendarWidget *endCal = new QCalendarWidget();
	setupCalendar(endCal);
	ui->dateEditSystemLogEnd->setCalendarWidget(endCal);
	ui->dateEditSystemLogEnd->setDate(QDate::currentDate());
}

void AdminMainWindow::onNavItemClicked() {
	QPushButton *senderButton = qobject_cast<QPushButton*>(sender());
	if (!senderButton) return;

	// 重置所有导航按钮样式
	QList<QPushButton*> navButtons = ui->navWidget->findChildren<QPushButton*>();
	for (QPushButton *btn : navButtons) {
		btn->setStyleSheet("QPushButton { background-color: #34495e; color: #ecf0f1; border: none; padding: 10px; text-align: left; } QPushButton:hover { background-color: #3498db; } QPushButton:pressed { background-color: #2980b9; }");
	}

	// 设置当前按钮样式
	senderButton->setStyleSheet("QPushButton { background-color: #3498db; color: white; border: none; padding: 10px; text-align: left; } QPushButton:hover { background-color: #2980b9; } QPushButton:pressed { background-color: #2980b9; }");

	// 切换内容页面
	if (senderButton == ui->btnCompanyManagement) {
		ui->contentStack->setCurrentWidget(ui->pageCompanyManagement);
		loadCompanyData();
	} else if (senderButton == ui->btnStockManagement) {
		ui->contentStack->setCurrentWidget(ui->pageStockManagement);
		loadStockData();
	} else if (senderButton == ui->btnUserManagement) {
		ui->contentStack->setCurrentWidget(ui->pageUserManagement);
		loadUserData();
	} else if (senderButton == ui->btnAdminManagement) {
		ui->contentStack->setCurrentWidget(ui->pageAdminManagement);
		loadAdminData();
	} else if (senderButton == ui->btnAnnouncementManagement) {
		ui->contentStack->setCurrentWidget(ui->pageAnnouncementManagement);
		loadAnnouncementData();
	} else if (senderButton == ui->btnDataStatistics) {
		ui->contentStack->setCurrentWidget(ui->pageDataStatistics);
		loadStatisticsData();
	} else if (senderButton == ui->btnSystemLog) {
		ui->contentStack->setCurrentWidget(ui->pageSystemLog);
		loadSystemLogData();
	} else {
		QMessageBox::information(this, "提示", "功能开发中...");
	}
}


void AdminMainWindow::loadCompanyData() {
	ui->tableWidgetCompanies->setRowCount(0);

	QString companyName = ui->lineEditCompanyName->text().trimmed();
	QString stockCode = ui->lineEditStockCode->text().trimmed();
	QString industry = ui->comboBoxIndustry->currentText();

	m_companyPagination->setTotalCount(m_dbManager->getCompanyCount(companyName, stockCode, industry));

	QList<QMap<QString, QVariant>> companies = m_dbManager->getCompanies(
		m_companyPagination->currentPage(),
		m_companyPagination->pageSize(),
		companyName, stockCode, industry);

	ui->labelTotal->setText(QString("共 %1 条").arg(m_companyPagination->totalCount()));

	for (const QMap<QString, QVariant> &company : companies) {
		int row = ui->tableWidgetCompanies->rowCount();
		ui->tableWidgetCompanies->insertRow(row);

		ui->tableWidgetCompanies->setItem(row, 0, new QTableWidgetItem(QString::number(company["id"].toInt())));
		ui->tableWidgetCompanies->setItem(row, 1, new QTableWidgetItem(company["stock_code"].toString()));
		ui->tableWidgetCompanies->setItem(row, 2, new QTableWidgetItem(company["company_name"].toString()));
		ui->tableWidgetCompanies->setItem(row, 3, new QTableWidgetItem(company["industry"].toString()));
		ui->tableWidgetCompanies->setItem(row, 4, new QTableWidgetItem(company["sector"].toString()));
		ui->tableWidgetCompanies->setItem(row, 5, new QTableWidgetItem(QString::number(company["market_cap"].toDouble(), 'f', 0)));
		ui->tableWidgetCompanies->setItem(row, 6, new QTableWidgetItem(QString::number(company["pe_ratio"].toDouble(), 'f', 2)));
		ui->tableWidgetCompanies->setItem(row, 7, new QTableWidgetItem(QString::number(company["pb_ratio"].toDouble(), 'f', 2)));

		QWidget *buttonWidget = new QWidget();
		QHBoxLayout *buttonLayout = new QHBoxLayout(buttonWidget);
		buttonLayout->setContentsMargins(0, 0, 0, 0);

		QPushButton *detailBtn = new QPushButton("详情");
		detailBtn->setStyleSheet("background-color: #3498db; color: white; border: none; padding: 2px 8px; font-size: 12px;");
		connect(detailBtn, &QPushButton::clicked, this, [=]() {
			showCompanyDetail(company["id"].toInt());
		});

		QPushButton *editBtn = new QPushButton("编辑");
		editBtn->setStyleSheet("background-color: #f39c12; color: white; border: none; padding: 2px 8px; font-size: 12px;");
		connect(editBtn, &QPushButton::clicked, this, [=]() {
			editCompany(company["id"].toInt());
		});

		QPushButton *deleteBtn = new QPushButton("删除");
		deleteBtn->setStyleSheet("background-color: #e74c3c; color: white; border: none; padding: 2px 8px; font-size: 12px;");
		connect(deleteBtn, &QPushButton::clicked, this, [=]() {
			deleteCompany(company["id"].toInt(), company["company_name"].toString());
		});

		buttonLayout->addWidget(detailBtn);
		buttonLayout->addWidget(editBtn);
		buttonLayout->addWidget(deleteBtn);
		buttonWidget->setLayout(buttonLayout);

		ui->tableWidgetCompanies->setCellWidget(row, 8, buttonWidget);
	}

	ui->tableWidgetCompanies->resizeColumnsToContents();
	ui->tableWidgetCompanies->setColumnWidth(8, 180);

	m_companyPagination->updateUI();
}

void AdminMainWindow::editCompany(int companyId) {
	QMap<QString, QVariant> company = m_dbManager->getCompanyById(companyId);
	if (company.isEmpty()) {
		QMessageBox::warning(this, "错误", "公司信息不存在");
		return;
	}

	QDialog dialog(this);
	dialog.setWindowTitle("编辑公司");
	dialog.resize(400, 300);

	QFormLayout *layout = new QFormLayout(&dialog);

	QLineEdit *stockCodeEdit = new QLineEdit(company["stock_code"].toString());
	QLineEdit *companyNameEdit = new QLineEdit(company["company_name"].toString());
	QLineEdit *industryEdit = new QLineEdit(company["industry"].toString());
	QLineEdit *sectorEdit = new QLineEdit(company["sector"].toString());
	QDoubleSpinBox *marketCapEdit = new QDoubleSpinBox();
	marketCapEdit->setRange(0, 999999999999.0);
	marketCapEdit->setDecimals(0);
	marketCapEdit->setValue(company["market_cap"].toDouble());
	QDoubleSpinBox *peRatioEdit = new QDoubleSpinBox();
	peRatioEdit->setRange(0, 9999.99);
	peRatioEdit->setDecimals(2);
	peRatioEdit->setValue(company["pe_ratio"].toDouble());
	QDoubleSpinBox *pbRatioEdit = new QDoubleSpinBox();
	pbRatioEdit->setRange(0, 9999.99);
	pbRatioEdit->setDecimals(2);
	pbRatioEdit->setValue(company["pb_ratio"].toDouble());

	layout->addRow("股票代码:", stockCodeEdit);
	layout->addRow("公司名称:", companyNameEdit);
	layout->addRow("行业:", industryEdit);
	layout->addRow("板块:", sectorEdit);
	layout->addRow("总市值:", marketCapEdit);
	layout->addRow("市盈率:", peRatioEdit);
	layout->addRow("市净率:", pbRatioEdit);

	QHBoxLayout *buttonLayout = new QHBoxLayout();
	QPushButton *okButton = new QPushButton("确定");
	QPushButton *cancelButton = new QPushButton("取消");

	buttonLayout->addStretch();
	buttonLayout->addWidget(okButton);
	buttonLayout->addWidget(cancelButton);
	layout->addRow(buttonLayout);

	connect(okButton, &QPushButton::clicked, &dialog, &QDialog::accept);
	connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);

	if (dialog.exec() == QDialog::Accepted) {
		QMap<QString, QVariant> companyData;
		companyData["stock_code"] = stockCodeEdit->text();
		companyData["company_name"] = companyNameEdit->text();
		companyData["industry"] = industryEdit->text();
		companyData["sector"] = sectorEdit->text();
		companyData["market_cap"] = marketCapEdit->value();
		companyData["pe_ratio"] = peRatioEdit->value();
		companyData["pb_ratio"] = pbRatioEdit->value();

		if (m_dbManager->updateCompany(companyId, companyData)) {
			// 记录日志
			m_dbManager->addSystemLog(m_username, "编辑公司信息 - " + company["company_name"].toString(), getClientIP());
			QMessageBox::information(this, "成功", "公司信息已更新");
			loadCompanyData();
		} else {
			QMessageBox::warning(this, "错误", "更新公司信息失败");
		}
	}
}

void AdminMainWindow::showCompanyDetail(int companyId) {
	QMap<QString, QVariant> company = m_dbManager->getCompanyById(companyId);
	if (company.isEmpty()) {
		QMessageBox::warning(this, "错误", "公司信息不存在");
		return;
	}

	QString detail = QString("ID: %1\n").arg(company["id"].toInt()) +
		QString("股票代码: %1\n").arg(company["stock_code"].toString()) +
		QString("公司名称: %1\n").arg(company["company_name"].toString()) +
		QString("行业: %1\n").arg(company["industry"].toString()) +
		QString("板块: %1\n").arg(company["sector"].toString()) +
		QString("总市值: %1\n").arg(QString::number(company["market_cap"].toDouble(), 'f', 0)) +
		QString("市盈率: %1\n").arg(QString::number(company["pe_ratio"].toDouble(), 'f', 2)) +
		QString("市净率: %1").arg(QString::number(company["pb_ratio"].toDouble(), 'f', 2));

	QMessageBox::information(this, "公司详情", detail);
}

void AdminMainWindow::deleteCompany(int companyId, const QString &companyName) {
	if (QMessageBox::question(this, "删除", QString("确定要删除公司: %1吗?").arg(companyName)) == QMessageBox::Yes) {
		if (m_dbManager->deleteCompany(companyId)) {
			// 记录日志
			m_dbManager->addSystemLog(m_username, "删除公司 - " + companyName, getClientIP());
			QMessageBox::information(this, "成功", "公司已删除");
			loadCompanyData();
		} else {
			QMessageBox::warning(this, "错误", "删除公司失败");
		}
	}
}

void AdminMainWindow::addCompany() {
	QDialog dialog(this);
	dialog.setWindowTitle("新增公司");
	dialog.resize(400, 300);

	QFormLayout *layout = new QFormLayout(&dialog);

	QLineEdit *stockCodeEdit = new QLineEdit();
	QLineEdit *companyNameEdit = new QLineEdit();
	QLineEdit *industryEdit = new QLineEdit();
	QLineEdit *sectorEdit = new QLineEdit();
	QDoubleSpinBox *marketCapEdit = new QDoubleSpinBox();
	marketCapEdit->setRange(0, 999999999999.0);
	marketCapEdit->setDecimals(0);
	QDoubleSpinBox *peRatioEdit = new QDoubleSpinBox();
	peRatioEdit->setRange(0, 9999.99);
	peRatioEdit->setDecimals(2);
	QDoubleSpinBox *pbRatioEdit = new QDoubleSpinBox();
	pbRatioEdit->setRange(0, 9999.99);
	pbRatioEdit->setDecimals(2);

	layout->addRow("股票代码:", stockCodeEdit);
	layout->addRow("公司名称:", companyNameEdit);
	layout->addRow("行业:", industryEdit);
	layout->addRow("板块:", sectorEdit);
	layout->addRow("总市值:", marketCapEdit);
	layout->addRow("市盈率:", peRatioEdit);
	layout->addRow("市净率:", pbRatioEdit);

	QHBoxLayout *buttonLayout = new QHBoxLayout();
	QPushButton *okButton = new QPushButton("确定");
	QPushButton *cancelButton = new QPushButton("取消");

	buttonLayout->addStretch();
	buttonLayout->addWidget(okButton);
	buttonLayout->addWidget(cancelButton);
	layout->addRow(buttonLayout);

	connect(okButton, &QPushButton::clicked, &dialog, &QDialog::accept);
	connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);

	if (dialog.exec() == QDialog::Accepted) {
		QMap<QString, QVariant> companyData;
		companyData["stock_code"] = stockCodeEdit->text();
		companyData["company_name"] = companyNameEdit->text();
		companyData["industry"] = industryEdit->text();
		companyData["sector"] = sectorEdit->text();
		companyData["market_cap"] = marketCapEdit->value();
		companyData["pe_ratio"] = peRatioEdit->value();
		companyData["pb_ratio"] = pbRatioEdit->value();

		if (m_dbManager->addCompany(companyData)) {
			// 记录日志
			m_dbManager->addSystemLog(m_username, "新增公司 - " + companyNameEdit->text(), getClientIP());
			QMessageBox::information(this, "成功", "公司已添加");
			loadCompanyData();
		} else {
		}
	}
}

void AdminMainWindow::loadStockData() {
	QString symbol = ui->lineEditStockSymbol->text();
	QString name = ui->lineEditStockName->text();

	m_stockPagination->setTotalCount(m_dbManager->getStockCount(symbol, name));

	QList<QMap<QString, QVariant>> stocks = m_dbManager->getStocks(
		m_stockPagination->currentPage(),
		m_stockPagination->pageSize(),
		symbol, name);

	ui->tableWidgetStocks->setRowCount(0);

	for (const QMap<QString, QVariant> &stock : stocks) {
		int row = ui->tableWidgetStocks->rowCount();
		ui->tableWidgetStocks->insertRow(row);

		ui->tableWidgetStocks->setItem(row, 0, new QTableWidgetItem(QString::number(stock["id"].toInt())));
		ui->tableWidgetStocks->setItem(row, 1, new QTableWidgetItem(stock["symbol"].toString()));
		ui->tableWidgetStocks->setItem(row, 2, new QTableWidgetItem(stock["name"].toString()));

		QDateTime updatedAt = stock["updated_at"].toDateTime().toLocalTime();
		ui->tableWidgetStocks->setItem(row, 3, new QTableWidgetItem(updatedAt.toString("yyyy-MM-dd HH:mm:ss")));

		QWidget *actionWidget = new QWidget();
		QHBoxLayout *actionLayout = new QHBoxLayout(actionWidget);
		actionLayout->setContentsMargins(5, 0, 5, 0);

		QPushButton *btnDetail = new QPushButton("详情");
		btnDetail->setStyleSheet("background-color: #3498db; color: white; border: none; padding: 2px 8px; font-size: 12px;");
		connect(btnDetail, &QPushButton::clicked, this, [this, stock]() {
			showStockDetail(stock["id"].toInt());
		});

		QPushButton *btnEdit = new QPushButton("编辑");
		btnEdit->setStyleSheet("background-color: #f39c12; color: white; border: none; padding: 2px 8px; font-size: 12px;");
		connect(btnEdit, &QPushButton::clicked, this, [this, stock]() {
			editStock(stock["id"].toInt());
		});

		QPushButton *btnDelete = new QPushButton("删除");
		btnDelete->setStyleSheet("background-color: #e74c3c; color: white; border: none; padding: 2px 8px; font-size: 12px;");
		connect(btnDelete, &QPushButton::clicked, this, [this, stock]() {
			deleteStock(stock["id"].toInt(), stock["name"].toString());
		});

		actionLayout->addWidget(btnDetail);
		actionLayout->addWidget(btnEdit);
		actionLayout->addWidget(btnDelete);
		actionWidget->setLayout(actionLayout);

		ui->tableWidgetStocks->setCellWidget(row, 4, actionWidget);
	}

	ui->tableWidgetStocks->setColumnWidth(0, 60);
	ui->tableWidgetStocks->setColumnWidth(1, 100);
	ui->tableWidgetStocks->setColumnWidth(2, 150);
	ui->tableWidgetStocks->setColumnWidth(3, 180);
	ui->tableWidgetStocks->setColumnWidth(4, 200);

	m_stockPagination->updateUI();
}

void AdminMainWindow::addStock() {
	QDialog dialog(this);
	dialog.setWindowTitle("新增股票");
	dialog.resize(400, 200);

	QVBoxLayout *layout = new QVBoxLayout(&dialog);

	// 股票代码
	QHBoxLayout *symbolLayout = new QHBoxLayout();
	QLabel *symbolLabel = new QLabel("股票代码:");
	QLineEdit *symbolEdit = new QLineEdit();
	symbolLayout->addWidget(symbolLabel);
	symbolLayout->addWidget(symbolEdit);
	layout->addLayout(symbolLayout);

	// 股票名称
	QHBoxLayout *nameLayout = new QHBoxLayout();
    QLabel *nameLabel = new QLabel("股票公司名称:");
	QLineEdit *nameEdit = new QLineEdit();
	nameLayout->addWidget(nameLabel);
	nameLayout->addWidget(nameEdit);
	layout->addLayout(nameLayout);

	// 按钮
	QHBoxLayout *buttonLayout = new QHBoxLayout();
	QPushButton *btnOk = new QPushButton("确定");
	QPushButton *btnCancel = new QPushButton("取消");
	buttonLayout->addStretch();
	buttonLayout->addWidget(btnOk);
	buttonLayout->addWidget(btnCancel);
	layout->addLayout(buttonLayout);

	connect(btnOk, &QPushButton::clicked, [&]() {
			QString symbol = symbolEdit->text().trimmed();
			QString name = nameEdit->text().trimmed();

			if (symbol.isEmpty() || name.isEmpty()) {
				QMessageBox::warning(&dialog, "提示", "请填写完整信息");
				return;
			}

			QMap<QString, QVariant> stockData;
			stockData["symbol"] = symbol;
			stockData["name"] = name;

			if (m_dbManager->addStock(stockData)) {
				// 记录日志
				m_dbManager->addSystemLog(m_username, "新增股票 - " + name, getClientIP());
				QMessageBox::information(&dialog, "提示", "新增成功");
				dialog.accept();
				loadStockData();
			} else {
				QMessageBox::warning(&dialog, "提示", "新增失败");
			}
		});

	connect(btnCancel, &QPushButton::clicked, &dialog, &QDialog::reject);

	dialog.exec();
}

void AdminMainWindow::editStock(int stockId) {
	QMap<QString, QVariant> stock = m_dbManager->getStockById(stockId);
	if (stock.isEmpty()) {
		QMessageBox::warning(this, "提示", "股票不存在");
		return;
	}

	QDialog dialog(this);
	dialog.setWindowTitle("编辑股票");
	dialog.resize(400, 200);

	QVBoxLayout *layout = new QVBoxLayout(&dialog);

	// 股票代码
	QHBoxLayout *symbolLayout = new QHBoxLayout();
	QLabel *symbolLabel = new QLabel("股票代码:");
	QLineEdit *symbolEdit = new QLineEdit(stock["symbol"].toString());
	symbolLayout->addWidget(symbolLabel);
	symbolLayout->addWidget(symbolEdit);
	layout->addLayout(symbolLayout);

	// 股票名称
	QHBoxLayout *nameLayout = new QHBoxLayout();
	QLabel *nameLabel = new QLabel("股票名称:");
	QLineEdit *nameEdit = new QLineEdit(stock["name"].toString());
	nameLayout->addWidget(nameLabel);
	nameLayout->addWidget(nameEdit);
	layout->addLayout(nameLayout);

	// 按钮
	QHBoxLayout *buttonLayout = new QHBoxLayout();
	QPushButton *btnOk = new QPushButton("确定");
	QPushButton *btnCancel = new QPushButton("取消");
	buttonLayout->addStretch();
	buttonLayout->addWidget(btnOk);
	buttonLayout->addWidget(btnCancel);
	layout->addLayout(buttonLayout);

	connect(btnOk, &QPushButton::clicked, [&]() {
			QString symbol = symbolEdit->text().trimmed();
			QString name = nameEdit->text().trimmed();

			if (symbol.isEmpty() || name.isEmpty()) {
				QMessageBox::warning(&dialog, "提示", "请填写完整信息");
				return;
			}

			QMap<QString, QVariant> stockData;
			stockData["symbol"] = symbol;
			stockData["name"] = name;

			if (m_dbManager->updateStock(stockId, stockData)) {
				// 记录日志
				m_dbManager->addSystemLog(m_username, "编辑股票 - " + name, getClientIP());
				QMessageBox::information(&dialog, "提示", "更新成功");
				dialog.accept();
				loadStockData();
			} else {
				QMessageBox::warning(&dialog, "提示", "更新失败");
			}
		});

	connect(btnCancel, &QPushButton::clicked, &dialog, &QDialog::reject);

	dialog.exec();
}

void AdminMainWindow::showStockDetail(int stockId) {
	QMap<QString, QVariant> stock = m_dbManager->getStockById(stockId);
	if (stock.isEmpty()) {
		QMessageBox::warning(this, "提示", "股票不存在");
		return;
	}

	QDialog dialog(this);
	dialog.setWindowTitle("股票详情");
	dialog.resize(400, 200);

	QVBoxLayout *layout = new QVBoxLayout(&dialog);

	// 股票信息
	QFormLayout *formLayout = new QFormLayout();
	formLayout->addRow("股票代码:", new QLabel(stock["symbol"].toString()));
	formLayout->addRow("股票名称:", new QLabel(stock["name"].toString()));

	QDateTime updatedAt = stock["updated_at"].toDateTime().toLocalTime();
	formLayout->addRow("更新时间:", new QLabel(updatedAt.toString("yyyy-MM-dd HH:mm:ss")));

	layout->addLayout(formLayout);

	// 按钮
	QPushButton *btnOk = new QPushButton("确定");
	connect(btnOk, &QPushButton::clicked, &dialog, &QDialog::accept);
	layout->addWidget(btnOk, 0, Qt::AlignCenter);

	dialog.exec();
}

void AdminMainWindow::deleteStock(int stockId, const QString &stockName) {
	if (QMessageBox::question(this, "确认", QString("确定要删除股票 %1 吗？").arg(stockName), QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
		if (m_dbManager->deleteStock(stockId)) {
			// 记录日志
			m_dbManager->addSystemLog(m_username, "删除股票 - " + stockName, getClientIP());
			QMessageBox::information(this, "提示", "删除成功");
			loadStockData();
		} else {
			QMessageBox::warning(this, "提示", "删除失败");
		}
	}
}

void AdminMainWindow::loadUserData() {
	QString username = ui->lineEditUserUsername->text();
	QString realName = ui->lineEditUserRealName->text();

	m_userPagination->setTotalCount(m_dbManager->getUserCount(username, realName));

	QList<QMap<QString, QVariant>> users = m_dbManager->getUsers(
		m_userPagination->currentPage(),
		m_userPagination->pageSize(),
		username, realName);

	ui->tableWidgetUsers->setRowCount(0);
	ui->tableWidgetUsers->setEditTriggers(QAbstractItemView::NoEditTriggers);
	ui->tableWidgetUsers->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableWidgetUsers->setSelectionMode(QAbstractItemView::SingleSelection);
	ui->tableWidgetUsers->setStyleSheet(
		"QTableWidget { background-color: white; } "
		"QTableWidget::item { background-color: white; color: black; } "
		"QTableWidget::item:selected { background-color: #e0e0e0; color: black; } "
	);
	ui->tableWidgetUsers->setItemDelegateForColumn(7, new StatusDelegate(this));

	for (const QMap<QString, QVariant> &user : users) {
		int row = ui->tableWidgetUsers->rowCount();
		ui->tableWidgetUsers->insertRow(row);

		ui->tableWidgetUsers->setItem(row, 0, new QTableWidgetItem(QString::number(user["id"].toInt())));
		ui->tableWidgetUsers->setItem(row, 1, new QTableWidgetItem(user["username"].toString()));
		ui->tableWidgetUsers->setItem(row, 2, new QTableWidgetItem(user["real_name"].toString()));
		ui->tableWidgetUsers->setItem(row, 3, new QTableWidgetItem(user["email"].toString()));
		ui->tableWidgetUsers->setItem(row, 4, new QTableWidgetItem(user["phone"].toString()));

		QDateTime createdAt = user["created_at"].toDateTime().toLocalTime();
		ui->tableWidgetUsers->setItem(row, 5, new QTableWidgetItem(createdAt.toString("yyyy-MM-dd HH:mm:ss")));

		QDateTime lastLogin = user["last_login_time"].toDateTime().toLocalTime();
		ui->tableWidgetUsers->setItem(row, 6, new QTableWidgetItem(lastLogin.isValid() ? lastLogin.toString("yyyy-MM-dd HH:mm:ss") : "-"));

		QString status = user["status"].toString().trimmed();
		QTableWidgetItem *statusItem = TableHelper::createStatusItem(status);
		ui->tableWidgetUsers->setItem(row, 7, statusItem);

		QWidget *actionWidget = new QWidget();
		QHBoxLayout *actionLayout = new QHBoxLayout(actionWidget);
		actionLayout->setContentsMargins(5, 0, 5, 0);

		QPushButton *btnDetail = new QPushButton("详情");
		btnDetail->setStyleSheet("background-color: #3498db; color: white; border: none; padding: 2px 8px; font-size: 12px;");
		connect(btnDetail, &QPushButton::clicked, this, [this, user]() {
			showUserDetail(user["id"].toInt());
		});

		QPushButton *btnStatus = new QPushButton(status == "正常" ? "冻结" : "解冻");
		btnStatus->setStyleSheet(status == "正常" ? "background-color: #e74c3c; color: white; border: none; padding: 2px 8px; font-size: 12px;" : "background-color: #27ae60; color: white; border: none; padding: 2px 8px; font-size: 12px;");
		connect(btnStatus, &QPushButton::clicked, this, [this, user, status]() {
			updateUserStatus(user["id"].toInt(), status);
		});

		actionLayout->addWidget(btnDetail);
		actionLayout->addWidget(btnStatus);
		actionWidget->setLayout(actionLayout);

		ui->tableWidgetUsers->setCellWidget(row, 8, actionWidget);
	}

	ui->tableWidgetUsers->setColumnWidth(0, 60);
	ui->tableWidgetUsers->setColumnWidth(1, 100);
	ui->tableWidgetUsers->setColumnWidth(2, 100);
	ui->tableWidgetUsers->setColumnWidth(3, 150);
	ui->tableWidgetUsers->setColumnWidth(4, 120);
	ui->tableWidgetUsers->setColumnWidth(5, 150);
	ui->tableWidgetUsers->setColumnWidth(6, 150);
	ui->tableWidgetUsers->setColumnWidth(7, 80);
	ui->tableWidgetUsers->setColumnWidth(8, 150);

	m_userPagination->updateUI();
}

void AdminMainWindow::showUserDetail(int userId) {
	QMap<QString, QVariant> user = m_dbManager->getUserById(userId);
	if (user.isEmpty()) {
		QMessageBox::warning(this, "提示", "用户不存在");
		return;
	}

	QDialog dialog(this);
	dialog.setWindowTitle("用户详情");
	dialog.resize(400, 300);

	QVBoxLayout *layout = new QVBoxLayout(&dialog);

	// 用户信息
	QFormLayout *formLayout = new QFormLayout();
	formLayout->addRow("用户名:", new QLabel(user["username"].toString()));
	formLayout->addRow("真实姓名:", new QLabel(user["real_name"].toString()));
	formLayout->addRow("邮箱:", new QLabel(user["email"].toString()));
	formLayout->addRow("电话:", new QLabel(user["phone"].toString()));
	formLayout->addRow("身份证:", new QLabel(user["id_card"].toString()));
	formLayout->addRow("地址:", new QLabel(user["address"].toString()));

	QDateTime createdAt = user["created_at"].toDateTime().toLocalTime();
	formLayout->addRow("注册时间:", new QLabel(createdAt.toString("yyyy-MM-dd HH:mm:ss")));

	QDateTime lastLogin = user["last_login_time"].toDateTime().toLocalTime();
	formLayout->addRow("最后登录:", new QLabel(lastLogin.isValid() ? lastLogin.toString("yyyy-MM-dd HH:mm:ss") : "-"));

	formLayout->addRow("状态:", new QLabel(user["status"].toString()));

	layout->addLayout(formLayout);

	// 按钮
	QPushButton *btnOk = new QPushButton("确定");
	connect(btnOk, &QPushButton::clicked, &dialog, &QDialog::accept);
	layout->addWidget(btnOk, 0, Qt::AlignCenter);

	dialog.exec();
}

void AdminMainWindow::updateUserStatus(int userId, const QString &currentStatus) {
	QString newStatus = currentStatus.trimmed() == "正常" ? "冻结" : "正常";
	QString action = currentStatus.trimmed() == "正常" ? "冻结" : "解冻";

	if (QMessageBox::question(this, "确认", QString("确定要%1该用户吗？").arg(action), QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
		if (m_dbManager->updateUserStatus(userId, newStatus)) {
			// 记录日志
			m_dbManager->addSystemLog(m_username, action + "用户", getClientIP());
			QMessageBox::information(this, "提示", action + "成功");
			// 重新加载用户数据
			loadUserData();
		} else {
			QMessageBox::warning(this, "提示", action + "失败");
		}
	}
}

void AdminMainWindow::loadAdminData() {
	QString username = ui->lineEditAdminUsername->text();
	QString realName = ui->lineEditAdminRealName->text();

	m_adminPagination->setTotalCount(m_dbManager->getAdminCount(username, realName));

	QList<QMap<QString, QVariant>> admins = m_dbManager->getAdmins(
		m_adminPagination->currentPage(),
		m_adminPagination->pageSize(),
		username, realName);

	ui->tableWidgetAdmins->setRowCount(0);
	ui->tableWidgetAdmins->setEditTriggers(QAbstractItemView::NoEditTriggers);
	ui->tableWidgetAdmins->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableWidgetAdmins->setSelectionMode(QAbstractItemView::SingleSelection);
	ui->tableWidgetAdmins->setStyleSheet(
		"QTableWidget { background-color: white; } "
		"QTableWidget::item { background-color: white; color: black; } "
		"QTableWidget::item:selected { background-color: #e0e0e0; color: black; } "
	);
	ui->tableWidgetAdmins->setItemDelegateForColumn(7, new StatusDelegate(this));

	for (const QMap<QString, QVariant> &admin : admins) {
		int row = ui->tableWidgetAdmins->rowCount();
		ui->tableWidgetAdmins->insertRow(row);

		ui->tableWidgetAdmins->setItem(row, 0, new QTableWidgetItem(QString::number(admin["id"].toInt())));
		ui->tableWidgetAdmins->setItem(row, 1, new QTableWidgetItem(admin["username"].toString()));
		ui->tableWidgetAdmins->setItem(row, 2, new QTableWidgetItem(admin["real_name"].toString()));
		ui->tableWidgetAdmins->setItem(row, 3, new QTableWidgetItem(admin["email"].toString()));
		ui->tableWidgetAdmins->setItem(row, 4, new QTableWidgetItem(admin["phone"].toString()));

		QDateTime createdAt = admin["created_at"].toDateTime().toLocalTime();
		ui->tableWidgetAdmins->setItem(row, 5, new QTableWidgetItem(createdAt.toString("yyyy-MM-dd HH:mm:ss")));

		QDateTime lastLogin = admin["last_login_time"].toDateTime().toLocalTime();
		ui->tableWidgetAdmins->setItem(row, 6, new QTableWidgetItem(lastLogin.isValid() ? lastLogin.toString("yyyy-MM-dd HH:mm:ss") : "-"));

		QString status = admin["status"].toString();
		QTableWidgetItem *statusItem = TableHelper::createStatusItem(status);
		ui->tableWidgetAdmins->setItem(row, 7, statusItem);

		QWidget *actionWidget = new QWidget();
		QHBoxLayout *actionLayout = new QHBoxLayout(actionWidget);
		actionLayout->setContentsMargins(5, 0, 5, 0);

		QPushButton *btnDetail = new QPushButton("详情");
		btnDetail->setStyleSheet("background-color: #3498db; color: white; border: none; padding: 2px 8px; font-size: 12px;");
		connect(btnDetail, &QPushButton::clicked, this, [this, admin]() {
			showAdminDetail(admin["id"].toInt());
		});

		actionLayout->addWidget(btnDetail);
		actionWidget->setLayout(actionLayout);

		ui->tableWidgetAdmins->setCellWidget(row, 8, actionWidget);
	}

	ui->tableWidgetAdmins->setColumnWidth(0, 60);
	ui->tableWidgetAdmins->setColumnWidth(1, 100);
	ui->tableWidgetAdmins->setColumnWidth(2, 100);
	ui->tableWidgetAdmins->setColumnWidth(3, 150);
	ui->tableWidgetAdmins->setColumnWidth(4, 120);
	ui->tableWidgetAdmins->setColumnWidth(5, 150);
	ui->tableWidgetAdmins->setColumnWidth(6, 150);
	ui->tableWidgetAdmins->setColumnWidth(7, 80);
	ui->tableWidgetAdmins->setColumnWidth(8, 80);

	m_adminPagination->updateUI();
}

void AdminMainWindow::showAdminDetail(int adminId) {
	QMap<QString, QVariant> admin = m_dbManager->getAdminById(adminId);
	if (admin.isEmpty()) {
		QMessageBox::warning(this, "提示", "管理员不存在");
		return;
	}

	QDialog dialog(this);
	dialog.setWindowTitle("管理员详情");
	dialog.resize(400, 250);

	QVBoxLayout *layout = new QVBoxLayout(&dialog);

	// 管理员信息
	QFormLayout *formLayout = new QFormLayout();
	formLayout->addRow("用户名:", new QLabel(admin["username"].toString()));
	formLayout->addRow("真实姓名:", new QLabel(admin["real_name"].toString()));
	formLayout->addRow("邮箱:", new QLabel(admin["email"].toString()));
	formLayout->addRow("电话:", new QLabel(admin["phone"].toString()));

	QDateTime createdAt = admin["created_at"].toDateTime().toLocalTime();
	formLayout->addRow("创建时间:", new QLabel(createdAt.toString("yyyy-MM-dd HH:mm:ss")));

	QDateTime lastLogin = admin["last_login_time"].toDateTime().toLocalTime();
	formLayout->addRow("最后登录:", new QLabel(lastLogin.isValid() ? lastLogin.toString("yyyy-MM-dd HH:mm:ss") : "-"));

	formLayout->addRow("状态:", new QLabel(admin["status"].toString()));

	layout->addLayout(formLayout);

	// 按钮
	QPushButton *btnOk = new QPushButton("确定");
	connect(btnOk, &QPushButton::clicked, &dialog, &QDialog::accept);
	layout->addWidget(btnOk, 0, Qt::AlignCenter);

	dialog.exec();
}

void AdminMainWindow::initAnnouncementCompanyCombo() {
	m_cachedCompanies = m_dbManager->getAllCompanies();
	ui->comboBoxAnnouncementCompany->clear();
	ui->comboBoxAnnouncementCompany->addItem("全部公司", 0);
	for (const QMap<QString, QVariant> &company : m_cachedCompanies) {
		ui->comboBoxAnnouncementCompany->addItem(company["name"].toString(), company["id"].toInt());
	}
	ui->comboBoxAnnouncementCompany->setCurrentIndex(0);
}

void AdminMainWindow::loadAnnouncementData() {
	QString title = ui->lineEditAnnouncementTitle->text();

	m_announcementPagination->setTotalCount(m_dbManager->getAnnouncementCount(title, m_selectedAnnouncementCompanyId));

	QList<QMap<QString, QVariant>> announcements = m_dbManager->getAnnouncements(
		m_announcementPagination->currentPage(),
		m_announcementPagination->pageSize(),
		title, m_selectedAnnouncementCompanyId);

	ui->tableWidgetAnnouncements->setRowCount(0);
	ui->tableWidgetAnnouncements->setEditTriggers(QAbstractItemView::NoEditTriggers);
	ui->tableWidgetAnnouncements->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableWidgetAnnouncements->setSelectionMode(QAbstractItemView::SingleSelection);
	ui->tableWidgetAnnouncements->setItemDelegateForColumn(5, new StatusDelegate(this));

	for (const QMap<QString, QVariant> &announcement : announcements) {
		int row = ui->tableWidgetAnnouncements->rowCount();
		ui->tableWidgetAnnouncements->insertRow(row);

		ui->tableWidgetAnnouncements->setItem(row, 0, new QTableWidgetItem(QString::number(announcement["id"].toInt())));
		ui->tableWidgetAnnouncements->setItem(row, 1, new QTableWidgetItem(announcement["company_name"].toString()));
		ui->tableWidgetAnnouncements->setItem(row, 2, new QTableWidgetItem(announcement["title"].toString()));

		QString content = announcement["content"].toString();
		if (content.length() > 50) {
			content = content.left(50) + "...";
		}
		ui->tableWidgetAnnouncements->setItem(row, 3, new QTableWidgetItem(content));

		QDateTime createdAt = announcement["created_at"].toDateTime().toLocalTime();
		ui->tableWidgetAnnouncements->setItem(row, 4, new QTableWidgetItem(createdAt.toString("yyyy-MM-dd HH:mm:ss")));

		QString status = announcement["status"].toString();
		ui->tableWidgetAnnouncements->setItem(row, 5, new QTableWidgetItem(status));

		QWidget *actionWidget = new QWidget();
		QHBoxLayout *actionLayout = new QHBoxLayout(actionWidget);
		actionLayout->setContentsMargins(5, 0, 5, 0);

		QPushButton *btnDetail = new QPushButton("详情");
		btnDetail->setStyleSheet("background-color: #3498db; color: white; border: none; padding: 2px 8px; font-size: 12px;");
		connect(btnDetail, &QPushButton::clicked, this, [this, announcement]() {
			showAnnouncementDetail(announcement["id"].toInt());
		});

		QPushButton *btnDelete = new QPushButton("删除");
		btnDelete->setStyleSheet("background-color: #e74c3c; color: white; border: none; padding: 2px 8px; font-size: 12px;");
		connect(btnDelete, &QPushButton::clicked, this, [this, announcement]() {
			deleteAnnouncement(announcement["id"].toInt(), announcement["title"].toString());
		});

		actionLayout->addWidget(btnDetail);
		actionLayout->addWidget(btnDelete);
		actionWidget->setLayout(actionLayout);

		ui->tableWidgetAnnouncements->setCellWidget(row, 6, actionWidget);
	}

	ui->tableWidgetAnnouncements->setColumnWidth(0, 60);
	ui->tableWidgetAnnouncements->setColumnWidth(1, 120);
	ui->tableWidgetAnnouncements->setColumnWidth(2, 150);
	ui->tableWidgetAnnouncements->setColumnWidth(3, 200);
	ui->tableWidgetAnnouncements->setColumnWidth(4, 150);
	ui->tableWidgetAnnouncements->setColumnWidth(5, 80);
	ui->tableWidgetAnnouncements->setColumnWidth(6, 150);

	m_announcementPagination->updateUI();
}

void AdminMainWindow::showAnnouncementDetail(int announcementId) {
	QMap<QString, QVariant> announcement = m_dbManager->getAnnouncementById(announcementId);

	if (announcement.isEmpty()) {
		QMessageBox::warning(this, "提示", "公告不存在");
		return;
	}

	QString currentStatus = announcement["status"].toString();
	bool isPending = (currentStatus == "待发布");

	QDialog dialog(this);
	dialog.setWindowTitle("公告详情");
	dialog.resize(500, 550);

	QVBoxLayout *layout = new QVBoxLayout(&dialog);

	QFormLayout *formLayout = new QFormLayout();
	formLayout->addRow("公司:", new QLabel(announcement["company_name"].toString()));

	QWidget *titleWidget;
	if (isPending) {
		QLineEdit *titleEdit = new QLineEdit(announcement["title"].toString());
		titleEdit->setObjectName("titleEdit");
		titleWidget = titleEdit;
	} else {
		titleWidget = new QLabel(announcement["title"].toString());
	}
	formLayout->addRow("标题:", titleWidget);

	QDateTime createdAt = announcement["created_at"].toDateTime().toLocalTime();
	formLayout->addRow("发布时间:", new QLabel(createdAt.toString("yyyy-MM-dd HH:mm:ss")));

	QLabel *statusLabel = new QLabel("状态:");
	QComboBox *statusCombo = new QComboBox();
	statusCombo->addItem("已发布", "已发布");
	statusCombo->addItem("待发布", "待发布");
	statusCombo->setCurrentText(currentStatus);
	formLayout->addRow(statusLabel, statusCombo);

	QWidget *contentWidget;
	if (isPending) {
		QTextEdit *contentEdit = new QTextEdit();
		contentEdit->setText(announcement["content"].toString());
		contentEdit->setObjectName("contentEdit");
		contentEdit->setMaximumHeight(150);
		contentWidget = contentEdit;
	} else {
		QLabel *contentLabel = new QLabel(announcement["content"].toString());
		contentLabel->setWordWrap(true);
		contentWidget = contentLabel;
	}
	formLayout->addRow("内容:", contentWidget);

	// Image section
	QString newImageData;
	QLabel *imagePreview = nullptr;
	if (isPending) {
		imagePreview = new QLabel();
		imagePreview->setFixedSize(200, 150);
		imagePreview->setStyleSheet("border: 1px solid #ccc; background-color: #f0f0f0;");
		imagePreview->setAlignment(Qt::AlignCenter);

		QPushButton *btnUploadImage = new QPushButton("更换图片");
		QHBoxLayout *imageLayout = new QHBoxLayout();
		imageLayout->addWidget(btnUploadImage);
		imageLayout->addWidget(imagePreview);
		imageLayout->addStretch();
		formLayout->addRow("图片:", imageLayout);

		// Show existing image
		QJsonArray existingImages = announcement["images"].toJsonArray();
		if (!existingImages.isEmpty()) {
			QJsonObject img = existingImages.first().toObject();
			QString existingData = img["image_data"].toString();
			if (!existingData.isEmpty()) {
				QByteArray byteArray = QByteArray::fromBase64(existingData.toUtf8());
				QImage image;
				if (image.loadFromData(byteArray)) {
					imagePreview->setPixmap(QPixmap::fromImage(image).scaled(200, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation));
				}
			}
		} else {
			imagePreview->setText("无图片");
		}

		connect(btnUploadImage, &QPushButton::clicked, this, [&]() {
			QString fileName = QFileDialog::getOpenFileName(&dialog, "选择图片", "", "图片文件 (*.jpg *.jpeg *.png *.gif)");
			if (!fileName.isEmpty()) {
				QImage image(fileName);
				if (image.isNull()) {
					QMessageBox::warning(&dialog, "提示", "无法加载图片");
					return;
				}
				QImage scaledImage = image.scaled(800, 800, Qt::KeepAspectRatio, Qt::SmoothTransformation);
				QPixmap pixmap = QPixmap::fromImage(scaledImage);
				imagePreview->setPixmap(pixmap.scaled(200, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation));

				QBuffer buffer;
				buffer.open(QIODevice::WriteOnly);
				scaledImage.save(&buffer, "JPG", 95);
				newImageData = buffer.data().toBase64();
			}
		});
	} else {
		QJsonArray images = announcement["images"].toJsonArray();
		if (!images.isEmpty()) {
			for (const QJsonValue &imgVal : images) {
				QJsonObject img = imgVal.toObject();
				QString imageData = img["image_data"].toString();
				if (!imageData.isEmpty()) {
					QLabel *imageLabel = new QLabel();
					imageLabel->setAlignment(Qt::AlignCenter);
					QByteArray byteArray = QByteArray::fromBase64(imageData.toUtf8());
					QImage image;
					if (image.loadFromData(byteArray)) {
						imageLabel->setPixmap(QPixmap::fromImage(image).scaled(400, 300, Qt::KeepAspectRatio, Qt::SmoothTransformation));
					} else {
						imageLabel->setText("无法加载图片");
					}
					formLayout->addRow("图片:", imageLabel);
				}
			}
		}
	}

	layout->addLayout(formLayout);

	QHBoxLayout *buttonLayout = new QHBoxLayout();
	QPushButton *btnSave = new QPushButton("保存");
	QPushButton *btnCancel = new QPushButton("取消");

	buttonLayout->addStretch();
	buttonLayout->addWidget(btnSave);
	buttonLayout->addWidget(btnCancel);

	layout->addLayout(buttonLayout);

	connect(btnSave, &QPushButton::clicked, this, [&, announcement, announcementId, isPending]() {
		QString newStatus = statusCombo->currentData().toString();
		QString actionName;
		bool ok;

		if (isPending) {
			QLineEdit *titleEdit = dialog.findChild<QLineEdit*>("titleEdit");
			QTextEdit *contentEdit = dialog.findChild<QTextEdit*>("contentEdit");
			QString newTitle = titleEdit ? titleEdit->text().trimmed() : QString();
			QString newContent = contentEdit ? contentEdit->toPlainText().trimmed() : QString();

			if (newTitle.isEmpty() || newContent.isEmpty()) {
				QMessageBox::warning(&dialog, "提示", "标题和内容不能为空");
				return;
			}

			QMap<QString, QVariant> updateData;
			updateData["title"] = newTitle;
			updateData["content"] = newContent;
			updateData["status"] = newStatus;
			if (!newImageData.isEmpty()) {
				updateData["images"] = newImageData;
			}

			ok = m_dbManager->updateAnnouncement(announcementId, updateData);
			actionName = "编辑公告 - " + newTitle + " 状态改为 " + newStatus;
		} else {
			ok = m_dbManager->updateAnnouncementStatus(announcementId, newStatus);
			actionName = "修改公告状态 - " + announcement["title"].toString() + " 改为 " + newStatus;
		}

		if (ok) {
			m_dbManager->addSystemLog(m_username, actionName, getClientIP());
			QMessageBox::information(this, "提示", "保存成功");
			dialog.accept();
			loadAnnouncementData();
		} else {
			QMessageBox::warning(this, "提示", "保存失败");
		}
	});

	connect(btnCancel, &QPushButton::clicked, &dialog, &QDialog::reject);

	dialog.exec();
}

void AdminMainWindow::addAnnouncement() {
	QDialog dialog(this);
	dialog.setWindowTitle("发布公告");
	dialog.resize(600, 550);

	QVBoxLayout *layout = new QVBoxLayout(&dialog);

	// 公司选择
	QLabel *companyLabel = new QLabel("选择公司:");
	QComboBox *companyCombo = new QComboBox();
	companyCombo->setEditable(true);
	companyCombo->setCurrentIndex(-1);

	// 使用缓存列表 + QCompleter 模糊筛选
	companyCombo->addItem("请选择公司", 0);
	QStringList companyNames;
	for (const QMap<QString, QVariant> &company : m_cachedCompanies) {
		QString name = company["name"].toString();
		companyCombo->addItem(name, company["id"].toInt());
		companyNames << name;
	}

	QCompleter *completer = new QCompleter(companyNames, &dialog);
	completer->setCaseSensitivity(Qt::CaseInsensitive);
	completer->setFilterMode(Qt::MatchContains);
	companyCombo->setCompleter(completer);

	// 标题输入
	QLabel *titleLabel = new QLabel("标题:");
	QLineEdit *titleEdit = new QLineEdit();
	titleEdit->setPlaceholderText("请输入公告标题");

	// 内容输入
	QLabel *contentLabel = new QLabel("内容:");
	QTextEdit *contentEdit = new QTextEdit();
	contentEdit->setPlaceholderText("请输入公告内容");

	// 状态选择
	QLabel *statusLabel = new QLabel("状态:");
	QComboBox *statusCombo = new QComboBox();
	statusCombo->addItem("待发布", "待发布");
	statusCombo->addItem("已发布", "已发布");
	statusCombo->setCurrentIndex(0);

	// 图片上传
	QLabel *imageLabel = new QLabel("图片:");
	QHBoxLayout *imageLayout = new QHBoxLayout();
	QPushButton *btnUploadImage = new QPushButton("上传图片");
	QLabel *imageSizeTip = new QLabel("（提示：最大支持10MB图片）");
	imageSizeTip->setStyleSheet("color: gray; font-size: 12px;");
	QLabel *imagePreview = new QLabel();
	imagePreview->setFixedSize(100, 100);
	imagePreview->setStyleSheet("border: 1px solid #ccc; background-color: #f0f0f0;");
	imagePreview->setAlignment(Qt::AlignCenter);
	imagePreview->setText("预览");

	QString imageData;

	connect(btnUploadImage, &QPushButton::clicked, this, [&]() {
		QString fileName = QFileDialog::getOpenFileName(&dialog, "选择图片", "", "图片文件 (*.jpg *.jpeg *.png *.gif)");
		if (!fileName.isEmpty()) {
			QImage image(fileName);
			if (image.isNull()) {
				QMessageBox::warning(&dialog, "提示", "无法加载图片");
				return;
			}

			// 调整图片大小，保持高质量
			QImage scaledImage = image.scaled(800, 800, Qt::KeepAspectRatio, Qt::SmoothTransformation);

			// 显示预览
			QPixmap pixmap = QPixmap::fromImage(scaledImage);
			imagePreview->setPixmap(pixmap.scaled(100, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));

			// 转换为Base64编码，使用JPEG格式保持较好质量
			QBuffer buffer;
			buffer.open(QIODevice::WriteOnly);
			scaledImage.save(&buffer, "JPG", 95);
			QByteArray byteArray = buffer.data();
			imageData = byteArray.toBase64();
		}
	});

	imageLayout->addWidget(btnUploadImage);
	imageLayout->addWidget(imageSizeTip);
	imageLayout->addWidget(imagePreview);
	imageLayout->addStretch();

	// 按钮
	QHBoxLayout *buttonLayout = new QHBoxLayout();
	QPushButton *btnOk = new QPushButton("保存");
	QPushButton *btnCancel = new QPushButton("取消");

	buttonLayout->addStretch();
	buttonLayout->addWidget(btnOk);
	buttonLayout->addWidget(btnCancel);

	layout->addWidget(companyLabel);
	layout->addWidget(companyCombo);
	layout->addWidget(titleLabel);
	layout->addWidget(titleEdit);
	layout->addWidget(contentLabel);
	layout->addWidget(contentEdit);
	layout->addWidget(statusLabel);
	layout->addWidget(statusCombo);
	layout->addWidget(imageLabel);
	layout->addLayout(imageLayout);
	layout->addLayout(buttonLayout);

	connect(btnOk, &QPushButton::clicked, this, [&]() {
		int companyId = companyCombo->currentData().toInt();
		QString title = titleEdit->text().trimmed();
		QString content = contentEdit->toPlainText().trimmed();
		QString status = statusCombo->currentData().toString();

		if (companyId == 0) {
			QMessageBox::warning(this, "提示", "请选择公司");
			return;
		}

		if (title.isEmpty()) {
			QMessageBox::warning(this, "提示", "请输入公告标题");
			return;
		}

		if (content.isEmpty()) {
			QMessageBox::warning(this, "提示", "请输入公告内容");
			return;
		}

		QMap<QString, QVariant> announcementData;
		announcementData["company_id"] = companyId;
		announcementData["title"] = title;
		announcementData["content"] = content;
		announcementData["status"] = status;
		if (!imageData.isEmpty()) {
			announcementData["images"] = imageData;
		}

		if (m_dbManager->addAnnouncement(announcementData)) {
			QString logAction = (status == "已发布") ? "发布公告 - " : "创建待发布公告 - ";
			m_dbManager->addSystemLog(m_username, logAction + title, getClientIP());
			QMessageBox::information(this, "提示", "保存成功");
			dialog.accept();
			loadAnnouncementData();
		} else {
			QMessageBox::warning(this, "提示", "保存失败");
		}
	});

	connect(btnCancel, &QPushButton::clicked, &dialog, &QDialog::reject);

	dialog.exec();
}

void AdminMainWindow::deleteAnnouncement(int announcementId, const QString &announcementTitle) {
	if (QMessageBox::question(this, "确认", QString("确定要删除公告「%1」吗？").arg(announcementTitle), QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
		if (m_dbManager->deleteAnnouncement(announcementId)) {
			// 记录日志
			m_dbManager->addSystemLog(m_username, "删除公告 - " + announcementTitle, getClientIP());
			QMessageBox::information(this, "提示", "删除成功");
			loadAnnouncementData();
		} else {
			QMessageBox::warning(this, "提示", "删除失败");
		}
	}
}

// 数据统计相关方法
void AdminMainWindow::loadStatisticsData() {
	// 获取统计数据
	int companyCount = m_dbManager->getCompanyCount();
	int stockCount = m_dbManager->getStockCount();
	int userCount = m_dbManager->getUserCount();
	int announcementCount = m_dbManager->getAnnouncementCount();

	// 更新统计卡片
	ui->labelCompaniesCount->setText(QString::number(companyCount));
	ui->labelStocksCount->setText(QString::number(stockCount));
	ui->labelUsersCount->setText(QString::number(userCount));
	ui->labelAnnouncementsCount->setText(QString::number(announcementCount));

	// 获取 Dashboard 数据
	QJsonObject db = m_dbManager->getDashboard();

	// 行业分布 → 水平柱状图
	QList<QPair<QString, double>> industryData;
	QJsonArray indArr = db.value("industryDistribution").toArray();
	for (const QJsonValue &v : indArr) {
		QJsonObject obj = v.toObject();
		QString industry = obj.value("industry").toString();
		if (industry.isEmpty()) industry = QString::fromUtf8("未分类");
		industryData.append({industry, obj.value("cnt").toDouble()});
	}
	m_chartIndustry->setData(industryData);

	// 近14天新增用户 → 垂直柱状图
	QList<QPair<QString, double>> userTrendData;
	QJsonArray userArr = db.value("newUsersTrend").toArray();
	for (const QJsonValue &v : userArr) {
		QJsonObject obj = v.toObject();
		userTrendData.append({obj.value("date").toString().mid(5), obj.value("cnt").toDouble()});
	}
	m_chartUserTrend->setData(userTrendData);

	// 近14天公告发布 → 垂直柱状图
	QList<QPair<QString, double>> annTrendData;
	QJsonArray annArr = db.value("announcementTrend").toArray();
	for (const QJsonValue &v : annArr) {
		QJsonObject obj = v.toObject();
		annTrendData.append({obj.value("date").toString().mid(5), obj.value("cnt").toDouble()});
	}
	m_chartAnnouncementTrend->setData(annTrendData);

	// 更新最后刷新时间
	QLabel *labelLastUpdate = ui->pageDataStatistics->findChild<QLabel*>("labelLastUpdate");
	if (labelLastUpdate) {
		labelLastUpdate->setText(
			QString::fromUtf8("最后更新: ") +
			QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
	}
}

void AdminMainWindow::onAnnouncementCompanyChanged(int) {
	m_selectedAnnouncementCompanyId = ui->comboBoxAnnouncementCompany->currentData().toInt();
	m_announcementPagination->reset();
	loadAnnouncementData();
}

QString AdminMainWindow::getClientIP() {
	// 获取所有网络接口
	QList<QNetworkInterface> interfaces = QNetworkInterface::allInterfaces();
	QString fallback;
	// 遍历所有接口
	for (const QNetworkInterface &interface : interfaces) {
		if (interface.flags() & QNetworkInterface::IsLoopBack || !(interface.flags() & QNetworkInterface::IsUp)) {
			continue;
		}

		QString name = interface.humanReadableName().toLower();
		bool isVirtual = name.contains("virtual") || name.contains("hyper-v")
			|| name.contains("vmware") || name.contains("virtualbox")
			|| name.contains("tap-") || name.contains("vpn")
			|| name.contains("vethernet") || name.contains("wsl");

		QList<QNetworkAddressEntry> entries = interface.addressEntries();
		for (const QNetworkAddressEntry &entry : entries) {
			if (entry.ip().protocol() != QAbstractSocket::IPv4Protocol)
				continue;

			QHostAddress addr(entry.ip());
			if (addr.isNull() || addr.isLoopback() || addr.isLinkLocal())
				continue;

			QString ip = addr.toString();
			if (ip == "0.0.0.0")
				continue;

			if (!isVirtual)
				return ip;
			if (fallback.isEmpty())
				fallback = ip;
		}
	}

	return fallback.isEmpty() ? "127.0.0.1" : fallback;
}

void AdminMainWindow::loadSystemLogData() {
	QString operatorName = ui->lineEditSystemLogOperator->text().trimmed();
	QString startDate = ui->dateEditSystemLogStart->date().toString("yyyy-MM-dd");
	QString endDate = ui->dateEditSystemLogEnd->date().addDays(1).toString("yyyy-MM-dd");

	m_systemLogPagination->setTotalCount(m_dbManager->getSystemLogCount(operatorName, startDate, endDate));

	QList<QMap<QString, QVariant>> logs = m_dbManager->getSystemLogs(
		m_systemLogPagination->currentPage(),
		m_systemLogPagination->pageSize(),
		operatorName, startDate, endDate);

	ui->tableWidgetSystemLogs->setRowCount(0);
	ui->tableWidgetSystemLogs->setEditTriggers(QAbstractItemView::NoEditTriggers);

	for (const QMap<QString, QVariant> &log : logs) {
		int row = ui->tableWidgetSystemLogs->rowCount();
		ui->tableWidgetSystemLogs->insertRow(row);

		ui->tableWidgetSystemLogs->setItem(row, 0, new QTableWidgetItem(QString::number(log["id"].toInt())));
		ui->tableWidgetSystemLogs->setItem(row, 1, new QTableWidgetItem(log["operator"].toString()));
		ui->tableWidgetSystemLogs->setItem(row, 2, new QTableWidgetItem(log["operation_type"].toString()));

		QDateTime operationTime = log["operation_time"].toDateTime().toLocalTime();
		ui->tableWidgetSystemLogs->setItem(row, 3, new QTableWidgetItem(operationTime.toString("yyyy-MM-dd HH:mm:ss")));
		ui->tableWidgetSystemLogs->setItem(row, 4, new QTableWidgetItem(log["ip_address"].toString()));
	}

	ui->tableWidgetSystemLogs->setColumnWidth(0, 60);
	ui->tableWidgetSystemLogs->setColumnWidth(1, 100);
	ui->tableWidgetSystemLogs->setColumnWidth(2, 200);
	ui->tableWidgetSystemLogs->setColumnWidth(3, 180);
	ui->tableWidgetSystemLogs->setColumnWidth(4, 150);

	m_systemLogPagination->updateUI();
}

bool AdminMainWindow::eventFilter(QObject *obj, QEvent *event) {
	if (obj == ui->labelAvatar && event->type() == QEvent::MouseButtonPress) {
		QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
		if (mouseEvent->button() == Qt::LeftButton) {
			onAvatarClicked();
			return true;
		}
	}
	return QMainWindow::eventFilter(obj, event);
}

void AdminMainWindow::onAvatarClicked() {
	QMenu menu(this);
	menu.setStyleSheet(
		"QMenu { background-color: white; border: 1px solid #ddd; padding: 5px; }"
		"QMenu::item { padding: 8px 30px; }"
		"QMenu::item:selected { background-color: #3498db; color: white; }"
	);

	QAction *editAction = menu.addAction(QString::fromUtf8("编辑信息"));
	QAction *passwordAction = menu.addAction(QString::fromUtf8("修改密码"));
	menu.addSeparator();
	QAction *logoutAction = menu.addAction(QString::fromUtf8("退出登录"));

	// Position menu: right-aligned below avatar, constrained within window
	QPoint avatarBottomRight = ui->labelAvatar->mapToGlobal(
		QPoint(ui->labelAvatar->width(), ui->labelAvatar->height() + 2));

	QRect windowRect = this->geometry();
	QSize menuHint = menu.sizeHint();

	int x = avatarBottomRight.x() - menuHint.width();
	int y = avatarBottomRight.y();

	// Keep within window left/right edges
	if (x < windowRect.left()) x = windowRect.left();
	if (x + menuHint.width() > windowRect.right()) x = windowRect.right() - menuHint.width();

	// If menu would extend below window, flip it above the avatar
	if (y + menuHint.height() > windowRect.bottom())
		y = avatarBottomRight.y() - menuHint.height() - ui->labelAvatar->height() - 4;

	QAction *selected = menu.exec(QPoint(x, y));

	if (selected == editAction) {
		editProfile();
	} else if (selected == passwordAction) {
		changePassword();
	} else if (selected == logoutAction) {
		onLogout();
	}
}

void AdminMainWindow::editProfile() {
	// Get current admin info from server
	QMap<QString, QVariant> adminInfo = m_dbManager->getAdminByUsername(m_username);

	QDialog dialog(this);
	dialog.setWindowTitle(QString::fromUtf8("编辑管理员信息"));
	dialog.resize(400, 280);

	QFormLayout *layout = new QFormLayout(&dialog);

	QLineEdit *usernameEdit = new QLineEdit(m_username);
	usernameEdit->setReadOnly(true);
	usernameEdit->setStyleSheet("background-color: #f0f0f0;");

	QLineEdit *realNameEdit = new QLineEdit(
		adminInfo.value("real_name", m_realName).toString());

	QComboBox *genderCombo = new QComboBox();
	genderCombo->addItem(QString::fromUtf8("男"));
	genderCombo->addItem(QString::fromUtf8("女"));
	QString currentGender = adminInfo.value("gender").toString();
	if (currentGender == QString::fromUtf8("女")) {
		genderCombo->setCurrentIndex(1);
	} else {
		genderCombo->setCurrentIndex(0);
	}

	QLineEdit *emailEdit = new QLineEdit(
		adminInfo.value("email").toString());

	QLineEdit *phoneEdit = new QLineEdit(
		adminInfo.value("phone").toString());

	layout->addRow(QString::fromUtf8("用户名:"), usernameEdit);
	layout->addRow(QString::fromUtf8("真实姓名:"), realNameEdit);
	layout->addRow(QString::fromUtf8("性别:"), genderCombo);
	layout->addRow(QString::fromUtf8("邮箱:"), emailEdit);
	layout->addRow(QString::fromUtf8("电话:"), phoneEdit);

	QHBoxLayout *buttonLayout = new QHBoxLayout();
	QPushButton *okButton = new QPushButton(QString::fromUtf8("确定"));
	QPushButton *cancelButton = new QPushButton(QString::fromUtf8("取消"));

	buttonLayout->addStretch();
	buttonLayout->addWidget(okButton);
	buttonLayout->addWidget(cancelButton);
	layout->addRow(buttonLayout);

	connect(okButton, &QPushButton::clicked, &dialog, &QDialog::accept);
	connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);

	if (dialog.exec() == QDialog::Accepted) {
		QString newRealName = realNameEdit->text().trimmed();
		QString newGender = genderCombo->currentText();
		QString newEmail = emailEdit->text().trimmed();
		QString newPhone = phoneEdit->text().trimmed();

		if (newRealName.isEmpty()) {
			QMessageBox::warning(this, QString::fromUtf8("提示"),
				QString::fromUtf8("真实姓名不能为空"));
			return;
		}

		QMap<QString, QVariant> profileData;
		profileData["realName"] = newRealName;
		profileData["gender"] = newGender;
		profileData["email"] = newEmail;
		profileData["phone"] = newPhone;

		if (m_dbManager->updateAdminProfile(profileData)) {
			m_realName = newRealName;
			ui->labelAdminInfo->setText(m_realName + " (" + m_username + ")");
			m_dbManager->addSystemLog(m_username, QString::fromUtf8("编辑个人信息"), getClientIP());
			QMessageBox::information(this, QString::fromUtf8("成功"),
				QString::fromUtf8("个人信息已更新"));
		} else {
			QMessageBox::warning(this, QString::fromUtf8("错误"),
				QString::fromUtf8("更新个人信息失败"));
		}
	}
}

void AdminMainWindow::changePassword() {
	QDialog dialog(this);
	dialog.setWindowTitle(QString::fromUtf8("修改密码"));
	dialog.setFixedSize(380, 240);

	QVBoxLayout *layout = new QVBoxLayout(&dialog);

	QHBoxLayout *oldPwdLayout = new QHBoxLayout();
	QLabel *oldPwdLabel = new QLabel(QString::fromUtf8("原密码:"), &dialog);
	QLineEdit *oldPwdEdit = new QLineEdit(&dialog);
	oldPwdEdit->setEchoMode(QLineEdit::Password);
	oldPwdEdit->setPlaceholderText(QString::fromUtf8("请输入原密码"));
	oldPwdLayout->addWidget(oldPwdLabel);
	oldPwdLayout->addWidget(oldPwdEdit);
	layout->addLayout(oldPwdLayout);

	QHBoxLayout *newPwdLayout = new QHBoxLayout();
	QLabel *newPwdLabel = new QLabel(QString::fromUtf8("新密码:"), &dialog);
	QLineEdit *newPwdEdit = new QLineEdit(&dialog);
	newPwdEdit->setEchoMode(QLineEdit::Password);
	newPwdEdit->setPlaceholderText(QString::fromUtf8("至少6位"));
	newPwdLayout->addWidget(newPwdLabel);
	newPwdLayout->addWidget(newPwdEdit);
	layout->addLayout(newPwdLayout);

	QHBoxLayout *confirmPwdLayout = new QHBoxLayout();
	QLabel *confirmPwdLabel = new QLabel(QString::fromUtf8("确认密码:"), &dialog);
	QLineEdit *confirmPwdEdit = new QLineEdit(&dialog);
	confirmPwdEdit->setEchoMode(QLineEdit::Password);
	confirmPwdEdit->setPlaceholderText(QString::fromUtf8("再次输入新密码"));
	confirmPwdLayout->addWidget(confirmPwdLabel);
	confirmPwdLayout->addWidget(confirmPwdEdit);
	layout->addLayout(confirmPwdLayout);

	layout->addSpacing(10);

	QHBoxLayout *btnLayout = new QHBoxLayout();
	btnLayout->addStretch();
	QPushButton *confirmBtn = new QPushButton(QString::fromUtf8("确认修改"), &dialog);
	QPushButton *cancelBtn = new QPushButton(QString::fromUtf8("取消"), &dialog);
	btnLayout->addWidget(confirmBtn);
	btnLayout->addWidget(cancelBtn);
	layout->addLayout(btnLayout);

	connect(confirmBtn, &QPushButton::clicked, &dialog, &QDialog::accept);
	connect(cancelBtn, &QPushButton::clicked, &dialog, &QDialog::reject);

	if (dialog.exec() == QDialog::Accepted) {
		QString oldPassword = oldPwdEdit->text();
		QString newPassword = newPwdEdit->text();
		QString confirmPassword = confirmPwdEdit->text();

		if (oldPassword.isEmpty()) {
			QMessageBox::warning(this, QString::fromUtf8("错误"), QString::fromUtf8("请输入原密码"));
			return;
		}
		if (newPassword.isEmpty()) {
			QMessageBox::warning(this, QString::fromUtf8("错误"), QString::fromUtf8("请输入新密码"));
			return;
		}
		if (newPassword.length() < 6) {
			QMessageBox::warning(this, QString::fromUtf8("错误"), QString::fromUtf8("新密码长度至少6位"));
			return;
		}
		if (newPassword != confirmPassword) {
			QMessageBox::warning(this, QString::fromUtf8("错误"), QString::fromUtf8("两次输入的新密码不一致"));
			return;
		}
		if (oldPassword == newPassword) {
			QMessageBox::warning(this, QString::fromUtf8("错误"), QString::fromUtf8("新密码不能与原密码相同"));
			return;
		}

		if (m_dbManager->changeAdminPassword(oldPassword, newPassword)) {
			m_dbManager->addSystemLog(m_username, QString::fromUtf8("管理员修改密码"), getClientIP());
			QMessageBox::information(this, QString::fromUtf8("成功"), QString::fromUtf8("密码修改成功"));
		} else {
			QMessageBox::warning(this, QString::fromUtf8("失败"), QString::fromUtf8("密码修改失败，请检查原密码是否正确"));
		}
	}
}

void AdminMainWindow::onLogout() {
	QMessageBox::StandardButton reply = QMessageBox::question(
		this, QString::fromUtf8("退出登录"),
		QString::fromUtf8("确定要退出登录吗？"),
		QMessageBox::Yes | QMessageBox::No);

	if (reply != QMessageBox::Yes) {
		return;
	}

	m_dbManager->addSystemLog(m_username, QString::fromUtf8("管理员退出登录"), getClientIP());
	emit logoutRequested();
	close();
}


