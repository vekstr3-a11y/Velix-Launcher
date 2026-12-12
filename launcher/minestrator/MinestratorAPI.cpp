// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Velix Launcher - Minecraft Launcher
 *  Copyright (C) 2025 Velix Launcher Contributors
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "MinestratorAPI.h"

#include <QJsonArray>
#include <QLoggingCategory>
#include <QNetworkReply>
#include <QTimer>

Q_LOGGING_CATEGORY(logMinestrator, "velix.minestrator", QtWarningMsg)

MineStratorAPI::MineStratorAPI(const QString& apiKey, const QString& serverId, QObject* parent)
    : QObject(parent)
    , m_apiKey(apiKey)
    , m_serverId(serverId)
    , m_network(new QNetworkAccessManager(this))
    , m_pollTimer(new QTimer(this))
{
    m_network->setTransferTimeout(10000);  // 10 СЃРµРєСѓРЅРґ timeout

    connect(m_pollTimer, &QTimer::timeout, this, &MineStratorAPI::checkServerStatus);
}

MineStratorAPI::~MineStratorAPI()
{
    stopStatusPolling();
}

bool MineStratorAPI::hasCredentials() const
{
    return !m_apiKey.isEmpty() && !m_serverId.isEmpty();
}

QNetworkRequest MineStratorAPI::makeRequest(const QString& path) const
{
    QNetworkRequest request;
    request.setUrl(QUrl(QString("%1%2").arg(QString::fromLatin1(API_BASE), path)));

    // РђРІС‚РѕСЂРёР·Р°С†С–СЏ: Bearer С‚РѕРєРµРЅ (РѕС„С–С†С–Р№РЅРёР№ РјРµС‚РѕРґ MineStrator API)
    // API-РєР»СЋС‡ РќР†РљРћР›Р РЅРµ Р»РѕРіСѓС”С‚СЊСЃСЏ
    request.setRawHeader("Authorization", QByteArray("Bearer ") + m_apiKey.toUtf8());
    request.setRawHeader("Content-Type", "application/json");
    request.setRawHeader("Accept", "application/json");

    return request;
}

