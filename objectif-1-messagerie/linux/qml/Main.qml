
pragma ComponentBehavior: Bound

import QtQuick
import models 1.0

Window {
    id: root

    width: 1100
    height: 720
    visible: true
    title: "NGoma"
    color: Theme.bg

    property string phase: "splash"   // splash | auth | home

    // Restaurer la session locale avant d'afficher les écrans principaux.
    Timer {
        interval: 900
        running: true

        onTriggered: {
            const session = MessagingBridge.restoreSession()
            Publications.currentUserId = session.id || 0
            root.phase = session.id ? "home" : "auth"
        }
    }

    Loader {
        anchors.fill: parent

        sourceComponent: root.phase === "splash"
                         ? splash
                         : root.phase === "auth"
                           ? auth
                           : home
    }

    Component {
        id: splash

        SplashScreen {}
    }

    Component {
        id: auth

        AuthScreen {
            onDone: root.phase = "home"
        }
    }

    Component {
        id: home

        AppShell {
            onLogout: {
                MessagingBridge.logout()
                Publications.currentUserId = 0
                root.phase = "auth"
            }
        }
    }
}
