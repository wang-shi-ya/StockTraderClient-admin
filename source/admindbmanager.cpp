#include "admindbmanager.h"
#include "httpmanager.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QNetworkReply>
#include <QUrlQuery>
#include <QDebug>

// ---------------------------------------------------------------------------
// Construction
// ---------------------------------------------------------------------------
AdminDbManager::AdminDbManager(QObject *parent)
    : QObject(parent)
{
}

void AdminDbManager::initialize()
{
    // HTTP-based — nothing to initialize; server health is checked per-request
}

// ---------------------------------------------------------------------------
// Blocking HTTP helpers
// ---------------------------------------------------------------------------
QJsonObject AdminDbManager::syncGet(const QString &path)
{
    QEventLoop loop;
    QNetworkReply *reply = HttpManager::instance().get(path);
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();
    QJsonObject resp = HttpManager::parseResponse(reply);
    reply->deleteLater();
    return resp;
}

QJsonObject AdminDbManager::syncPost(const QString &path, const QJsonObject &body)
{
    QEventLoop loop;
    QNetworkReply *reply = HttpManager::instance().post(path, body);
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();
    QJsonObject resp = HttpManager::parseResponse(reply);
    reply->deleteLater();
    return resp;
}

QJsonObject AdminDbManager::syncPut(const QString &path, const QJsonObject &body)
{
    QEventLoop loop;
    QNetworkReply *reply = HttpManager::instance().put(path, body);
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();
    QJsonObject resp = HttpManager::parseResponse(reply);
    reply->deleteLater();
    return resp;
}

QJsonObject AdminDbManager::syncDelete(const QString &path)
{
    QEventLoop loop;
    QNetworkReply *reply = HttpManager::instance().del(path);
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();
    QJsonObject resp = HttpManager::parseResponse(reply);
    reply->deleteLater();
    return resp;
}

// ---------------------------------------------------------------------------
// Field mapping helpers
// ---------------------------------------------------------------------------
QMap<QString, QVariant> AdminDbManager::rowToMap(const QJsonObject &obj,
                                                  const QStringList &fields) const
{
    QMap<QString, QVariant> map;
    for (const QString &f : fields) {
        if (obj.contains(f)) {
            QJsonValue v = obj.value(f);
            if (v.isString())  map[f] = v.toString();
            else if (v.isDouble()) map[f] = v.toDouble();
            else               map[f] = v.toVariant();
        }
    }
    return map;
}

QList<QMap<QString, QVariant>> AdminDbManager::rowsToList(const QJsonArray &arr,
                                                           const QStringList &fields) const
{
    QList<QMap<QString, QVariant>> list;
    for (const QJsonValue &v : arr) {
        list.append(rowToMap(v.toObject(), fields));
    }
    return list;
}

// ---------------------------------------------------------------------------
// Company field mapping (server JSON keys → client map keys)
// ---------------------------------------------------------------------------
static QMap<QString, QVariant> companyToMap(const QJsonObject &obj)
{
    QMap<QString, QVariant> m;
    m["id"]         = obj.value("id").toInt();
    m["stock_code"] = obj.value("symbol").toString();
    m["company_name"] = obj.value("name").toString();
    m["industry"]   = obj.value("industry").toString();
    m["sector"]     = obj.value("sector").toString();
    m["market_cap"] = obj.value("market_cap").toDouble();
    m["pe_ratio"]   = obj.value("pe").toDouble();
    m["pb_ratio"]   = obj.value("pb").toDouble();
    return m;
}

// ---------------------------------------------------------------------------
// Auth
// ---------------------------------------------------------------------------
void AdminDbManager::verifyAdminLogin(const QString &username, const QString &password)
{
    QJsonObject body;
    body["username"] = username;
    body["password"] = password;

    QJsonObject resp = syncPost("/api/admin/login", body);

    if (!HttpManager::isSuccess(resp)) {
        emit loginFailed(HttpManager::errorMessage(resp));
        return;
    }

    QJsonObject data = HttpManager::dataObject(resp);
    QString token = data.value("token").toString();
    QString realName = data.value("realName").toString();

    HttpManager::instance().setAuthToken(token);
    emit loginSuccess(username, realName);
}

