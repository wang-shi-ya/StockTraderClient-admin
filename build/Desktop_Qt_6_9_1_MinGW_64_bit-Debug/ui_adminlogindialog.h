/********************************************************************************
** Form generated from reading UI file 'adminlogindialog.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADMINLOGINDIALOG_H
#define UI_ADMINLOGINDIALOG_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_AdminLoginDialog
{
public:
    QVBoxLayout *verticalLayout;
    QSpacerItem *topSpacer;
    QHBoxLayout *titleLayout;
    QLabel *labelTitle;
    QSpacerItem *titleSpacer;
    QGridLayout *gridLayout;
    QLabel *labelUsername;
    QLineEdit *lineUsername;
    QLabel *labelPassword;
    QLineEdit *linePassword;
    QLabel *labelCaptcha;
    QHBoxLayout *captchaLayout;
    QLineEdit *lineCaptcha;
    QLabel *labelCaptchaCode;
    QSpacerItem *formSpacer;
    QHBoxLayout *buttonLayout;
    QPushButton *btnLogin;
    QPushButton *btnRegister;
    QPushButton *btnCancel;
    QSpacerItem *bottomSpacer;

    void setupUi(QDialog *AdminLoginDialog)
    {
        if (AdminLoginDialog->objectName().isEmpty())
            AdminLoginDialog->setObjectName("AdminLoginDialog");
        AdminLoginDialog->resize(248, 217);
        QIcon icon;
        icon.addFile(QString::fromUtf8("."), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        AdminLoginDialog->setWindowIcon(icon);
        verticalLayout = new QVBoxLayout(AdminLoginDialog);
        verticalLayout->setObjectName("verticalLayout");
        topSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(topSpacer);

        titleLayout = new QHBoxLayout();
        titleLayout->setObjectName("titleLayout");
        labelTitle = new QLabel(AdminLoginDialog);
        labelTitle->setObjectName("labelTitle");
        labelTitle->setAlignment(Qt::AlignmentFlag::AlignCenter);

        titleLayout->addWidget(labelTitle);


        verticalLayout->addLayout(titleLayout);

        titleSpacer = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(titleSpacer);

        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        labelUsername = new QLabel(AdminLoginDialog);
        labelUsername->setObjectName("labelUsername");

        gridLayout->addWidget(labelUsername, 0, 0, 1, 1);

        lineUsername = new QLineEdit(AdminLoginDialog);
        lineUsername->setObjectName("lineUsername");

        gridLayout->addWidget(lineUsername, 0, 1, 1, 1);

        labelPassword = new QLabel(AdminLoginDialog);
        labelPassword->setObjectName("labelPassword");

        gridLayout->addWidget(labelPassword, 1, 0, 1, 1);

        linePassword = new QLineEdit(AdminLoginDialog);
        linePassword->setObjectName("linePassword");
        linePassword->setEchoMode(QLineEdit::EchoMode::Password);

        gridLayout->addWidget(linePassword, 1, 1, 1, 1);

        labelCaptcha = new QLabel(AdminLoginDialog);
        labelCaptcha->setObjectName("labelCaptcha");

        gridLayout->addWidget(labelCaptcha, 2, 0, 1, 1);

        captchaLayout = new QHBoxLayout();
        captchaLayout->setObjectName("captchaLayout");
        lineCaptcha = new QLineEdit(AdminLoginDialog);
        lineCaptcha->setObjectName("lineCaptcha");
        lineCaptcha->setMaximumSize(QSize(100, 16777215));

        captchaLayout->addWidget(lineCaptcha);

        labelCaptchaCode = new QLabel(AdminLoginDialog);
        labelCaptchaCode->setObjectName("labelCaptchaCode");
        labelCaptchaCode->setMinimumSize(QSize(80, 30));
        labelCaptchaCode->setMaximumSize(QSize(80, 30));
        labelCaptchaCode->setAlignment(Qt::AlignmentFlag::AlignCenter);

        captchaLayout->addWidget(labelCaptchaCode);


        gridLayout->addLayout(captchaLayout, 2, 1, 1, 1);


        verticalLayout->addLayout(gridLayout);

        formSpacer = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(formSpacer);

        buttonLayout = new QHBoxLayout();
        buttonLayout->setObjectName("buttonLayout");
        btnLogin = new QPushButton(AdminLoginDialog);
        btnLogin->setObjectName("btnLogin");

        buttonLayout->addWidget(btnLogin);

        btnRegister = new QPushButton(AdminLoginDialog);
        btnRegister->setObjectName("btnRegister");

        buttonLayout->addWidget(btnRegister);

        btnCancel = new QPushButton(AdminLoginDialog);
        btnCancel->setObjectName("btnCancel");

        buttonLayout->addWidget(btnCancel);


        verticalLayout->addLayout(buttonLayout);

        bottomSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(bottomSpacer);


        retranslateUi(AdminLoginDialog);

        btnLogin->setDefault(true);


        QMetaObject::connectSlotsByName(AdminLoginDialog);
    } // setupUi

    void retranslateUi(QDialog *AdminLoginDialog)
    {
        AdminLoginDialog->setWindowTitle(QCoreApplication::translate("AdminLoginDialog", "\347\256\241\347\220\206\345\221\230\347\231\273\345\275\225 - \350\202\241\347\245\250\344\272\244\346\230\223\347\263\273\347\273\237", nullptr));
        labelTitle->setText(QCoreApplication::translate("AdminLoginDialog", "\350\202\241\347\245\250\344\272\244\346\230\223\347\256\241\347\220\206\347\263\273\347\273\237 - \347\256\241\347\220\206\345\221\230\347\231\273\345\275\225", nullptr));
        labelUsername->setText(QCoreApplication::translate("AdminLoginDialog", "\347\224\250\346\210\267\345\220\215\357\274\232", nullptr));
        lineUsername->setPlaceholderText(QCoreApplication::translate("AdminLoginDialog", "\350\257\267\350\276\223\345\205\245\347\256\241\347\220\206\345\221\230\347\224\250\346\210\267\345\220\215", nullptr));
        labelPassword->setText(QCoreApplication::translate("AdminLoginDialog", "\345\257\206\347\240\201\357\274\232", nullptr));
        linePassword->setPlaceholderText(QCoreApplication::translate("AdminLoginDialog", "\350\257\267\350\276\223\345\205\245\345\257\206\347\240\201", nullptr));
        labelCaptcha->setText(QCoreApplication::translate("AdminLoginDialog", "\351\252\214\350\257\201\347\240\201\357\274\232", nullptr));
        lineCaptcha->setPlaceholderText(QCoreApplication::translate("AdminLoginDialog", "\350\257\267\350\276\223\345\205\245\351\252\214\350\257\201\347\240\201", nullptr));
        labelCaptchaCode->setStyleSheet(QCoreApplication::translate("AdminLoginDialog", "background-color: #f0f0f0; border: 1px solid #ccc; font-size: 18px; font-weight: bold; color: #333;", nullptr));
        btnLogin->setText(QCoreApplication::translate("AdminLoginDialog", "\347\231\273\345\275\225", nullptr));
        btnRegister->setText(QCoreApplication::translate("AdminLoginDialog", "\346\263\250\345\206\214", nullptr));
        btnCancel->setText(QCoreApplication::translate("AdminLoginDialog", "\345\217\226\346\266\210", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AdminLoginDialog: public Ui_AdminLoginDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADMINLOGINDIALOG_H
