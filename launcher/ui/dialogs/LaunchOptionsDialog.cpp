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

#include "LaunchOptionsDialog.h"

#include <QComboBox>
#include <QFrame>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QPushButton>
#include <QRegularExpression>
#include <QStackedWidget>
#include <QStyle>
#include <QVBoxLayout>

#include "Application.h"
#include "settings/SettingsObject.h"

namespace {

QString getLangCode()
{
    QString lang;
    if (APPLICATION && APPLICATION->settings()) {
        lang = APPLICATION->settings()->get("Language").toString().trimmed().toLower();
    }
    if (lang.isEmpty()) {
        lang = QLocale::system().name().toLower();
    }
    if (lang.contains('_')) {
        lang = lang.section('_', 0, 0);
    }
    return lang;
}

QLabel* makeLabel(const QString& text, const QString& objectName, QWidget* parent)
{
    auto* label = new QLabel(text, parent);
    label->setObjectName(objectName);
    label->setWordWrap(true);
    return label;
}

QPushButton* makeModeButton(const QString& objectName, const QString& title, const QString& description, QWidget* parent)
{
    auto* button = new QPushButton(parent);
    button->setObjectName(objectName);
    button->setMinimumHeight(76);
    button->setCursor(Qt::PointingHandCursor);

    auto* layout = new QVBoxLayout(button);
    layout->setContentsMargins(14, 10, 14, 10);
    layout->setSpacing(4);

    auto* titleLabel = new QLabel(title, button);
    titleLabel->setObjectName("modeTitle");
    titleLabel->setStyleSheet("font-weight: bold; font-size: 14px; background: transparent;");

    auto* descLabel = new QLabel(description, button);
    descLabel->setObjectName("modeDesc");
    descLabel->setWordWrap(true);
    descLabel->setStyleSheet("font-size: 12px; opacity: 0.8; background: transparent;");

    layout->addWidget(titleLabel);
    layout->addWidget(descLabel);

    return button;
}

QWidget* makePage(QWidget* parent)
{
    auto* page = new QWidget(parent);
    page->setObjectName("launchPage");
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 22, 24, 22);
    layout->setSpacing(12);
    return page;
}

}  // namespace

