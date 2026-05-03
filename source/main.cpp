#include <QApplication>
#include "adminlogindialog.h"
#include "adminmainwindow.h"

int main(int argc, char *argv[]) {
	QApplication a(argc, argv);
	a.setQuitOnLastWindowClosed(false);

	while (true) {
		AdminLoginDialog loginDialog;
		if (loginDialog.exec() != QDialog::Accepted) {
			break;
		}
		QString username = loginDialog.getUsername();
		QString realName = loginDialog.getRealName();

		AdminMainWindow mainWindow(username, realName);
		QObject::connect(&mainWindow, &AdminMainWindow::logoutRequested, [&]() {
			QApplication::quit();
		});
		mainWindow.show();
		a.exec();
	}

	return 0;
}