bool AdminDbManager::registerAdmin(const QString &username, const QString &password,
                                    const QString &realName, const QString &email,
                                    const QString &phone, const QString &inviteCode)
{
    QJsonObject body;
    body["username"] = username.trimmed();
    body["password"] = password;
    body["realName"] = realName.trimmed();
    body["email"]    = email.trimmed();
    body["phone"]    = phone.trimmed();
    body["inviteCode"] = inviteCode.trimmed();

    QJsonObject resp = syncPost("/api/admin/register", body);
    return HttpManager::isSuccess(resp);
}

void AdminDbManager::updateLastLoginTime(const QString &username)
{
    // Handled server-side on login; no-op on client
    Q_UNUSED(username);
}

// ---------------------------------------------------------------------------
// System Logs
// ---------------------------------------------------------------------------
void AdminDbManager::addSystemLog(const QString &operatorName, const QString &operationType,
                                   const QString &ipAddress)
{
    QJsonObject body;
    body["operator"] = operatorName;
    body["operation_type"] = operationType;
    body["ip_address"] = ipAddress;

    syncPost("/api/admin/system-logs", body);
    // fire-and-forget
}

QList<QMap<QString, QVariant>> AdminDbManager::getSystemLogs(int page, int pageSize,
                                                              const QString &operatorName,
                                                              const QString &startDate,
                                                              const QString &endDate)
{
    QString path = QString("/api/admin/system-logs?page=%1&pageSize=%2").arg(page).arg(pageSize);
    if (!operatorName.isEmpty())
        path += "&operator=" + operatorName;
    if (!startDate.isEmpty())
        path += "&startDate=" + startDate;
    if (!endDate.isEmpty())
        path += "&endDate=" + endDate;

    QJsonObject resp = syncGet(path);
    if (!HttpManager::isSuccess(resp)) return {};

    QJsonObject data = HttpManager::dataObject(resp);
    QJsonArray rows = data.value("rows").toArray();
    m_lastTotal = data.value("total").toInt();

    QStringList fields = {"id", "operator", "operation_type", "operation_time", "ip_address"};
    return rowsToList(rows, fields);
}

int AdminDbManager::getSystemLogCount(const QString &operatorName, const QString &startDate, const QString &endDate)
{
    QString path = QString("/api/admin/system-logs?page=1&pageSize=1");
    if (!operatorName.isEmpty())
        path += "&operator=" + operatorName;
    if (!startDate.isEmpty())
        path += "&startDate=" + startDate;
    if (!endDate.isEmpty())
        path += "&endDate=" + endDate;

    QJsonObject resp = syncGet(path);
    if (!HttpManager::isSuccess(resp)) return 0;
    return HttpManager::dataObject(resp).value("total").toInt();
}

// ---------------------------------------------------------------------------
// Companies
// ---------------------------------------------------------------------------
QList<QMap<QString, QVariant>> AdminDbManager::getCompanies(int page, int pageSize,
                                                             const QString &companyName,
                                                             const QString &stockCode,
                                                             const QString &industry)
{
    QString path = QString("/api/admin/companies?page=%1&pageSize=%2").arg(page).arg(pageSize);
    if (!companyName.isEmpty()) path += "&name=" + companyName;
    if (!stockCode.isEmpty())  path += "&symbol=" + stockCode;
    if (!industry.isEmpty() && industry != QString::fromUtf8("全部行业"))
        path += "&industry=" + industry;

    QJsonObject resp = syncGet(path);
    if (!HttpManager::isSuccess(resp)) return {};

    QJsonObject data = HttpManager::dataObject(resp);
    QJsonArray rows = data.value("rows").toArray();
    m_lastTotal = data.value("total").toInt();

    QList<QMap<QString, QVariant>> companies;
    for (const QJsonValue &v : rows)
        companies.append(companyToMap(v.toObject()));
    return companies;
}