void MineStratorAPI::startServer()
{
    if (!hasCredentials()) {
        qCWarning(logMinestrator) << "startServer: РЅРµРјР°С” РѕР±Р»С–РєРѕРІРёС… РґР°РЅРёС… (API-РєР»СЋС‡ Р°Р±Рѕ ID СЃРµСЂРІРµСЂР° РїРѕСЂРѕР¶РЅС–)";
        emit startServerFinished(false, tr("Р’РІРµРґС–С‚СЊ API-РєР»СЋС‡ С‚Р° ID СЃРµСЂРІРµСЂР° РІ РЅР°Р»Р°С€С‚СѓРІР°РЅРЅСЏС…."));
        return;
    }

    // Р—Р°С…РёСЃС‚ РІС–Рґ РїРѕРґРІС–Р№РЅРѕРіРѕ РЅР°С‚РёСЃРєР°РЅРЅСЏ
    if (m_startInProgress) {
        qCDebug(logMinestrator) << "startServer: Р·Р°РїРёС‚ РІР¶Рµ РІРёРєРѕРЅСѓС”С‚СЊСЃСЏ, С–РіРЅРѕСЂСѓС”РјРѕ";
        return;
    }
    m_startInProgress = true;

    // РћС„С–С†С–Р№РЅРёР№ endpoint MineStrator: PUT /server/{id}/poweraction
    // Body: {"poweraction": "start"}
    // Р”Р¶РµСЂРµР»Рѕ: РѕС„С–С†С–Р№РЅР° РґРѕРєСѓРјРµРЅС‚Р°С†С–СЏ mine.sttr.io
    const QString path = QString("/server/%1/poweraction").arg(m_serverId);
    QNetworkRequest request = makeRequest(path);

    const QByteArray body = R"({"poweraction":"start"})";
    qCWarning(logMinestrator) << "startServer: sending PUT" << request.url().toString();

    QNetworkReply* reply = m_network->put(request, body);
    reply->setParent(this);

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        m_startInProgress = false;

        const int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QNetworkReply::NetworkError error = reply->error();

        const QByteArray responseBody = reply->readAll();
        qCWarning(logMinestrator) << "startServer: HTTP" << statusCode << "error:" << error << "body:" << responseBody;
        // HTTP 200 Р°Р±Рѕ 204 вЂ” СѓСЃРїС–С… РґР»СЏ MineStrator poweraction
        if (statusCode == 200 || statusCode == 204) {
            qCDebug(logMinestrator) << "startServer: РєРѕРјР°РЅРґР° Р·Р°РїСѓСЃРєСѓ РЅР°РґС–СЃР»Р°РЅР° СѓСЃРїС–С€РЅРѕ";
            emit startServerFinished(true, QString());
            return;
        }

        QString errorDetail;
        if (!responseBody.isEmpty()) {
            const QJsonDocument errDoc = QJsonDocument::fromJson(responseBody);
            if (!errDoc.isNull() && errDoc.isObject()) {
                const QJsonObject errObj = errDoc.object();
                if (errObj.contains("message")) {
                    errorDetail = errObj.value("message").toString();
                } else if (errObj.contains("error")) {
                    errorDetail = errObj.value("error").toString();
                } else if (errObj.contains("api")) {
                    const QJsonObject apiObj = errObj.value("api").toObject();
                    if (apiObj.contains("message")) {
                        errorDetail = apiObj.value("message").toString();
                    }
                }
            }
        }

        if (error != QNetworkReply::NoError && statusCode == 0) {
            qCWarning(logMinestrator) << "startServer: РјРµСЂРµР¶РµРІР° РїРѕРјРёР»РєР°:" << error;
            emit startServerFinished(false,
                tr("РџРѕРјРёР»РєР° Р·'С”РґРЅР°РЅРЅСЏ Р· РјРµСЂРµР¶РµСЋ (РєРѕРґ %1). РџРµСЂРµРІС–СЂС‚Рµ С–РЅС‚РµСЂРЅРµС‚.").arg(error));
            return;
        }

        if (statusCode == 401) {
            emit startServerFinished(false, tr("HTTP 401 Unauthorized: РќРµРІС–СЂРЅРёР№ API-РєР»СЋС‡ Р°Р±Рѕ РєР»СЋС‡ Р·Р°Р±Р»РѕРєРѕРІР°РЅРѕ."));
        } else if (statusCode == 403) {
            emit startServerFinished(false, tr("HTTP 403 Forbidden: РЈ РєР»СЋС‡Р° РЅРµРјР°С” РґРѕР·РІРѕР»Сѓ poweraction_start. %1").arg(errorDetail));
        } else if (statusCode == 404) {
            emit startServerFinished(false, tr("HTTP 404 Not Found: РЎРµСЂРІРµСЂ '%1' РЅРµ Р·РЅР°Р№РґРµРЅРѕ РІ MineStrator. %2").arg(m_serverId, errorDetail));
        } else if (statusCode == 400 || statusCode == 422) {
            emit startServerFinished(false, tr("HTTP %1: %2").arg(QString::number(statusCode), errorDetail.isEmpty() ? tr("РЎРµСЂРІРµСЂ СѓР¶Рµ Р·Р°РїСѓСЃРєР°С”С‚СЊСЃСЏ Р°Р±Рѕ РЅРµРїСЂР°РІРёР»СЊРЅРёР№ Р·Р°РїРёС‚.") : errorDetail));
        } else {
            emit startServerFinished(false, tr("HTTP %1: %2").arg(QString::number(statusCode), errorDetail.isEmpty() ? tr("РџРѕРјРёР»РєР° MineStrator API") : errorDetail));
        }
    });
}