QString LaunchOptionsDialog::trLoc(const QString& key)
{
    const QString lang = getLangCode();

    if (key == "dialog_title") {
        if (lang == "uk") return QString::fromUtf8("Р—Р°РїСѓСЃРє Minecraft вЂ” Velix");
        if (lang == "ru") return QString::fromUtf8("Р—Р°РїСѓСЃРє Minecraft вЂ” Velix");
        if (lang == "de") return QString::fromUtf8("Minecraft starten вЂ” Velix");
        if (lang == "pl") return QString::fromUtf8("Uruchom Minecraft вЂ” Velix");
        return QStringLiteral("Launch Minecraft вЂ” Velix");
    }
    if (key == "eyebrow_velix") {
        return QStringLiteral("VELIX LAUNCHER");
    }
    if (key == "choose_title") {
        if (lang == "uk") return QString::fromUtf8("РћР±РµСЂС–С‚СЊ СЃРїРѕСЃС–Р± Р·Р°РїСѓСЃРєСѓ");
        if (lang == "ru") return QString::fromUtf8("Р’С‹Р±РµСЂРёС‚Рµ СЃРїРѕСЃРѕР± Р·Р°РїСѓСЃРєР°");
        if (lang == "de") return QString::fromUtf8("Startmethode wГ¤hlen");
        if (lang == "pl") return QString::fromUtf8("Wybierz metodД™ uruchomienia");
        return QStringLiteral("Choose Launch Method");
    }
    if (key == "choose_sub") {
        if (lang == "uk") return QString::fromUtf8("Р’Рё Р·Р°РїСѓСЃРєР°С”С‚Рµ РІРёР±СЂР°РЅРёР№ РїСЂРѕС„С–Р»СЊ. Р—РјС–РЅСЋС”С‚СЊСЃСЏ Р»РёС€Рµ СЃРїРѕСЃС–Р± РїС–РґРєР»СЋС‡РµРЅРЅСЏ.");
        if (lang == "ru") return QString::fromUtf8("Р’С‹ Р·Р°РїСѓСЃРєР°РµС‚Рµ РІС‹Р±СЂР°РЅРЅС‹Р№ РїСЂРѕС„РёР»СЊ. РњРµРЅСЏРµС‚СЃСЏ С‚РѕР»СЊРєРѕ СЃРїРѕСЃРѕР± РїРѕРґРєР»СЋС‡РµРЅРёСЏ.");
        if (lang == "de") return QString::fromUtf8("Sie starten das ausgewГ¤hlte Profil. Nur die Verbindung Г¤ndert sich.");
        if (lang == "pl") return QString::fromUtf8("Uruchamiasz wybrany profil. Zmienia siД™ tylko metoda poЕ‚Д…czenia.");
        return QStringLiteral("You are launching the selected profile. Only the connection mode changes.");
    }
    if (key == "mode_minestrator_title") {
        if (lang == "uk") return QString::fromUtf8("Р—РђРџРЈРЎРљ РЎР’РћР“Рћ РЎР•Р Р’Р•Р Рђ");
        if (lang == "ru") return QString::fromUtf8("Р—РђРџРЈРЎРљ РЎР’РћР•Р“Рћ РЎР•Р Р’Р•Р Рђ");
        if (lang == "de") return QString::fromUtf8("EIGENEN SERVER STARTEN");
        if (lang == "pl") return QString::fromUtf8("URUCHOM WЕЃASNY SERWER");
        return QStringLiteral("START OWN SERVER");
    }
    if (key == "mode_minestrator_desc") {
        if (lang == "uk") return QString::fromUtf8("Р—Р°РїСѓСЃС‚РёС‚Рё СЃРµСЂРІРµСЂ MineStrator С‚Р° Minecraft РѕРґРЅРѕС‡Р°СЃРЅРѕ вЂ” СЃРµСЂРІРµСЂ Р±СѓРґРµ РіРѕС‚РѕРІРёР№ РґРѕ РїС–РґРєР»СЋС‡РµРЅРЅСЏ.");
        if (lang == "ru") return QString::fromUtf8("Р—Р°РїСѓСЃС‚РёС‚СЊ СЃРµСЂРІРµСЂ MineStrator Рё Minecraft РѕРґРЅРѕРІСЂРµРјРµРЅРЅРѕ вЂ” СЃРµСЂРІРµСЂ Р±СѓРґРµС‚ РіРѕС‚РѕРІ Рє РїРѕРґРєР»СЋС‡РµРЅРёСЋ.");
        if (lang == "de") return QString::fromUtf8("MineStrator-Server und Minecraft gleichzeitig starten.");
        if (lang == "pl") return QString::fromUtf8("Uruchom serwer MineStrator i Minecraft jednoczeЕ›nie.");
        return QStringLiteral("Start MineStrator server and Minecraft simultaneously вЂ” ready when loaded.");
    }
    if (key == "mode_minecraft_title") {
        if (lang == "uk") return QString::fromUtf8("Р—РђРџРЈРЎРўРРўР MINECRAFT");
        if (lang == "ru") return QString::fromUtf8("Р—РђРџРЈРЎРўРРўР¬ MINECRAFT");
        if (lang == "de") return QString::fromUtf8("MINECRAFT STARTEN");
        if (lang == "pl") return QString::fromUtf8("URUCHOM MINECRAFT");
        return QStringLiteral("LAUNCH MINECRAFT");
    }
    if (key == "mode_minecraft_desc") {
        if (lang == "uk") return QString::fromUtf8("Р—РІРёС‡Р°Р№РЅРёР№ Р·Р°РїСѓСЃРє Р±РµР· Р°РІС‚РѕРјР°С‚РёС‡РЅРѕРіРѕ РїС–РґРєР»СЋС‡РµРЅРЅСЏ РґРѕ СЃРµСЂРІРµСЂР°.");
        if (lang == "ru") return QString::fromUtf8("РћР±С‹С‡РЅС‹Р№ Р·Р°РїСѓСЃРє Р±РµР· Р°РІС‚РѕРјР°С‚РёС‡РµСЃРєРѕРіРѕ РїРѕРґРєР»СЋС‡РµРЅРёСЏ Рє СЃРµСЂРІРµСЂСѓ.");
        if (lang == "de") return QString::fromUtf8("Standardstart ohne automatisches Verbinden.");
        if (lang == "pl") return QString::fromUtf8("ZwykЕ‚e uruchomienie bez automatycznego Е‚Д…czenia.");
        return QStringLiteral("Standard launch without automatic server connection.");
    }
    if (key == "mode_server_title") {
        if (lang == "uk") return QString::fromUtf8("Р—РђР™РўР РќРђ РЎР•Р Р’Р•Р ");
        if (lang == "ru") return QString::fromUtf8("Р’РћР™РўР РќРђ РЎР•Р Р’Р•Р ");
        if (lang == "de") return QString::fromUtf8("SERVER BEITRETEN");
        if (lang == "pl") return QString::fromUtf8("DOЕЃД„CZ DO SERWERA");
        return QStringLiteral("JOIN SERVER");
    }
    if (key == "mode_server_desc") {
        if (lang == "uk") return QString::fromUtf8("Р’РєР°Р¶С–С‚СЊ Р±СѓРґСЊ-СЏРєРёР№ РґРѕРјРµРЅ Р°Р±Рѕ IP вЂ” Minecraft РїС–РґРєР»СЋС‡РёС‚СЊСЃСЏ РґРѕ РЅСЊРѕРіРѕ РїС–СЃР»СЏ Р·Р°РїСѓСЃРєСѓ.");
        if (lang == "ru") return QString::fromUtf8("РЈРєР°Р¶РёС‚Рµ Р»СЋР±РѕР№ РґРѕРјРµРЅ РёР»Рё IP вЂ” Minecraft РїРѕРґРєР»СЋС‡РёС‚СЃСЏ Рє РЅРµРјСѓ РїРѕСЃР»Рµ Р·Р°РїСѓСЃРєР°.");
        if (lang == "de") return QString::fromUtf8("Domain oder IP eingeben вЂ” Minecraft verbindet sich direkt.");
        if (lang == "pl") return QString::fromUtf8("Podaj domenД™ lub IP вЂ” Minecraft poЕ‚Д…czy siД™ bezpoЕ›rednio.");
        return QStringLiteral("Specify any domain or IP вЂ” Minecraft will connect automatically.");
    }
    if (key == "minestrator_notice") {
        if (lang == "uk") return QString::fromUtf8("Р›Р°СѓРЅС‡РµСЂ РЅР°РґС–С€Р»Рµ РєРѕРјР°РЅРґСѓ Р·Р°РїСѓСЃРєСѓ РІР°С€РѕРіРѕ СЃРµСЂРІРµСЂР° MineStrator С‚Р° РѕРґСЂР°Р·Сѓ Р·Р°РїСѓСЃС‚РёС‚СЊ Minecraft Сѓ РїР°СЂР°Р»РµР»СЊРЅРѕРјСѓ СЂРµР¶РёРјС–. РџРѕРєРё РіСЂР° Р·Р°РІР°РЅС‚Р°Р¶СѓС”С‚СЊСЃСЏ вЂ” СЃРµСЂРІРµСЂ Р·Р°РїСѓСЃРєР°С”С‚СЊСЃСЏ Сѓ С„РѕРЅС–.");
        if (lang == "ru") return QString::fromUtf8("Р›Р°СѓРЅС‡РµСЂ РѕС‚РїСЂР°РІРёС‚ РєРѕРјР°РЅРґСѓ Р·Р°РїСѓСЃРєР° РІР°С€РµРіРѕ СЃРµСЂРІРµСЂР° MineStrator Рё СЃСЂР°Р·Сѓ Р·Р°РїСѓСЃС‚РёС‚ Minecraft РїР°СЂР°Р»Р»РµР»СЊРЅРѕ. РџРѕРєР° РёРіСЂР° Р·Р°РіСЂСѓР¶Р°РµС‚СЃСЏ вЂ” СЃРµСЂРІРµСЂ Р·Р°РїСѓСЃРєР°РµС‚СЃСЏ РІ С„РѕРЅРµ.");
        if (lang == "de") return QString::fromUtf8("Der Launcher startet Ihren MineStrator-Server und Г¶ffnet Minecraft sofort parallel im Hintergrund.");
        if (lang == "pl") return QString::fromUtf8("Launcher wyЕ›le polecenie uruchomienia serwera MineStrator i od razu odpali Minecraft.");
        return QStringLiteral("The launcher triggers your MineStrator server power action and starts Minecraft simultaneously. The server boots in the background while Minecraft loads.");
    }
    if (key == "server_address_label") {
        if (lang == "uk") return QString::fromUtf8("IP / Р°РґСЂРµСЃР° СЃРµСЂРІРµСЂР°");
        if (lang == "ru") return QString::fromUtf8("IP / Р°РґСЂРµСЃ СЃРµСЂРІРµСЂР°");
        return QStringLiteral("Server IP / Address");
    }
    if (key == "minestrator_api_key_label") {
        if (lang == "uk") return QString::fromUtf8("MineStrator API-РєР»СЋС‡ (Compte в†’ ClГ©s API):");
        if (lang == "ru") return QString::fromUtf8("MineStrator API-РєР»СЋС‡ (Compte в†’ ClГ©s API):");
        return QStringLiteral("MineStrator API Key (Account в†’ API Keys):");
    }
    if (key == "minestrator_server_id_label") {
        if (lang == "uk") return QString::fromUtf8("MineStrator Server ID (РєРѕРґ СЃРµСЂРІРµСЂР° Р· РїР°РЅРµР»С–, РЅР°РїСЂ. FREEZ5JRP Р°Р±Рѕ С‡РёСЃР»Рѕ Р· URL):");
        if (lang == "ru") return QString::fromUtf8("MineStrator Server ID (РєРѕРґ СЃРµСЂРІРµСЂР° РёР· РїР°РЅРµР»Рё, РЅР°РїСЂ. FREEZ5JRP РёР»Рё С‡РёСЃР»Рѕ РёР· URL):");
        return QStringLiteral("MineStrator Server ID (server code, e.g. FREEZ5JRP or URL id):");
    }
    if (key == "back") {
        if (lang == "uk") return QString::fromUtf8("РќР°Р·Р°Рґ");
        if (lang == "ru") return QString::fromUtf8("РќР°Р·Р°Рґ");
        if (lang == "de") return QString::fromUtf8("ZurГјck");
        if (lang == "pl") return QString::fromUtf8("Wstecz");
        return QStringLiteral("Back");
    }
    if (key == "err_address") {
        if (lang == "uk") return QString::fromUtf8("Р’РІРµРґС–С‚СЊ РєРѕСЂРµРєС‚РЅСѓ Р°РґСЂРµСЃСѓ СЃРµСЂРІРµСЂР° Р±РµР· РїСЂРѕР±С–Р»С–РІ.");
        if (lang == "ru") return QString::fromUtf8("Р’РІРµРґРёС‚Рµ РєРѕСЂСЂРµРєС‚РЅС‹Р№ Р°РґСЂРµСЃ СЃРµСЂРІРµСЂР° Р±РµР· РїСЂРѕР±РµР»РѕРІ.");
        return QStringLiteral("Please enter a valid server address without spaces.");
    }
    if (key == "err_credentials") {
        if (lang == "uk") return QString::fromUtf8("Р”Р»СЏ Р°РІС‚РѕР·Р°РїСѓСЃРєСѓ СЃРµСЂРІРµСЂР° РІРІРµРґС–С‚СЊ РІР°С€ MineStrator API-РєР»СЋС‡ С‚Р° Server ID.");
        if (lang == "ru") return QString::fromUtf8("Р”Р»СЏ Р°РІС‚РѕР·Р°РїСѓСЃРєР° СЃРµСЂРІРµСЂР° РІРІРµРґРёС‚Рµ РІР°С€ MineStrator API-РєР»СЋС‡ Рё Server ID.");
        return QStringLiteral("Please enter your MineStrator API Key and Server ID to trigger server start.");
    }
    if (key == "show") {
        if (lang == "uk") return QString::fromUtf8("РџРѕРєР°Р·Р°С‚Рё");
        if (lang == "ru") return QString::fromUtf8("РџРѕРєР°Р·Р°С‚СЊ");
        return QStringLiteral("Show");
    }
    if (key == "hide") {
        if (lang == "uk") return QString::fromUtf8("РџСЂРёС…РѕРІР°С‚Рё");
        if (lang == "ru") return QString::fromUtf8("РЎРєСЂС‹С‚СЊ");
        return QStringLiteral("Hide");
    }

    return key;
}

