import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import models 1.0

Rectangle {
    id: page
    color: Theme.bg
    signal done()

    property bool registering: false
    property string formError: ""

    Rectangle {
        anchors.centerIn: parent
        width: 400
        height: form.implicitHeight + 64
        radius: 20
        color: Theme.surface
        border.color: Theme.hairline

        ColumnLayout {
            id: form
            anchors.fill: parent
            anchors.margins: 32
            spacing: 14

            Label { text: "NGoma"; color: Theme.brand; font.pixelSize: 32; font.bold: true }
            Label { text: page.registering ? "Créer un compte" : "Connexion"; color: Theme.secondary }

            TextField { id: nameField; visible: page.registering; placeholderText: "Nom"; Layout.fillWidth: true }
            TextField { id: idField; placeholderText: "Téléphone ou e-mail"; Layout.fillWidth: true }
            TextField {
                id: pwdField
                placeholderText: "Mot de passe"
                echoMode: TextInput.Password
                Layout.fillWidth: true
                onAccepted: submit.clicked()
            }

            Label {
                visible: page.formError !== ""
                text: page.formError
                color: Theme.negative
                font.pixelSize: 12
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
            }

            Button {
                id: submit
                Layout.fillWidth: true
                Layout.preferredHeight: 46
                text: page.registering ? "S'inscrire" : "Se connecter"
                contentItem: Label { text: submit.text; color: "white"; font.bold: true; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter }
                background: Rectangle { radius: 12; color: submit.down ? Theme.brandDark : Theme.brand }
                onClicked: {
                    page.formError = ""
                    const identifier = idField.text.trim()
                    if (identifier === "") {
                        page.formError = "L'identifiant est obligatoire."
                        return
                    }
                    const result = page.registering
                        ? MessagingBridge.registerUser(nameField.text, identifier)
                        : MessagingBridge.login(identifier)
                    if (!result || result.success !== true || !result.id) {
                        page.formError = result && result.error
                            ? result.error : "Impossible d'ouvrir la session."
                        return
                    }
                    Publications.clearError()
                    Publications.currentUserId = result.id
                    page.done()
                }
            }
            Button {
                flat: true
                Layout.alignment: Qt.AlignHCenter
                text: page.registering ? "J'ai déjà un compte" : "Créer un compte"
                palette.buttonText: Theme.brand
                onClicked: {
                    page.formError = ""
                    page.registering = !page.registering
                }
            }
            Label { text: "Mode démo : mot de passe non vérifié."; color: Theme.grey; font.pixelSize: 12 }
        }
    }
}