int AdminDbManager::getCompanyCount(const QString &companyName, const QString &stockCode,
                                     const QString &industry)
{
    QString path = QString("/api/admin/companies?page=1&pageSize=1");
    if (!companyName.isEmpty()) path += "&name=" + companyName;
    if (!stockCode.isEmpty())  path += "&symbol=" + stockCode;
    if (!industry.isEmpty() && industry != QString::fromUtf8("全部行业"))
        path += "&industry=" + industry;

    QJsonObject resp = syncGet(path);
    if (!HttpManager::isSuccess(resp)) return 0;
    return HttpManager::dataObject(resp).value("total").toInt();
}

QStringList AdminDbManager::getIndustries()
{
    QJsonObject resp = syncGet("/api/admin/industries");
    if (!HttpManager::isSuccess(resp)) return {};

    // Endpoint returns {code:0, data: ["行业1", ...]}
    QJsonArray dataArr = resp.value("data").toArray();
    QStringList industries;
    for (const QJsonValue &v : dataArr)
        industries.append(v.toString());
    return industries;
}

bool AdminDbManager::addCompany(const QMap<QString, QVariant> &companyData)
{
    QJsonObject body;
    body["symbol"]    = companyData.value("stock_code").toString();
    body["name"]      = companyData.value("company_name").toString();
    body["industry"]  = companyData.value("industry").toString();
    body["sector"]    = companyData.value("sector").toString();
    body["market_cap"] = companyData.value("market_cap").toDouble();
    body["pe"]        = companyData.value("pe_ratio").toDouble();
    body["pb"]        = companyData.value("pb_ratio").toDouble();

    QJsonObject resp = syncPost("/api/admin/companies", body);
    return HttpManager::isSuccess(resp);
}

bool AdminDbManager::updateCompany(int companyId, const QMap<QString, QVariant> &companyData)
{
    QJsonObject body;
    body["symbol"]    = companyData.value("stock_code").toString();
    body["name"]      = companyData.value("company_name").toString();
    body["industry"]  = companyData.value("industry").toString();
    body["sector"]    = companyData.value("sector").toString();
    body["market_cap"] = companyData.value("market_cap").toDouble();
    body["pe"]        = companyData.value("pe_ratio").toDouble();
    body["pb"]        = companyData.value("pb_ratio").toDouble();

    QJsonObject resp = syncPut(QString("/api/admin/companies/%1").arg(companyId), body);
    return HttpManager::isSuccess(resp);
}

bool AdminDbManager::deleteCompany(int companyId)
{
    QJsonObject resp = syncDelete(QString("/api/admin/companies/%1").arg(companyId));
    return HttpManager::isSuccess(resp);
}

QMap<QString, QVariant> AdminDbManager::getCompanyById(int companyId)
{
    QJsonObject resp = syncGet(QString("/api/admin/companies/%1").arg(companyId));
    if (!HttpManager::isSuccess(resp)) return {};
    return companyToMap(HttpManager::dataObject(resp));
}

// ---------------------------------------------------------------------------
// Stocks
// ---------------------------------------------------------------------------
QList<QMap<QString, QVariant>> AdminDbManager::getStocks(int page, int pageSize,
                                                          const QString &symbol, const QString &name)
{
    QString path = QString("/api/admin/stocks?page=%1&pageSize=%2").arg(page).arg(pageSize);
    if (!symbol.isEmpty()) path += "&symbol=" + symbol;
    if (!name.isEmpty())   path += "&name=" + name;

    QJsonObject resp = syncGet(path);
    if (!HttpManager::isSuccess(resp)) return {};

    QJsonObject data = HttpManager::dataObject(resp);
    m_lastTotal = data.value("total").toInt();

    QStringList fields = {"id", "symbol", "name", "updated_at"};
    return rowsToList(data.value("rows").toArray(), fields);
}