LaunchOptionsDialog::LaunchOptionsDialog(const QString& minestratorAddress,
                                         const QString& serverAddress,
                                         QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(trLoc("dialog_title"));
    setModal(true);
    setMinimumWidth(540);
    setWindowFlag(Qt::WindowContextHelpButtonHint, false);

    // РђРґР°РїС‚РёРІРЅРёР№ СЃС‚РёР»СЊ вЂ” РІРёРєРѕСЂРёСЃС‚РѕРІСѓС” РєРѕР»СЊРѕСЂРё Р°РєС‚РёРІРЅРѕС— С‚РµРјРё (СЃРІС–С‚Р»РѕС—/С‚РµРјРЅРѕС—/Catppuccin С‚РѕС‰Рѕ)
    setStyleSheet(R"(
        QWidget#launchPage {
            background: transparent;
        }
        QLabel#eyebrow {
            color: #4caf50;
            font-size: 11px;
            font-weight: bold;
            letter-spacing: 1px;
        }
        QLabel#title {
            font-size: 20px;
            font-weight: bold;
        }
        QLabel#subtitle {
            font-size: 13px;
        }
        QLabel#notice {
            border: 1px solid rgba(76, 175, 80, 0.45);
            border-radius: 6px;
            padding: 10px;
            background: rgba(76, 175, 80, 0.12);
            font-size: 13px;
        }
        QLabel#status {
            border: 1px solid rgba(76, 175, 80, 0.45);
            border-radius: 6px;
            padding: 8px;
            background: rgba(76, 175, 80, 0.15);
            font-size: 13px;
        }
        QLabel#statusError {
            border: 1px solid rgba(244, 67, 54, 0.5);
            border-radius: 6px;
            padding: 8px;
            background: rgba(244, 67, 54, 0.15);
            color: #f44336;
            font-size: 13px;
        }
        QLabel#error {
            color: #f44336;
            font-size: 12px;
            font-weight: bold;
        }
        QPushButton#modeButton {
            border: 1px solid palette(mid);
            border-radius: 8px;
            text-align: left;
        }
        QPushButton#modeButton:hover {
            border: 1px solid #4caf50;
            background: rgba(76, 175, 80, 0.15);
        }
        QPushButton#primaryAction {
            font-weight: bold;
            padding: 9px 18px;
            min-height: 28px;
        }
        QPushButton#secondaryAction {
            padding: 9px 18px;
            min-height: 28px;
        }
        QLineEdit {
            border-radius: 5px;
            padding: 7px 10px;
            font-size: 14px;
        }
    )");

    auto* outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(4, 4, 4, 4);
    m_pages = new QStackedWidget(this);
    outerLayout->addWidget(m_pages);

    // в”Ђв”Ђ РЎРўРћР Р†РќРљРђ 0: Р’РёР±С–СЂ СЂРµР¶РёРјСѓ в”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђ
    auto* chooser = makePage(this);
    auto* chooserLayout = qobject_cast<QVBoxLayout*>(chooser->layout());
    chooserLayout->addWidget(makeLabel(trLoc("eyebrow_velix"), "eyebrow", chooser));
    chooserLayout->addWidget(makeLabel(trLoc("choose_title"), "title", chooser));
    chooserLayout->addWidget(makeLabel(trLoc("choose_sub"), "subtitle", chooser));

    auto* minestratorMode = makeModeButton("modeButton",
        trLoc("mode_minestrator_title"),
        trLoc("mode_minestrator_desc"),
        chooser);
    auto* minecraftMode = makeModeButton("modeButton",
        trLoc("mode_minecraft_title"),
        trLoc("mode_minecraft_desc"),
        chooser);
    auto* serverMode = makeModeButton("modeButton",
        trLoc("mode_server_title"),
        trLoc("mode_server_desc"),
        chooser);

    chooserLayout->addSpacing(6);
    chooserLayout->addWidget(minestratorMode);
    chooserLayout->addWidget(minecraftMode);
    chooserLayout->addWidget(serverMode);
    chooserLayout->addStretch();
    m_pages->addWidget(chooser);  // index 0

    // в”Ђв”Ђ РЎРўРћР Р†РќРљРђ 1: MineStrator (Р·Р°РїСѓСЃРє СЃРІРѕРіРѕ СЃРµСЂРІРµСЂР°) в”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђ
    auto* minestratorPage = makePage(this);
    auto* minestratorLayout = qobject_cast<QVBoxLayout*>(minestratorPage->layout());
    minestratorLayout->addWidget(makeLabel(QStringLiteral("MINESTRATOR API"), "eyebrow", minestratorPage));
    minestratorLayout->addWidget(makeLabel(trLoc("mode_minestrator_title"), "title", minestratorPage));
    minestratorLayout->addWidget(makeLabel(trLoc("minestrator_notice"), "notice", minestratorPage));

    // РџРѕР»Рµ Р°РґСЂРµСЃРё СЃРµСЂРІРµСЂР°
    minestratorLayout->addWidget(makeLabel(trLoc("server_address_label"), "subtitle", minestratorPage));
    m_minestratorAddress = new QLineEdit(minestratorAddress, minestratorPage);
    m_minestratorAddress->setPlaceholderText(QStringLiteral("example.minestrator.com"));
    minestratorLayout->addWidget(m_minestratorAddress);

    // РЎРµРєС†С–СЏ РЅР°Р»Р°С€С‚СѓРІР°РЅСЊ API (Server ID С‚Р° API Key)
    auto* apiGroup = new QGroupBox(QStringLiteral("MineStrator Credentials"), minestratorPage);
    auto* apiGroupLayout = new QVBoxLayout(apiGroup);
    apiGroupLayout->setContentsMargins(12, 12, 12, 12);
    apiGroupLayout->setSpacing(8);

    // Hosting provider selector
    apiGroupLayout->addWidget(makeLabel(QStringLiteral("РҐРѕСЃС‚РёРЅРі / РџР°РЅРµР»СЊ:"), "subtitle", apiGroup));
    m_hostingProvider = new QComboBox(apiGroup);
    m_hostingProvider->addItem(QStringLiteral("MineStrator"), QStringLiteral("minestrator"));
    m_hostingProvider->addItem(QStringLiteral("FalixNodes (Pterodactyl)"), QStringLiteral("pterodactyl"));
    QString savedProvider = QStringLiteral("minestrator");
    QString savedPanelUrl;
    if (APPLICATION && APPLICATION->settings()) {
        savedProvider = APPLICATION->settings()->get("HostingProvider").toString();
        savedPanelUrl = APPLICATION->settings()->get("PterodactylPanelUrl").toString();
    }
    if (savedProvider == QStringLiteral("pterodactyl")) {
        m_hostingProvider->setCurrentIndex(1);
    }
    apiGroupLayout->addWidget(m_hostingProvider);

    auto* panelUrlLabel = makeLabel(QStringLiteral("URL РїР°РЅРµР»С– (РґР»СЏ FalixNodes вЂ” https://panel.falixnodes.net):"), "subtitle", apiGroup);
    m_panelUrl = new QLineEdit(savedPanelUrl.isEmpty() ? QStringLiteral("https://panel.falixnodes.net") : savedPanelUrl, apiGroup);
    m_panelUrl->setPlaceholderText(QStringLiteral("https://panel.falixnodes.net"));
    apiGroupLayout->addWidget(panelUrlLabel);
    apiGroupLayout->addWidget(m_panelUrl);

    auto updatePanelVisibility = [this, panelUrlLabel](int idx) {
        const bool isPtero = (m_hostingProvider->itemData(idx).toString() == QStringLiteral("pterodactyl"));
        panelUrlLabel->setVisible(isPtero);
        m_panelUrl->setVisible(isPtero);
    };
    updatePanelVisibility(m_hostingProvider->currentIndex());
    connect(m_hostingProvider, QOverload<int>::of(&QComboBox::currentIndexChanged), this, updatePanelVisibility);

    // Server ID
    apiGroupLayout->addWidget(makeLabel(trLoc("minestrator_server_id_label"), "subtitle", apiGroup));
    QString savedServerId;
    QString savedApiKey;
    if (APPLICATION && APPLICATION->settings()) {
        savedServerId = APPLICATION->settings()->get("MinestratorServerId").toString();
        savedApiKey   = APPLICATION->settings()->get("MinestratorApiKey").toString();
    }
    m_minestratorServerId = new QLineEdit(savedServerId, apiGroup);
    m_minestratorServerId->setPlaceholderText(QStringLiteral("12345"));
    apiGroupLayout->addWidget(m_minestratorServerId);

    // API Key
    apiGroupLayout->addWidget(makeLabel(trLoc("minestrator_api_key_label"), "subtitle", apiGroup));
    auto* keyRow = new QHBoxLayout();
    m_minestratorApiKey = new QLineEdit(savedApiKey, apiGroup);
    m_minestratorApiKey->setEchoMode(QLineEdit::Password);
    m_minestratorApiKey->setPlaceholderText(QStringLiteral("вЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂўвЂў"));
    auto* toggleKeyBtn = new QPushButton(trLoc("show"), apiGroup);
    toggleKeyBtn->setFixedWidth(90);
    connect(toggleKeyBtn, &QPushButton::clicked, this, [this, toggleKeyBtn]() {
        if (m_minestratorApiKey->echoMode() == QLineEdit::Password) {
            m_minestratorApiKey->setEchoMode(QLineEdit::Normal);
            toggleKeyBtn->setText(trLoc("hide"));
        } else {
            m_minestratorApiKey->setEchoMode(QLineEdit::Password);
            toggleKeyBtn->setText(trLoc("show"));
        }
    });
    keyRow->addWidget(m_minestratorApiKey);
    keyRow->addWidget(toggleKeyBtn);
    apiGroupLayout->addLayout(keyRow);

    minestratorLayout->addWidget(apiGroup);

    // Р›РµР№Р±Р» СЃС‚Р°С‚СѓСЃСѓ СЃРµСЂРІРµСЂР° (СЏРєС‰Рѕ РїРѕС‚СЂС–Р±РЅРѕ)
    m_minestratorStatusLabel = makeLabel(QString(), "status", minestratorPage);
    m_minestratorStatusLabel->setVisible(false);
    minestratorLayout->addWidget(m_minestratorStatusLabel);

    auto* minestratorError = makeLabel(QString(), "error", minestratorPage);
    minestratorLayout->addWidget(minestratorError);
    minestratorLayout->addStretch();

    auto* minestratorButtons = new QHBoxLayout();
    auto* minestratorBack = new QPushButton(trLoc("back"), minestratorPage);
    minestratorBack->setObjectName("secondaryAction");
    auto* minestratorLaunch = new QPushButton(trLoc("mode_minestrator_title"), minestratorPage);
    minestratorLaunch->setObjectName("primaryAction");
    minestratorButtons->addWidget(minestratorBack);
    minestratorButtons->addWidget(minestratorLaunch);
    minestratorLayout->addLayout(minestratorButtons);
    m_pages->addWidget(minestratorPage);  // index 1

    // в”Ђв”Ђ РЎРўРћР Р†РќРљРђ 2: РўС–Р»СЊРєРё Minecraft в”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђ
    auto* minecraftPage = makePage(this);
    auto* minecraftLayout = qobject_cast<QVBoxLayout*>(minecraftPage->layout());
    minecraftLayout->addWidget(makeLabel(QStringLiteral("MINECRAFT"), "eyebrow", minecraftPage));
    minecraftLayout->addWidget(makeLabel(trLoc("mode_minecraft_title"), "title", minecraftPage));
    minecraftLayout->addWidget(makeLabel(trLoc("mode_minecraft_desc"), "subtitle", minecraftPage));
    minecraftLayout->addStretch();

    auto* minecraftButtons = new QHBoxLayout();
    auto* minecraftBack = new QPushButton(trLoc("back"), minecraftPage);
    minecraftBack->setObjectName("secondaryAction");
    auto* minecraftLaunch = new QPushButton(trLoc("mode_minecraft_title"), minecraftPage);
    minecraftLaunch->setObjectName("primaryAction");
    minecraftButtons->addWidget(minecraftBack);
    minecraftButtons->addWidget(minecraftLaunch);
    minecraftLayout->addLayout(minecraftButtons);
    m_pages->addWidget(minecraftPage);  // index 2

    // в”Ђв”Ђ РЎРўРћР Р†РќРљРђ 3: РџСЂСЏРјРёР№ РІС…С–Рґ РЅР° СЃРµСЂРІРµСЂ в”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђ
    auto* serverPage = makePage(this);
    auto* serverLayout = qobject_cast<QVBoxLayout*>(serverPage->layout());
    serverLayout->addWidget(makeLabel(QStringLiteral("DIRECT JOIN"), "eyebrow", serverPage));
    serverLayout->addWidget(makeLabel(trLoc("mode_server_title"), "title", serverPage));
    serverLayout->addWidget(makeLabel(trLoc("mode_server_desc"), "subtitle", serverPage));

    serverLayout->addWidget(makeLabel(trLoc("server_address_label"), "subtitle", serverPage));
    m_serverAddress = new QLineEdit(serverAddress, serverPage);
    m_serverAddress->setPlaceholderText(QStringLiteral("play.example.org:25565"));
    serverLayout->addWidget(m_serverAddress);

    auto* serverError = makeLabel(QString(), "error", serverPage);
    serverLayout->addWidget(serverError);
    serverLayout->addStretch();

    auto* serverButtons = new QHBoxLayout();
    auto* serverBack = new QPushButton(trLoc("back"), serverPage);
    serverBack->setObjectName("secondaryAction");
    auto* serverLaunch = new QPushButton(trLoc("mode_server_title"), serverPage);
    serverLaunch->setObjectName("primaryAction");
    serverButtons->addWidget(serverBack);
    serverButtons->addWidget(serverLaunch);
    serverLayout->addLayout(serverButtons);
    m_pages->addWidget(serverPage);  // index 3

    // в”Ђв”Ђ Р—РІ'СЏР·РєРё РЅР°РІС–РіР°С†С–С— в”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђв”Ђ
    connect(minestratorMode, &QPushButton::clicked, this, [this] { showPage(1); });
    connect(minecraftMode,   &QPushButton::clicked, this, [this] { showPage(2); });
    connect(serverMode,      &QPushButton::clicked, this, [this] { showPage(3); });

    connect(minestratorBack, &QPushButton::clicked, this, [this] { showPage(0); });
    connect(minecraftBack,   &QPushButton::clicked, this, [this] { showPage(0); });
    connect(serverBack,      &QPushButton::clicked, this, [this] { showPage(0); });

    // РљРЅРѕРїРєР° В«Р—РђРџРЈРЎРљ РЎР’РћР“Рћ РЎР•Р Р’Р•Р РђВ»:
    connect(minestratorLaunch, &QPushButton::clicked, this, [this, minestratorError] {
        minestratorError->clear();
        const QString addr = m_minestratorAddress->text().trimmed();
        const QString apiKey = m_minestratorApiKey->text().trimmed();
        const QString srvId = m_minestratorServerId->text().trimmed();

        if (addr.isEmpty() || addr.contains(QRegularExpression("\\s"))) {
            minestratorError->setText(trLoc("err_address"));
            return;
        }

        if (apiKey.isEmpty() || srvId.isEmpty()) {
            minestratorError->setText(trLoc("err_credentials"));
            return;
        }

        const QString provider = m_hostingProvider->currentData().toString();
        const QString panelUrl = m_panelUrl->text().trimmed();

        if (provider == QStringLiteral("pterodactyl") && panelUrl.isEmpty()) {
            minestratorError->setText(QStringLiteral("Р’РІРµРґС–С‚СЊ URL РїР°РЅРµР»С– Pterodactyl."));
            return;
        }

        // Р—Р±РµСЂС–РіР°С”РјРѕ РЅР°Р»Р°С€С‚СѓРІР°РЅРЅСЏ С…РѕСЃС‚РёРЅРіСѓ РґР»СЏ РЅР°СЃС‚СѓРїРЅРёС… Р·Р°РїСѓСЃРєС–РІ
        if (APPLICATION && APPLICATION->settings()) {
            APPLICATION->settings()->set("HostingProvider", provider);
            APPLICATION->settings()->set("PterodactylPanelUrl", panelUrl);
            APPLICATION->settings()->set("MinestratorServerAddress", addr);
            APPLICATION->settings()->set("MinestratorApiKey", apiKey);
            APPLICATION->settings()->set("MinestratorServerId", srvId);
        }

        m_choice = Choice::Minestrator;
        accept();
    });

    // РљРЅРѕРїРєР° В«Р—РђРџРЈРЎРўРРўР MINECRAFTВ»: С‚С–Р»СЊРєРё Р·Р°РїСѓСЃРє, Р±РµР· СЃРµСЂРІРµСЂР°
    connect(minecraftLaunch, &QPushButton::clicked, this, [this] {
        m_choice = Choice::Minecraft;
        accept();
    });

    // РљРЅРѕРїРєР° В«Р—РђР™РўР РќРђ РЎР•Р Р’Р•Р В»: Minecraft + Р°РІС‚РѕРїС–РґРєР»СЋС‡РµРЅРЅСЏ (Р±РµР· MineStrator API)
    connect(serverLaunch, &QPushButton::clicked, this, [this, serverError] {
        serverError->clear();
        acceptAddress(Choice::Server, m_serverAddress);
        if (m_choice == Choice::None) {
            serverError->setText(trLoc("err_address"));
        } else if (APPLICATION && APPLICATION->settings()) {
            APPLICATION->settings()->set("DirectJoinServerAddress", m_serverAddress->text().trimmed());
        }
    });
}

