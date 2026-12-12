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

#pragma once

#include <QDialog>
#include <QString>

class QLabel;
class QLineEdit;
class QPushButton;
class QStackedWidget;
class QComboBox;

/**
 * LaunchOptionsDialog - РґС–Р°Р»РѕРі РІРёР±РѕСЂСѓ СЂРµР¶РёРјСѓ Р·Р°РїСѓСЃРєСѓ Velix Launcher
 *
 * РўСЂРё СЂРµР¶РёРјРё:
 *   1. Р—РђРџРЈРЎРљ РЎР’РћР“Рћ РЎР•Р Р’Р•Р Рђ  вЂ” Р·Р°РїСѓСЃРєР°С” MineStrator СЃРµСЂРІРµСЂ + Minecraft РїР°СЂР°Р»РµР»СЊРЅРѕ
 *   2. Р—РђРџРЈРЎРўРРўР MINECRAFT    вЂ” С‚С–Р»СЊРєРё Minecraft, Р±РµР· СЃРµСЂРІРµСЂР°
 *   3. Р—РђР™РўР РќРђ РЎР•Р Р’Р•Р        вЂ” Minecraft + Р°РІС‚РѕРїС–РґРєР»СЋС‡РµРЅРЅСЏ РґРѕ РґРѕРІС–Р»СЊРЅРѕРіРѕ IP
 *
 * РџС–РґС‚СЂРёРјСѓС” С‚РµРјРё РѕС„РѕСЂРјР»РµРЅРЅСЏ С‚Р° РјСѓР»СЊС‚РёРјРѕРІРЅРёР№ РїРµСЂРµРєР»Р°Рґ (uk, en, ru, de, pl С‚РѕС‰Рѕ).
 */
class LaunchOptionsDialog final : public QDialog {
    Q_OBJECT

   public:
    enum class Choice {
        None,
        Minestrator,  ///< Р—Р°РїСѓСЃРє СЃРІРѕРіРѕ СЃРµСЂРІРµСЂР° MineStrator + Minecraft РїР°СЂР°Р»РµР»СЊРЅРѕ
        Minecraft,    ///< РўС–Р»СЊРєРё Р·Р°РїСѓСЃРє Minecraft
        Server,       ///< Minecraft + Р°РІС‚РѕРїС–РґРєР»СЋС‡РµРЅРЅСЏ РґРѕ РґРѕРІС–Р»СЊРЅРѕРіРѕ СЃРµСЂРІРµСЂР°
    };

    explicit LaunchOptionsDialog(const QString& minestratorAddress,
                                 const QString& serverAddress,
                                 QWidget* parent = nullptr);

    Choice choice() const { return m_choice; }

    /** РџРѕРІРµСЂС‚Р°С” Р°РґСЂРµСЃСѓ СЃРµСЂРІРµСЂР° (РґР»СЏ Minestrator Р°Р±Рѕ Server СЂРµР¶РёРјС–РІ) */
    QString serverAddress() const;

   private:
    void showPage(int index);
    void acceptAddress(Choice choice, QLineEdit* addressField);
    void updateStatusLabel(const QString& text, bool isError = false);
    static QString trLoc(const QString& key);

    Choice m_choice = Choice::None;
    QStackedWidget* m_pages = nullptr;
    QComboBox* m_hostingProvider = nullptr;      ///< Р’РёР±С–СЂ С…РѕСЃС‚РёРЅРіСѓ (MineStrator / Pterodactyl)
    QLineEdit* m_panelUrl = nullptr;             ///< URL РїР°РЅРµР»С– РґР»СЏ Pterodactyl
    QLineEdit* m_minestratorAddress = nullptr;   ///< РџРѕР»Рµ Р°РґСЂРµСЃРё РґР»СЏ MineStrator
    QLineEdit* m_minestratorApiKey = nullptr;    ///< РџРѕР»Рµ API-РєР»СЋС‡Р° MineStrator
    QLineEdit* m_minestratorServerId = nullptr;  ///< РџРѕР»Рµ ID СЃРµСЂРІРµСЂР° MineStrator
    QLineEdit* m_serverAddress = nullptr;        ///< РџРѕР»Рµ Р°РґСЂРµСЃРё РґР»СЏ РїСЂСЏРјРѕРіРѕ РїС–РґРєР»СЋС‡РµРЅРЅСЏ
    QLabel* m_minestratorStatusLabel = nullptr;  ///< Р›РµР№Р±Р» СЃС‚Р°С‚СѓСЃСѓ MineStrator СЃРµСЂРІРµСЂР°
};
