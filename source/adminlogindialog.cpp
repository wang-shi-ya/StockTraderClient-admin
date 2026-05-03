#include "adminlogindialog.h"
#include "ui_adminlogindialog.h"
#include "admindbmanager.h"
#include <QMessageBox>
#include <QDebug>
#include <QRandomGenerator>
#include <QMouseEvent>
#include <QNetworkInterface>
#include <QFormLayout>
#include <QLineEdit>
#include <QDialog>
#include <QHBoxLayout>
#include <QCryptographicHash>
#include <QAction>
#include <QPainter>

AdminLoginDialog::AdminLoginDialog(QWidget *parent)
	: QDialog(parent)
	, ui(new Ui::AdminLoginDialog)
	, m_dbManager(new AdminDbManager(this))
{
	ui->setupUi(this);

	setWindowFlags(Qt::Dialog | Qt::WindowCloseButtonHint);
    setWindowIcon(QIcon(":/icons/app.ico"));
    // 在构造函数中
    setMinimumSize(300, 250);  // 设置最小尺寸




	// 生成初始验证码
	generateCaptcha();
    ui->lineUsername->setText("admin");
    ui->linePassword->setText("admin");
    ui->lineCaptcha->setText(m_captchaCode);

	// 连接验证码标签点击事件
	ui->labelCaptchaCode->installEventFilter(this);
	ui->labelCaptchaCode->setCursor(Qt::PointingHandCursor);
	ui->labelCaptchaCode->setToolTip("点击刷新验证码");

	setupPasswordToggles();
	setupConnections();
}

AdminLoginDialog::~AdminLoginDialog() {
	delete ui;
}

QString AdminLoginDialog::getUsername() const {
	return m_username;
}

QString AdminLoginDialog::getRealName() const {
	return m_realName;
}

void AdminLoginDialog::setupConnections() {
	connect(ui->btnLogin, &QPushButton::clicked, this, &AdminLoginDialog::onLoginClicked);
	connect(ui->btnRegister, &QPushButton::clicked, this, &AdminLoginDialog::onRegisterClicked);
	connect(ui->btnCancel, &QPushButton::clicked, this, &AdminLoginDialog::onCancelClicked);
	connect(ui->linePassword, &QLineEdit::returnPressed, this, &AdminLoginDialog::onLoginClicked);
	connect(ui->lineCaptcha, &QLineEdit::returnPressed, this, &AdminLoginDialog::onLoginClicked);

	connect(m_dbManager, &AdminDbManager::loginSuccess, this, [this](const QString &username, const QString &realName) {
		m_username = username;
		m_realName = realName;
		// 记录管理员登录日志
		m_dbManager->addSystemLog(username, "管理员登录", getClientIP());
		QMessageBox::information(this, "登录成功", QString("欢迎回来，%1 (%2)！").arg(realName).arg(username));
		accept();
	});

	connect(m_dbManager, &AdminDbManager::loginFailed, this, [this](const QString &message) {
		QMessageBox::warning(this, "登录失败", message);
		ui->linePassword->clear();
		ui->lineCaptcha->clear();
		generateCaptcha();
		ui->lineUsername->setFocus();
	});
}

void AdminLoginDialog::onLoginClicked() {
	QString username = ui->lineUsername->text().trimmed();
	QString password = ui->linePassword->text();
	QString captchaInput = ui->lineCaptcha->text().trimmed();

	if (username.isEmpty()) {
		QMessageBox::warning(this, "输入错误", "请输入用户名");
		ui->lineUsername->setFocus();
		return;
	}

	if (password.isEmpty()) {
		QMessageBox::warning(this, "输入错误", "请输入密码");
		ui->linePassword->setFocus();
		return;
	}

	if (captchaInput.isEmpty()) {
		QMessageBox::warning(this, "输入错误", "请输入验证码");
		ui->lineCaptcha->setFocus();
		return;
	}

	if (!validateCaptcha(captchaInput)) {
		QMessageBox::warning(this, "验证失败", "验证码错误，请重新输入");
		generateCaptcha();
		ui->lineCaptcha->clear();
		ui->lineCaptcha->setFocus();
		return;
	}

	ui->btnLogin->setEnabled(false);
	ui->btnLogin->setText("登录中...");

	attemptLogin(username, password);

	ui->btnLogin->setEnabled(true);
	ui->btnLogin->setText("登录");
}