void MineStratorAPI::checkServerStatus()
{
    if (!hasCredentials()) {
        emit serverStatusChecked(ServerState::Error, tr("Р’РІРµРґС–С‚СЊ API-РєР»СЋС‡ С‚Р° ID СЃРµСЂРІРµСЂР° РІ РЅР°Р»Р°С€С‚СѓРІР°РЅРЅСЏС…."));
        return;
    }

    // Р—Р°С…РёСЃС‚ РІС–Рґ РїР°СЂР°Р»РµР»СЊРЅРёС… Р·Р°РїРёС‚С–РІ СЃС‚Р°С‚СѓСЃСѓ
    if (m_statusInProgress) {
        return;
    }
    m_statusInProgress = true;

    // РћС„С–С†С–Р№РЅРёР№ endpoint MineStrator: GET /server/{id}/live
    // Р’С–РґРїРѕРІС–РґСЊ: JSON Р· РїРѕР»РµРј data.state ("online", "offline", С‚РѕС‰Рѕ)
    const QString path = QString("/server/%1/live").arg(m_serverId);
    QNetworkRequest request = makeRequest(path);

    QNetworkReply* reply = m_network->get(request);
    reply->setParent(this);

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        m_statusInProgress = false;

        const int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QNetworkReply::NetworkError error = reply->error();

        if (error != QNetworkReply::NoError) {
            qCWarning(logMinestrator) << "checkServerStatus: РјРµСЂРµР¶РµРІР° РїРѕРјРёР»РєР°:" << error;
            emit serverStatusChecked(ServerState::Error, tr("РџРѕРјРёР»РєР° Р·'С”РґРЅР°РЅРЅСЏ Р· MineStrator API."));
            return;
        }

        if (statusCode == 401 || statusCode == 403) {
            emit serverStatusChecked(ServerState::Error, tr("РќРµРІС–СЂРЅРёР№ API-РєР»СЋС‡ Р°Р±Рѕ РЅРµРґРѕСЃС‚Р°С‚РЅСЊРѕ РїСЂР°РІ."));
            return;
        }

        if (statusCode == 404) {
            emit serverStatusChecked(ServerState::Error, tr("РЎРµСЂРІРµСЂ С–Р· С‚Р°РєРёРј ID РЅРµ Р·РЅР°Р№РґРµРЅРёР№."));
            return;
        }

        const QByteArray responseData = reply->readAll();
        const QJsonDocument doc = QJsonDocument::fromJson(responseData);

        if (doc.isNull() || !doc.isObject()) {
            qCWarning(logMinestrator) << "checkServerStatus: РЅРµРІР°Р»С–РґРЅР° JSON РІС–РґРїРѕРІС–РґСЊ";
            emit serverStatusChecked(ServerState::Error, tr("РќРµРІР°Р»С–РґРЅР° РІС–РґРїРѕРІС–РґСЊ РІС–Рґ MineStrator API."));
            return;
        }

        // РћС„С–С†С–Р№РЅР° СЃС‚СЂСѓРєС‚СѓСЂР° РІС–РґРїРѕРІС–РґС– MineStrator /server/{id}/live Р°Р±Рѕ /server/{id}/live/light:
        // { "data": { "state": "running" | "online" | "offline" ... } }
        // Р°Р±Рѕ { "data": { "server": { "state": "running" ... } } }
        const QJsonObject root = doc.object();
        const QJsonObject data = root.value("data").toObject();
        QString state;
        if (data.contains("server")) {
            state = data.value("server").toObject().value("state").toString().toLower();
        } else {
            state = data.value("state").toString().toLower();
        }

        qCDebug(logMinestrator) << "checkServerStatus: СЃС‚Р°РЅ СЃРµСЂРІРµСЂР°:" << state;

        ServerState serverState = ServerState::Unknown;
        if (state == "online" || state == "running") {
            serverState = ServerState::Online;
        } else if (state == "offline" || state == "stopped") {
            serverState = ServerState::Offline;
        } else if (state == "starting" || state == "launching" || state == "booting") {
            serverState = ServerState::Starting;
        } else {
            serverState = ServerState::Unknown;
        }

        emit serverStatusChecked(serverState, QString());
    });
}

void MineStratorAPI::startStatusPolling(int intervalMs)
{
    if (m_pollTimer->isActive())
        m_pollTimer->stop();
    m_pollTimer->start(intervalMs);
    // Р’РёРєРѕРЅСѓС”РјРѕ РїРµСЂС€Сѓ РїРµСЂРµРІС–СЂРєСѓ РѕРґСЂР°Р·Сѓ
    checkServerStatus();
}

void MineStratorAPI::stopStatusPolling()
{
    if (m_pollTimer->isActive())
        m_pollTimer->stop();
}

// static
QString MineStratorAPI::stateToString(ServerState state)
{
    switch (state) {
        case ServerState::Online:   return tr("РЎРµСЂРІРµСЂ РѕРЅР»Р°Р№РЅ");
        case ServerState::Offline:  return tr("РЎРµСЂРІРµСЂ РѕС„Р»Р°Р№РЅ");
        case ServerState::Starting: return tr("РЎРµСЂРІРµСЂ Р·Р°РїСѓСЃРєР°С”С‚СЊСЃСЏ...");
        case ServerState::Error:    return tr("РџРѕРјРёР»РєР° РїРµСЂРµРІС–СЂРєРё СЃС‚Р°С‚СѓСЃСѓ");
        case ServerState::Unknown:  return tr("РЎС‚Р°С‚СѓСЃ РЅРµРІС–РґРѕРјРёР№");
        default:                    return tr("РЎС‚Р°С‚СѓСЃ РЅРµРІС–РґРѕРјРёР№");
    }
}
