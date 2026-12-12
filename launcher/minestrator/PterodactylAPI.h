// SPDX-License-Identifier: GPL-3.0-only
#pragma once

#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QObject>
#include <QString>
#include <QTimer>

/**
 * PterodactylAPI - asynchronous client for Pterodactyl Client API.
 *
 * Endpoints:
 *   - Start server:  POST {panelUrl}/api/client/servers/{id}/power  Body: {"signal":"start"}
 *   - Server status: GET  {panelUrl}/api/client/servers/{id}/resources
 */
class PterodactylAPI : public QObject {
    Q_OBJECT

   public:
    enum class ServerState {
        Unknown,
        Online,
        Offline,
        Starting,
        Error,
    };
    Q_ENUM(ServerState)

    explicit PterodactylAPI(const QString& panelUrl, const QString& apiKey, const QString& serverId, QObject* parent = nullptr);
    ~PterodactylAPI() override;

    void startServer();
    void checkServerStatus();
    void startStatusPolling(int intervalMs = 5000);
    void stopStatusPolling();
    bool hasCredentials() const;

   signals:
    void startServerFinished(bool success, const QString& errorMessage);
    void serverStatusChecked(PterodactylAPI::ServerState state, const QString& errorMessage);

   private:
    QString m_panelUrl;
    QString m_apiKey;
    QString m_serverId;
    QNetworkAccessManager* m_network;
    QTimer* m_pollTimer;
    bool m_startInProgress = false;
    bool m_statusInProgress = false;

    QNetworkRequest makeRequest(const QString& path) const;
};