void AdminLoginDialog::onCancelClicked() {
	reject();
}

void AdminLoginDialog::onRegisterClicked() {
	QDialog regDlg(this);
	regDlg.setWindowTitle(QString::fromUtf8("管理员注册"));
	regDlg.setMinimumSize(360, 380);

	QFormLayout *layout = new QFormLayout(&regDlg);

	QLineEdit *userEdit = new QLineEdit();
	userEdit->setPlaceholderText(QString::fromUtf8("至少3个字符"));
	QLineEdit *passEdit = new QLineEdit();
	passEdit->setEchoMode(QLineEdit::Password);
	passEdit->setPlaceholderText(QString::fromUtf8("至少6个字符"));
	QLineEdit *confirmEdit = new QLineEdit();
	confirmEdit->setEchoMode(QLineEdit::Password);
	confirmEdit->setPlaceholderText(QString::fromUtf8("请再次输入密码"));
	setupPasswordToggle(passEdit);
	setupPasswordToggle(confirmEdit);
	QLineEdit *realNameEdit = new QLineEdit();
	realNameEdit->setPlaceholderText(QString::fromUtf8("请输入真实姓名"));
	QLineEdit *emailEdit = new QLineEdit();
	emailEdit->setPlaceholderText(QString::fromUtf8("请输入邮箱"));
	QLineEdit *phoneEdit = new QLineEdit();
	phoneEdit->setPlaceholderText(QString::fromUtf8("请输入手机号（可选）"));
	QLineEdit *inviteEdit = new QLineEdit();
	inviteEdit->setPlaceholderText(QString::fromUtf8("请输入管理员邀请码"));

	layout->addRow(QString::fromUtf8("用户名:"), userEdit);
	layout->addRow(QString::fromUtf8("密码:"), passEdit);
	layout->addRow(QString::fromUtf8("确认密码:"), confirmEdit);
	layout->addRow(QString::fromUtf8("真实姓名:"), realNameEdit);
	layout->addRow(QString::fromUtf8("邮箱:"), emailEdit);
	layout->addRow(QString::fromUtf8("手机号:"), phoneEdit);
	layout->addRow(QString::fromUtf8("邀请码:"), inviteEdit);

	QHBoxLayout *btnLayout = new QHBoxLayout();
	QPushButton *okBtn = new QPushButton(QString::fromUtf8("注册"));
	QPushButton *cancelBtn = new QPushButton(QString::fromUtf8("取消"));
	btnLayout->addStretch();
	btnLayout->addWidget(okBtn);
	btnLayout->addWidget(cancelBtn);
	layout->addRow(btnLayout);

	connect(okBtn, &QPushButton::clicked, &regDlg, &QDialog::accept);
	connect(cancelBtn, &QPushButton::clicked, &regDlg, &QDialog::reject);

	if (regDlg.exec() != QDialog::Accepted) {
		return;
	}

	QString newUser = userEdit->text().trimmed();
	QString newPass = passEdit->text();
	QString confirmPass = confirmEdit->text();
	QString realName = realNameEdit->text().trimmed();
	QString email = emailEdit->text().trimmed();
	QString phone = phoneEdit->text().trimmed();
	QString inviteCode = inviteEdit->text().trimmed();

	if (newUser.size() < 3) {
		QMessageBox::warning(this, QString::fromUtf8("注册失败"),
		                     QString::fromUtf8("用户名至少需要3个字符"));
		return;
	}
	if (newPass.size() < 6) {
		QMessageBox::warning(this, QString::fromUtf8("注册失败"),
		                     QString::fromUtf8("密码至少需要6个字符"));
		return;
	}
	if (newPass != confirmPass) {
		QMessageBox::warning(this, QString::fromUtf8("注册失败"),
		                     QString::fromUtf8("两次输入的密码不一致"));
		return;
	}
	if (realName.isEmpty()) {
		QMessageBox::warning(this, QString::fromUtf8("注册失败"),
		                     QString::fromUtf8("请输入真实姓名"));
		return;
	}
	if (email.isEmpty()) {
		QMessageBox::warning(this, QString::fromUtf8("注册失败"),
		                     QString::fromUtf8("请输入邮箱"));
		return;
	}

	const QByteArray inviteHash = QByteArray::fromHex(
		QByteArrayLiteral("ad4ede194ffd1e8711b59ae9aba74cbd3b32bf41cff64ed2e1cd368bc71f0563"));
	const QByteArray inputHash = QCryptographicHash::hash(
		inviteCode.toUtf8(), QCryptographicHash::Sha256);
	if (inputHash != inviteHash) {
		QMessageBox::warning(this, QString::fromUtf8("注册失败"),
		                     QString::fromUtf8("邀请码不正确，请联系系统管理员获取"));
		return;
	}

	m_dbManager->initialize();
		bool ok = m_dbManager->registerAdmin(newUser, newPass, realName, email, phone, inviteCode);
	if (ok) {
		m_dbManager->addSystemLog(newUser, QString::fromUtf8("管理员注册"), getClientIP());
		QMessageBox::information(&regDlg, QString::fromUtf8("注册成功"),
		                         QString::fromUtf8("管理员 %1 注册成功，请登录").arg(newUser));
		ui->lineUsername->setText(newUser);
		ui->linePassword->clear();
		ui->linePassword->setFocus();
	} else {
		QMessageBox::warning(&regDlg, QString::fromUtf8("注册失败"),
		                     QString::fromUtf8("注册失败，用户名可能已存在"));
	}
}

