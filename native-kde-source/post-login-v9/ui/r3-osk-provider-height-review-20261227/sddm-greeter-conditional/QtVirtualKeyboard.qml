/*
    SPDX-FileCopyrightText: 2017 Martin Gräßlin <mgraesslin@kde.org>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

import QtQuick
import QtQuick.VirtualKeyboard as QtVK
import QtQuick.VirtualKeyboard.Settings as VKSettings

/*
 * Qt Virtual Keyboard's input panel. Instantiating it is what keeps Qt from
 * creating its own DesktopInputPanel, which pops up whenever a text field
 * gains focus, mouse clicks included.
 *
 * The panel has no animation of its own: VirtualKeyboard.qml slides and fades
 * the loader instead. That way the keyboard also animates out when Qt hides
 * the input method on its own, which its built-in hide key does.
 */
QtVK.InputPanel {
    id: inputPanel
    // Limit this greeter's built-in language selector only when both layouts exist.
    // Keep English as the initial locale; no authentication or password changes.
    property bool s10LocalesConfigured: false
    function configureS10Locales() {
        if (s10LocalesConfigured) {
            return;
        }
        const available = VKSettings.VirtualKeyboardSettings.availableLocales
        if (available.indexOf("en_US") >= 0 && available.indexOf("ru_RU") >= 0) {
            s10LocalesConfigured = true;
            VKSettings.VirtualKeyboardSettings.activeLocales = ["en_US", "ru_RU"];
            VKSettings.VirtualKeyboardSettings.locale = "en_US";
        }
    }
    Component.onCompleted: {
        // Standard Qt custom style, scoped to this embedded greeter panel.
        VKSettings.VirtualKeyboardSettings.styleName = "S10GreeterBreeze33";
        configureS10Locales();
    }
    Connections {
        target: VKSettings.VirtualKeyboardSettings
        function onAvailableLocalesChanged() { inputPanel.configureS10Locales(); }
    }
    property bool activated: false
    active: activated && InputMethod.visible
    // Stay visible while the loader slides the panel off-screen. Hiding it as
    // soon as InputMethod.visible turns false, which Qt Virtual Keyboard's own
    // hide key does, makes the keyboard disappear in a single frame.
    visible: activated
    width: parent.width
}
