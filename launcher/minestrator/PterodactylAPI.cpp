// SPDX-License-Identifier: GPL-3.0-only
#include "PterodactylAPI.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QLoggingCategory>
#include <QNetworkReply>
#include <QUrl>

Q_LOGGING_CATEGORY(logPterodactyl, "velix.pterodactyl", QtWarningMsg)

PterodactylAPI::PterodactylAPI(const QString& panelUrl, const QString& apiKey, const QString& serverId, QObject* parent)
    : QObject(parent)
    , m_panelUrl(panelUrl.trimmed())
    , m_apiKey(apiKey.trimmed())
    , m_serverId(serverId.trimmed())
    , m_network(new QNetworkAccessManager(this))
    , m_pollTimer(new QTimer(this))
{
    while (m_panelUrl.endsWith('/')) {
        m_panelUrl.chop(1);
    }
    m_network->setTransferTimeout(10000);
    connect(m_pollTimer, &QTimer::timeout, this, &PterodactylAPI::checkServerStatus);
}

PterodactylAPI::~PterodactylAPI()
{
    stopStatusPolling();
}

bool PterodactylAPI::hasCredentials() const
{
    return !m_panelUrl.isEmpty() && !m_apiKey.isEmpty() && !m_serverId.isEmpty();
}

QNetworkRequest PterodactylAPI::makeRequest(const QString& path) const
{
    QNetworkRequest request;
    request.setUrl(QUrl(QString("%1%2").arg(m_panelUrl, path)));
    request.setRawHeader("Authorization", QByteArray("Bearer ") + m_apiKey.toUtf8());
    request.setRawHeader("Content-Type", "application/json");
    request.setRawHeader("Accept", "application/json");
    return request;
}

void PterodactylAPI::startServer()
{
    if (!hasCredentials()) {
        qCWarning(logPterodactyl) << "startServer: missing panel URL, API key, or server ID";
        emit startServerFinished(false, tr("Р’РІРµРґС–С‚СЊ URL РїР°РЅРµР»С–, API-РєР»СЋС‡ С‚Р° ID СЃРµСЂРІРµСЂР°."));
        return;
    }

    if (m_startInProgress)
        return;
    m_startInProgress = true;

    const QString path = QString("/api/client/servers/%1/power").arg(m_serverId);
    QNetworkRequest request = makeRequest(path);
    const QByteArray body = R"({"signal":"start"})";

    qCWarning(logPterodactyl) << "startServer: sending POST" << request.url().toString();
    QNetworkReply* reply = m_network->post(request, body);
    reply->setParent(this);

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        m_startInProgress = false;

        const int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QByteArray responseBody = reply->readAll();
        qCWarning(logPterodactyl) << "startServer: HTTP" << statusCode << "error:" << reply->error() << "body:" << responseBody;

        if (statusCode == 200 || statusCode == 204) {
            emit startServerFinished(true, QString());
        } else {
            emit startServerFinished(false, tr("HTTP %1: %2").arg(statusCode).arg(reply->errorString()));
        }
    });
}

void PterodactylAPI::checkServerStatus()
{
    if (!hasCredentials() || m_statusInProgress)
        return;
    m_statusInProgress = true;

    const QString path = QString("/api/client/servers/%1/resources").arg(m_serverId);
    QNetworkReply* reply = m_network->get(makeRequest(path));
    reply->setParent(this);

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        m_statusInProgress = false;

        const int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QByteArray responseBody = reply->readAll();
        if (statusCode != 200) {
            emit serverStatusChecked(ServerState::Error, tr("HTTP %1").arg(statusCode));
            return;
        }

        const QJsonObject root = QJsonDocument::fromJson(responseBody).object();
        const QString stateStr = root.value("attributes").toObject().value("current_state").toString().toLower();
        if (stateStr == "running") {
            emit serverStatusChecked(ServerState::Online, QString());
        } else if (stateStr == "starting") {
            emit serverStatusChecked(ServerState::Starting, QString());
        } else if (stateStr == "offline" || stateStr == "stopping") {
            emit serverStatusChecked(ServerState::Offline, QString());
        } else {
            emit serverStatusChecked(ServerState::Unknown, QString());
        }
    });
}

void PterodactylAPI::startStatusPolling(int intervalMs)
{
    if (!m_pollTimer->isActive()) {
        m_pollTimer->start(intervalMs);
    }
    checkServerStatus();
}

void PterodactylAPI::stopStatusPolling()
{
    if (m_pollTimer->isActive()) {
        m_pollTimer->stop();
    }
}
