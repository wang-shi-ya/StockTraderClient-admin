#pragma once

#include <QObject>
#include <QString>
#include <QDateTime>
#include <QList>
#include <QMap>
#include <QVariant>
#include <QEventLoop>
#include <QJsonObject>
#include <QJsonArray>

class AdminDbManager : public QObject
{
    Q_OBJECT
public:
    explicit AdminDbManager(QObject *parent = nullptr);
    ~AdminDbManager() override = default;

    void initialize();

    // Login — already signal-based, keep the same
    void verifyAdminLogin(const QString &username, const QString &password);
    bool registerAdmin(const QString &username, const QString &password,
                       const QString &realName, const QString &email,
                       const QString &phone, const QString &inviteCode = "");
    void updateLastLoginTime(const QString &username);

    // System logs
    void addSystemLog(const QString &operatorName, const QString &operationType, const QString &ipAddress = "");
    QList<QMap<QString, QVariant>> getSystemLogs(int page = 1, int pageSize = 10, const QString &operatorName = "", const QString &startDate = "", const QString &endDate = "");
    int getSystemLogCount(const QString &operatorName = "", const QString &startDate = "", const QString &endDate = "");

    // Companies
    QList<QMap<QString, QVariant>> getCompanies(int page = 1, int pageSize = 10,
                                                 const QString &companyName = "",
                                                 const QString &stockCode = "",
                                                 const QString &industry = "");
    int getCompanyCount(const QString &companyName = "", const QString &stockCode = "",
                        const QString &industry = "");
    QStringList getIndustries();
    bool addCompany(const QMap<QString, QVariant> &companyData);
    bool updateCompany(int companyId, const QMap<QString, QVariant> &companyData);
    bool deleteCompany(int companyId);
    QMap<QString, QVariant> getCompanyById(int companyId);

    // Stocks
    QList<QMap<QString, QVariant>> getStocks(int page = 1, int pageSize = 10,
                                              const QString &symbol = "", const QString &name = "");
    int getStockCount(const QString &symbol = "", const QString &name = "");
    bool addStock(const QMap<QString, QVariant> &stockData);
    bool updateStock(int stockId, const QMap<QString, QVariant> &stockData);
    bool deleteStock(int stockId);
    QMap<QString, QVariant> getStockById(int stockId);

    // Users
    QList<QMap<QString, QVariant>> getUsers(int page = 1, int pageSize = 10,
                                             const QString &username = "", const QString &realName = "");
    int getUserCount(const QString &username = "", const QString &realName = "");
    QMap<QString, QVariant> getUserById(int userId);
    bool updateUserStatus(int userId, const QString &status);

    // Admins
    QList<QMap<QString, QVariant>> getAdmins(int page = 1, int pageSize = 10,
                                              const QString &username = "", const QString &realName = "");
    int getAdminCount(const QString &username = "", const QString &realName = "");
    QMap<QString, QVariant> getAdminById(int adminId);
    QMap<QString, QVariant> getAdminByUsername(const QString &username);
    bool updateAdminProfile(const QMap<QString, QVariant> &profileData);
    bool changeAdminPassword(const QString &oldPassword, const QString &newPassword);

    QJsonObject getDashboard();

    // Announcements
    QList<QMap<QString, QVariant>> getAnnouncements(int page = 1, int pageSize = 10,
                                                     const QString &title = "", int companyId = -1);
    int getAnnouncementCount(const QString &title = "", int companyId = -1);
    QMap<QString, QVariant> getAnnouncementById(int announcementId);
    bool addAnnouncement(const QMap<QString, QVariant> &announcementData);
    bool updateAnnouncementStatus(int announcementId, const QString &status);
    bool updateAnnouncement(int announcementId, const QMap<QString, QVariant> &data);
    bool deleteAnnouncement(int announcementId);
    QList<QMap<QString, QVariant>> getAllCompanies();

    // Statistics
    QMap<QString, int> getStatistics();

signals:
    void loginSuccess(const QString &username, const QString &realName);
    void loginFailed(const QString &message);

private:
    // Blocking HTTP helpers
    QJsonObject syncGet(const QString &path);
    QJsonObject syncPost(const QString &path, const QJsonObject &body);
    QJsonObject syncPut(const QString &path, const QJsonObject &body);
    QJsonObject syncDelete(const QString &path);

    QMap<QString, QVariant> rowToMap(const QJsonObject &obj, const QStringList &fields) const;
    QList<QMap<QString, QVariant>> rowsToList(const QJsonArray &arr, const QStringList &fields) const;

    int m_lastTotal = 0; // cached total from last paginated query
};