int AdminDbManager::getStockCount(const QString &symbol, const QString &name)
{
    QString path = QString("/api/admin/stocks?page=1&pageSize=1");
    if (!symbol.isEmpty()) path += "&symbol=" + symbol;
    if (!name.isEmpty())   path += "&name=" + name;

    QJsonObject resp = syncGet(path);
    if (!HttpManager::isSuccess(resp)) return 0;
    return HttpManager::dataObject(resp).value("total").toInt();
}

bool AdminDbManager::addStock(const QMap<QString, QVariant> &stockData)
{
    QJsonObject body;
    body["symbol"] = stockData.value("symbol").toString();
    body["name"]   = stockData.value("name").toString();

    QJsonObject resp = syncPost("/api/admin/stocks", body);
    return HttpManager::isSuccess(resp);
}

bool AdminDbManager::updateStock(int stockId, const QMap<QString, QVariant> &stockData)
{
    QJsonObject body;
    body["symbol"] = stockData.value("symbol").toString();
    body["name"]   = stockData.value("name").toString();

    QJsonObject resp = syncPut(QString("/api/admin/stocks/%1").arg(stockId), body);
    return HttpManager::isSuccess(resp);
}

bool AdminDbManager::deleteStock(int stockId)
{
    QJsonObject resp = syncDelete(QString("/api/admin/stocks/%1").arg(stockId));
    return HttpManager::isSuccess(resp);
}

QMap<QString, QVariant> AdminDbManager::getStockById(int stockId)
{
    QJsonObject resp = syncGet(QString("/api/admin/stocks/%1").arg(stockId));
    if (!HttpManager::isSuccess(resp)) return {};

    QJsonObject obj = HttpManager::dataObject(resp);
    QStringList fields = {"id", "symbol", "name", "updated_at"};
    return rowToMap(obj, fields);
}

// ---------------------------------------------------------------------------
// Users
// ---------------------------------------------------------------------------
QList<QMap<QString, QVariant>> AdminDbManager::getUsers(int page, int pageSize,
                                                         const QString &username, const QString &realName)
{
    QString path = QString("/api/admin/users?page=%1&pageSize=%2").arg(page).arg(pageSize);
    if (!username.isEmpty()) path += "&username=" + username;
    if (!realName.isEmpty()) path += "&realName=" + realName;

    QJsonObject resp = syncGet(path);
    if (!HttpManager::isSuccess(resp)) return {};

    QJsonObject data = HttpManager::dataObject(resp);
    m_lastTotal = data.value("total").toInt();

    QStringList fields = {"id", "username", "real_name", "email", "phone",
                          "created_at", "last_login_time", "status"};
    return rowsToList(data.value("rows").toArray(), fields);
}

int AdminDbManager::getUserCount(const QString &username, const QString &realName)
{
    QString path = QString("/api/admin/users?page=1&pageSize=1");
    if (!username.isEmpty()) path += "&username=" + username;
    if (!realName.isEmpty()) path += "&realName=" + realName;

    QJsonObject resp = syncGet(path);
    if (!HttpManager::isSuccess(resp)) return 0;
    return HttpManager::dataObject(resp).value("total").toInt();
}

QMap<QString, QVariant> AdminDbManager::getUserById(int userId)
{
    QJsonObject resp = syncGet(QString("/api/admin/users/%1").arg(userId));
    if (!HttpManager::isSuccess(resp)) return {};

    QJsonObject obj = HttpManager::dataObject(resp);
    QStringList fields = {"id", "username", "real_name", "email", "phone",
                          "id_card", "address", "created_at", "last_login_time", "status"};
    return rowToMap(obj, fields);
}

bool AdminDbManager::updateUserStatus(int userId, const QString &status)
{
    QJsonObject body;
    body["status"] = status;

    QJsonObject resp = syncPut(QString("/api/admin/users/%1/status").arg(userId), body);
    return HttpManager::isSuccess(resp);
}

