#pragma once

#include <QDialog>
#include <QString>
#include <QEvent>
#include <QIcon>
class QLineEdit;
class QAction;

QT_BEGIN_NAMESPACE
namespace Ui { class AdminLoginDialog; }
QT_END_NAMESPACE

class AdminDbManager;

class AdminLoginDialog : public QDialog {
	Q_OBJECT
public:
	explicit AdminLoginDialog(QWidget *parent = nullptr);
	~AdminLoginDialog() override;

	QString getUsername() const;
	QString getRealName() const;

private slots:
	void onLoginClicked();
	void onRegisterClicked();
	void onCancelClicked();

private:
	void setupUi();
	void setupConnections();
	void attemptLogin(const QString &username, const QString &password);
	void setupPasswordToggles();
	void setupPasswordToggle(QLineEdit *lineEdit);
	static QIcon createEyeIcon(bool open);
	void generateCaptcha();
	bool validateCaptcha(const QString &input);
	bool eventFilter(QObject *obj, QEvent *event) override;
	QString getClientIP(); // 获取客户端IP地址

	Ui::AdminLoginDialog *ui;
	AdminDbManager *m_dbManager;
	QString m_captchaCode;
	QString m_username;
	QString m_realName;
};