void AdminLoginDialog::attemptLogin(const QString &username, const QString &password) {
	m_dbManager->initialize();

	m_dbManager->verifyAdminLogin(username, password);
}

void AdminLoginDialog::generateCaptcha() {
	m_captchaCode = QString::number(QRandomGenerator::global()->bounded(1000, 10000));
	ui->labelCaptchaCode->setText(m_captchaCode);
}

bool AdminLoginDialog::validateCaptcha(const QString &input) {
	return input.trimmed() == m_captchaCode;
}

bool AdminLoginDialog::eventFilter(QObject *obj, QEvent *event) {
	if (obj == ui->labelCaptchaCode && event->type() == QEvent::MouseButtonPress) {
		QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
		if (mouseEvent->button() == Qt::LeftButton) {
			generateCaptcha();
			ui->lineCaptcha->clear();
			return true;
		}
	}
	return QDialog::eventFilter(obj, event);
}

QString AdminLoginDialog::getClientIP() {
	// 获取所有网络接口
	QList<QNetworkInterface> interfaces = QNetworkInterface::allInterfaces();
	
	// 遍历所有接口
	for (const QNetworkInterface &interface : interfaces) {
		// 跳过本地回环接口和未激活的接口
		if (interface.flags() & QNetworkInterface::IsLoopBack || !(interface.flags() & QNetworkInterface::IsUp)) {
			continue;
		}
		
		// 获取接口的所有地址
		QList<QNetworkAddressEntry> entries = interface.addressEntries();
		for (const QNetworkAddressEntry &entry : entries) {
			// 只返回IPv4地址
			if (entry.ip().protocol() == QAbstractSocket::IPv4Protocol) {
				return entry.ip().toString();
			}
		}
	}
	
	// 如果没有找到有效的IP地址，返回空字符串
	return "";
}

void AdminLoginDialog::setupPasswordToggles() {
	setupPasswordToggle(ui->linePassword);
}

void AdminLoginDialog::setupPasswordToggle(QLineEdit *lineEdit) {
	QAction *action = lineEdit->addAction(createEyeIcon(false), QLineEdit::TrailingPosition);
	action->setCheckable(true);
	connect(action, &QAction::toggled, this, [lineEdit, action](bool checked) {
		lineEdit->setEchoMode(checked ? QLineEdit::Normal : QLineEdit::Password);
		action->setIcon(createEyeIcon(checked));
	});
}

QIcon AdminLoginDialog::createEyeIcon(bool open) {
	QPixmap pix(22, 20);
	pix.fill(Qt::transparent);
	QPainter p(&pix);
	p.setRenderHint(QPainter::Antialiasing);
	if (open) {
		p.setPen(QPen(QColor("#666"), 2));
		p.setBrush(Qt::NoBrush);
		p.drawEllipse(QPointF(11, 10), 8, 6);
		p.setBrush(QColor("#333"));
		p.drawEllipse(QPointF(11, 10), 3, 5);
	} else {
		p.setPen(QPen(QColor("#888"), 2));
		p.setBrush(Qt::NoBrush);
		p.drawEllipse(QPointF(11, 10), 8, 6);
		p.drawLine(QPointF(3, 4), QPointF(19, 16));
	}
	p.end();
	return QIcon(pix);
}