// ---------------------------------------------------------------------------
// Admins
// ---------------------------------------------------------------------------
QList<QMap<QString, QVariant>> AdminDbManager::getAdmins(int page, int pageSize,
                                                          const QString &username, const QString &realName)
{
    QString path = QString("/api/admin/admins?page=%1&pageSize=%2").arg(page).arg(pageSize);
    if (!username.isEmpty()) path += "&username=" + username;
    if (!realName.isEmpty()) path += "&realName=" + realName;

    QJsonObject resp = syncGet(path);
    if (!HttpManager::isSuccess(resp)) return {};

    QJsonObject data = HttpManager::dataObject(resp);
    m_lastTotal = data.value("total").toInt();

    QStringList fields = {"id", "username", "real_name", "email", "phone",
                          "created_at", "last_login_time", "status"};
    return rowsToList(data.value("rows").toArray(), fields);
}

int AdminDbManager::getAdminCount(const QString &username, const QString &realName)
{
    QString path = QString("/api/admin/admins?page=1&pageSize=1");
    if (!username.isEmpty()) path += "&username=" + username;
    if (!realName.isEmpty()) path += "&realName=" + realName;

    QJsonObject resp = syncGet(path);
    if (!HttpManager::isSuccess(resp)) return 0;
    return HttpManager::dataObject(resp).value("total").toInt();
}

QMap<QString, QVariant> AdminDbManager::getAdminById(int adminId)
{
    QJsonObject resp = syncGet(QString("/api/admin/admins/%1").arg(adminId));
    if (!HttpManager::isSuccess(resp)) return {};

    QJsonObject obj = HttpManager::dataObject(resp);
    QStringList fields = {"id", "username", "real_name", "email", "phone",
                          "created_at", "last_login_time", "status"};
    return rowToMap(obj, fields);
}

QMap<QString, QVariant> AdminDbManager::getAdminByUsername(const QString &username)
{
    QJsonObject resp = syncGet(QString("/api/admin/profile?username=%1").arg(username));
    if (!HttpManager::isSuccess(resp)) return {};

    QJsonObject obj = HttpManager::dataObject(resp);
    QStringList fields = {"id", "username", "real_name", "gender", "email", "phone",
                          "created_at", "last_login_time", "status"};
    return rowToMap(obj, fields);
}

bool AdminDbManager::updateAdminProfile(const QMap<QString, QVariant> &profileData)
{
    QJsonObject body;
    if (profileData.contains("realName"))
        body["realName"] = profileData.value("realName").toString();
    if (profileData.contains("gender"))
        body["gender"] = profileData.value("gender").toString();
    if (profileData.contains("email"))
        body["email"] = profileData.value("email").toString();
    if (profileData.contains("phone"))
        body["phone"] = profileData.value("phone").toString();

    QJsonObject resp = syncPut("/api/admin/profile", body);
    return HttpManager::isSuccess(resp);
}

bool AdminDbManager::changeAdminPassword(const QString &oldPassword, const QString &newPassword)
{
    QJsonObject body;
    body["oldPassword"] = oldPassword;
    body["newPassword"] = newPassword;

    QJsonObject resp = syncPut("/api/admin/change-password", body);
    return HttpManager::isSuccess(resp);
}

// ---------------------------------------------------------------------------
// Announcements
// ---------------------------------------------------------------------------
QList<QMap<QString, QVariant>> AdminDbManager::getAnnouncements(int page, int pageSize,
                                                                 const QString &title, int companyId)
{
    QString path = QString("/api/admin/announcements?page=%1&pageSize=%2").arg(page).arg(pageSize);
    if (!title.isEmpty()) path += "&title=" + title;
    if (companyId > 0)    path += "&companyId=" + QString::number(companyId);

    QJsonObject resp = syncGet(path);
    if (!HttpManager::isSuccess(resp)) return {};

    QJsonObject data = HttpManager::dataObject(resp);
    m_lastTotal = data.value("total").toInt();

    QStringList fields = {"id", "company_id", "company_name", "title", "content",
                          "images", "status", "created_at"};
    return rowsToList(data.value("rows").toArray(), fields);
}