QString LaunchOptionsDialog::serverAddress() const
{
    if (m_choice == Choice::Minestrator)
        return m_minestratorAddress->text().trimmed();
    if (m_choice == Choice::Server)
        return m_serverAddress->text().trimmed();
    return {};
}

void LaunchOptionsDialog::showPage(int index)
{
    m_pages->setCurrentIndex(index);
    if (index == 1)
        m_minestratorAddress->setFocus();
    else if (index == 3)
        m_serverAddress->setFocus();
}

void LaunchOptionsDialog::acceptAddress(Choice choice, QLineEdit* addressField)
{
    const QString address = addressField->text().trimmed();
    if (address.isEmpty() || address.contains(QRegularExpression("\\s"))) {
        m_choice = Choice::None;
        return;
    }

    m_choice = choice;
    accept();
}

void LaunchOptionsDialog::updateStatusLabel(const QString& text, bool isError)
{
    if (!m_minestratorStatusLabel)
        return;

    if (text.isEmpty()) {
        m_minestratorStatusLabel->setVisible(false);
        return;
    }

    m_minestratorStatusLabel->setObjectName(isError ? "statusError" : "status");
    m_minestratorStatusLabel->style()->unpolish(m_minestratorStatusLabel);
    m_minestratorStatusLabel->style()->polish(m_minestratorStatusLabel);
    m_minestratorStatusLabel->setText(text);
    m_minestratorStatusLabel->setVisible(true);
}