int AdminDbManager::getAnnouncementCount(const QString &title, int companyId)
{
    QString path = QString("/api/admin/announcements?page=1&pageSize=1");
    if (!title.isEmpty()) path += "&title=" + title;
    if (companyId > 0)    path += "&companyId=" + QString::number(companyId);

    QJsonObject resp = syncGet(path);
    if (!HttpManager::isSuccess(resp)) return 0;
    return HttpManager::dataObject(resp).value("total").toInt();
}

QMap<QString, QVariant> AdminDbManager::getAnnouncementById(int announcementId)
{
    QJsonObject resp = syncGet(QString("/api/admin/announcements/%1").arg(announcementId));
    if (!HttpManager::isSuccess(resp)) return {};

    QJsonObject obj = HttpManager::dataObject(resp);
    QStringList fields = {"id", "company_id", "company_name", "title", "content",
                          "images", "status", "created_at"};
    return rowToMap(obj, fields);
}

bool AdminDbManager::addAnnouncement(const QMap<QString, QVariant> &announcementData)
{
    QJsonObject body;
    body["company_id"] = announcementData.value("company_id").toInt();
    body["title"]      = announcementData.value("title").toString();
    body["content"]    = announcementData.value("content").toString();
    body["images"]     = announcementData.value("images").toString();
    body["status"]     = announcementData.value("status").toString();

    QJsonObject resp = syncPost("/api/admin/announcements", body);
    return HttpManager::isSuccess(resp);
}

bool AdminDbManager::updateAnnouncementStatus(int announcementId, const QString &status)
{
    QJsonObject body;
    body["status"] = status;

    QJsonObject resp = syncPut(QString("/api/admin/announcements/%1/status").arg(announcementId), body);
    return HttpManager::isSuccess(resp);
}

bool AdminDbManager::updateAnnouncement(int announcementId, const QMap<QString, QVariant> &data)
{
    QJsonObject body;
    if (data.contains("title"))   body["title"]   = data.value("title").toString();
    if (data.contains("content")) body["content"] = data.value("content").toString();
    if (data.contains("status"))  body["status"]  = data.value("status").toString();
    if (data.contains("images"))  body["images"]  = data.value("images").toString();

    QJsonObject resp = syncPut(QString("/api/admin/announcements/%1").arg(announcementId), body);
    return HttpManager::isSuccess(resp);
}

bool AdminDbManager::deleteAnnouncement(int announcementId)
{
    QJsonObject resp = syncDelete(QString("/api/admin/announcements/%1").arg(announcementId));
    return HttpManager::isSuccess(resp);
}

QList<QMap<QString, QVariant>> AdminDbManager::getAllCompanies()
{
    QJsonObject resp = syncGet("/api/admin/all-companies");
    if (!HttpManager::isSuccess(resp)) return {};

    QJsonArray arr = resp.value("data").toArray();
    QStringList fields = {"id", "name"};
    return rowsToList(arr, fields);
}

// ---------------------------------------------------------------------------
// Statistics
// ---------------------------------------------------------------------------
QMap<QString, int> AdminDbManager::getStatistics()
{
    QJsonObject resp = syncGet("/api/admin/statistics");
    if (!HttpManager::isSuccess(resp)) return {};

    QJsonObject data = HttpManager::dataObject(resp);
    QMap<QString, int> stats;
    stats["companyCount"]      = data.value("companyCount").toInt();
    stats["stockCount"]         = data.value("stockCount").toInt();
    stats["userCount"]          = data.value("userCount").toInt();
    stats["announcementCount"]  = data.value("announcementCount").toInt();
    return stats;
}

QJsonObject AdminDbManager::getDashboard()
{
    QJsonObject resp = syncGet("/api/admin/dashboard");
    if (!HttpManager::isSuccess(resp)) return {};
    return HttpManager::dataObject(resp);
}
