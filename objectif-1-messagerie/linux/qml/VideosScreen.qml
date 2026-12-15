import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import QtQuick.Dialogs
import QtMultimedia

Rectangle {
    id: videos
    color: "black"

    property bool mineOnly: false
    property int commentsFor: 0
    readonly property var gradients: [["#F43F5E", "#FB923C"], ["#4F46E5", "#38BDF8"], ["#059669", "#A3E635"], ["#C026D3", "#F472B6"], ["#1E293B", "#64748B"]]
    readonly property var ownPosts: Publications.posts.filter(function (post) {
        return post.authorId === Publications.currentUserId
    })
    readonly property var commentedPost: Publications.posts.find(function (post) {
        return post.id === videos.commentsFor
    })

    onCommentsForChanged: {
        panel.resetForm()
        Publications.clearError()
    }

    function fileName(path) {
        return decodeURIComponent(path.substring(path.lastIndexOf("/") + 1))
    }

    ListView {
        id: feed
        anchors.fill: parent
        orientation: ListView.Vertical
        snapMode: ListView.SnapOneItem
        highlightRangeMode: ListView.StrictlyEnforceRange
        boundsBehavior: Flickable.StopAtBounds
        clip: true
        // Modifier les compteurs ne doit pas recréer les pages ni arrêter la vidéo.
        readonly property var entries: videos.mineOnly ? videos.ownPosts : Publications.posts
        model: entries.length

        delegate: Rectangle {
            id: page
            required property int index
            readonly property var modelData: feed.entries[index]
            width: feed.width
            height: feed.height
            gradient: Gradient {
                GradientStop { position: 0.0; color: videos.gradients[page.modelData.id % 5][0] }
                GradientStop { position: 1.0; color: videos.gradients[page.modelData.id % 5][1] }
            }

            Column {
                anchors.centerIn: parent
                width: parent.width - 200
                spacing: 8
                Image {
                    width: parent.width
                    height: visible ? Math.min(implicitHeight, feed.height * 0.6) : 0
                    visible: page.modelData.mediaType === "image"
                    source: visible ? page.modelData.mediaPath : ""
                    fillMode: Image.PreserveAspectFit
                    asynchronous: true
                }
                Loader {
                    width: parent.width
                    height: active ? Math.min(width * 9 / 16, feed.height * 0.6) : 0
                    active: page.modelData.mediaType === "video" && page.ListView.isCurrentItem && videos.visible
                    sourceComponent: VideoOutput {
                        id: videoSurface
                        fillMode: VideoOutput.PreserveAspectFit

                        MediaPlayer {
                            id: player
                            source: page.modelData.mediaPath
                            videoOutput: videoSurface
                            audioOutput: AudioOutput {}
                        }

                        Button {
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.bottom
                            visible: player.error === MediaPlayer.NoError
                            text: player.playing ? "Pause" : "Lire"
                            onClicked: player.playing ? player.pause() : player.play()
                        }
                        Label {
                            anchors.centerIn: parent
                            visible: player.error !== MediaPlayer.NoError
                            color: "white"
                            text: "Lecture de la vidéo indisponible."
                        }
                    }
                }
                Label {
                    width: parent.width
                    visible: page.modelData.caption !== ""
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.Wrap
                    color: "white"
                    font.pixelSize: 28
                    font.bold: true
                    textFormat: Text.PlainText
                    text: page.modelData.caption
                }
            }

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                height: 90
                gradient: Gradient {
                    GradientStop { position: 0.0; color: "transparent" }
                    GradientStop { position: 1.0; color: "#99000000" }
                }
                Row {
                    anchors.left: parent.left
                    anchors.leftMargin: 20
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 20
                    spacing: 8
                    Avatar { name: page.modelData.authorName; size: 32 }
                    Label {
                        anchors.verticalCenter: parent.verticalCenter
                        color: "white"
                        font.bold: true
                        textFormat: Text.PlainText
                        text: page.modelData.authorName
                    }
                    Label {
                        anchors.verticalCenter: parent.verticalCenter
                        color: "white"
                        opacity: 0.7
                        font.pixelSize: 12
                        text: new Date(page.modelData.time).toLocaleString(Qt.locale(), Locale.ShortFormat)
                              + (page.modelData.edited ? " · modifié" : "")
                    }
                }
            }

            Column {
                anchors.right: parent.right
                anchors.rightMargin: 16
                anchors.verticalCenter: parent.verticalCenter
                spacing: 18

                Column {
                    spacing: 2
                    Label {
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.pixelSize: 30
                        text: page.modelData.liked ? "❤️" : "🤍"
                        MouseArea { anchors.fill: parent; onClicked: Publications.toggleLike(page.modelData.id) }
                    }
                    Label { anchors.horizontalCenter: parent.horizontalCenter; color: "white"; font.bold: true; font.pixelSize: 12; text: page.modelData.likeCount }
                }
                Column {
                    spacing: 2
                    Label {
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.pixelSize: 30
                        text: "💬"
                        MouseArea { anchors.fill: parent; onClicked: videos.commentsFor = page.modelData.id }
                    }
                    Label { anchors.horizontalCenter: parent.horizontalCenter; color: "white"; font.bold: true; font.pixelSize: 12; text: page.modelData.commentCount }
                }
                Label {
                    visible: page.modelData.authorId === Publications.currentUserId
                    anchors.horizontalCenter: parent.horizontalCenter
                    color: "white"
                    font.pixelSize: 30
                    text: "⋮"
                    MouseArea { anchors.fill: parent; onClicked: postMenu.popup() }
                    Menu {
                        id: postMenu
                        MenuItem {
                            text: "Modifier la légende"
                            onTriggered: {
                                Publications.clearError()
                                editDialog.postId = page.modelData.id
                                editField.text = page.modelData.caption
                                editDialog.open()
                            }
                        }
                        MenuItem { text: "Supprimer la publication"; onTriggered: Publications.removePost(page.modelData.id) }
                    }
                }
            }
        }
    }

    Label {
        anchors.centerIn: parent
        visible: feed.count === 0
        color: "white"
        opacity: 0.8
        text: videos.mineOnly ? "Vous n'avez rien publié pour l'instant." : "Aucune publication pour le moment."
    }

    // Barre du haut : Pour vous / Mes vidéos / + Publier
    Rectangle {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: 52
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#80000000" }
            GradientStop { position: 1.0; color: "transparent" }
        }
        Row {
            anchors.centerIn: parent
            spacing: 24
            Label { color: "white"; font.bold: true; opacity: videos.mineOnly ? 0.6 : 1; text: "Pour vous"; MouseArea { anchors.fill: parent; onClicked: videos.mineOnly = false } }
            Label { color: "white"; font.bold: true; opacity: videos.mineOnly ? 1 : 0.6; text: "Mes vidéos"; MouseArea { anchors.fill: parent; onClicked: videos.mineOnly = true } }
        }
        Button {
            anchors.right: parent.right
            anchors.rightMargin: 12
            anchors.verticalCenter: parent.verticalCenter
            text: "+ Publier"
            palette.button: Theme.brand
            palette.buttonText: "white"
            onClicked: {
                Publications.clearError()
                publishCaption.text = ""
                publishDialog.mediaPath = ""
                publishDialog.open()
            }
        }
    }

    Label {
        anchors.top: parent.top
        anchors.topMargin: 60
        anchors.horizontalCenter: parent.horizontalCenter
        padding: 8
        visible: text !== "" && !videos.commentedPost && !publishDialog.visible && !editDialog.visible
        background: Rectangle { color: Theme.negative; radius: 6 }
        color: "white"
        text: Publications.error
    }

    // Commentaires et réponses
    Rectangle {
        anchors.fill: parent
        visible: !!videos.commentedPost
        color: "#66000000"
        MouseArea { anchors.fill: parent; onClicked: videos.commentsFor = 0 }

        Rectangle {
            id: panel
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: 420
            color: Theme.surface

            property int replyTo: 0
            property int editing: 0
            // Les parents précèdent leurs réponses dans la liste TModeler.
            // Grouper par discussion sans perdre la cible directe d'une réponse.
            readonly property var threads: {
                const roots = []
                const byId = new Map()
                for (const comment of Publications.comments) {
                    if (comment.postId !== videos.commentsFor) continue
                    const parent = byId.get(comment.parentId)
                    const thread = parent ? parent.thread : { root: comment, replies: [] }
                    byId.set(comment.id, { thread: thread, author: comment.authorName })
                    if (!parent) {
                        roots.push(thread)
                    } else if (!comment.deleted) {
                        thread.replies.push({ comment: comment, recipient: parent.author })
                    }
                }
                return roots.filter(thread => !thread.root.deleted || thread.replies.length > 0)
            }
            function resetForm() {
                commentField.text = ""
                replyTo = 0
                editing = 0
            }
            function submit() {
                var value = commentField.text.trim()
                if (value === "") return
                var saved = editing ? Publications.editComment(editing, value)
                                    : Publications.addComment(videos.commentsFor, value, replyTo)
                if (saved) resetForm()
            }

            MouseArea { anchors.fill: parent }   // les clics dans le panneau ne ferment pas

            ColumnLayout {
                anchors.fill: parent
                spacing: 0
                RowLayout {
                    Layout.fillWidth: true
                    Layout.margins: 12
                    Label {
                        Layout.fillWidth: true
                        font.bold: true
                        text: "Commentaires (" + (videos.commentedPost ? videos.commentedPost.commentCount : 0) + ")"
                    }
                    Button { flat: true; text: "✕"; onClicked: videos.commentsFor = 0 }
                }
                Rectangle { Layout.fillWidth: true; height: 1; color: Theme.hairline }
                ListView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.margins: 12
                    clip: true
                    spacing: 12
                    model: panel.threads
                    delegate: Column {
                        id: thread
                        required property var modelData
                        width: ListView.view.width
                        spacing: 8
                        CommentLine { width: parent.width; comment: thread.modelData.root; panelRef: panel; input: commentField }
                        Repeater {
                            model: thread.modelData.replies
                            delegate: CommentLine {
                                required property var modelData
                                x: 42
                                width: thread.width - 42
                                comment: modelData.comment
                                replyToName: modelData.recipient
                                panelRef: panel
                                input: commentField
                            }
                        }
                    }
                    Label { visible: panel.threads.length === 0; text: "Aucun commentaire. Soyez le premier !"; color: Theme.secondary }
                }
                Rectangle { Layout.fillWidth: true; height: 1; color: Theme.hairline }
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 28
                    visible: panel.replyTo !== 0 || panel.editing !== 0
                    color: Theme.brand50
                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 12
                        anchors.rightMargin: 12
                        Label {
                            Layout.fillWidth: true
                            font.pixelSize: 12
                            color: Theme.brandDark
                            text: panel.editing !== 0 ? "Modification du commentaire" : "Réponse en cours"
                        }
                        Button { flat: true; text: "Annuler"; onClicked: panel.resetForm() }
                    }
                }
                Label {
                    Layout.fillWidth: true
                    Layout.leftMargin: 12
                    Layout.rightMargin: 12
                    visible: text !== ""
                    wrapMode: Text.Wrap
                    color: Theme.negative
                    text: Publications.error
                }
                RowLayout {
                    Layout.fillWidth: true
                    Layout.margins: 12
                    TextField { id: commentField; Layout.fillWidth: true; placeholderText: "Ajouter un commentaire…"; onAccepted: panel.submit() }
                    Button { text: panel.editing !== 0 ? "✓" : "➤"; enabled: commentField.text.trim() !== ""; onClicked: panel.submit() }
                }
            }
        }
    }

    FileDialog {
        id: videoFile
        title: "Choisir une photo ou une vidéo"
        nameFilters: ["Photos et vidéos (*.jpg *.jpeg *.png *.gif *.webp *.bmp *.mp4 *.mov *.mkv *.webm *.avi)", "Tous les fichiers (*)"]
        onAccepted: publishDialog.mediaPath = selectedFile.toString()
    }

    Popup {
        id: publishDialog
        property string mediaPath: ""
        anchors.centerIn: parent
        width: 420
        modal: true
        padding: 20
        background: Rectangle { color: Theme.surface; radius: 20 }
        contentItem: ColumnLayout {
            spacing: 12
            Label { text: "Publier"; font.pixelSize: 20; font.bold: true }
            Button {
                Layout.fillWidth: true
                text: publishDialog.mediaPath !== "" ? "🎬 " + videos.fileName(publishDialog.mediaPath) : "Ajouter une photo ou une vidéo (facultatif)"
                onClicked: videoFile.open()
            }
            TextField { id: publishCaption; Layout.fillWidth: true; placeholderText: "Légende" }
            Label {
                Layout.fillWidth: true
                visible: text !== ""
                wrapMode: Text.Wrap
                color: Theme.negative
                text: Publications.error
            }
            RowLayout {
                Layout.alignment: Qt.AlignRight
                Button { flat: true; text: "Annuler"; onClicked: publishDialog.close() }
                Button {
                    text: "Publier"
                    enabled: publishDialog.mediaPath !== "" || publishCaption.text.trim() !== ""
                    onClicked: {
                        if (Publications.publish(publishCaption.text, publishDialog.mediaPath)) {
                            publishDialog.close()
                            videos.mineOnly = false
                            feed.positionViewAtBeginning()
                        }
                    }
                }
            }
        }
    }

    Popup {
        id: editDialog
        property int postId: 0
        anchors.centerIn: parent
        width: 420
        modal: true
        padding: 20
        background: Rectangle { color: Theme.surface; radius: 20 }
        contentItem: ColumnLayout {
            spacing: 12
            Label { text: "Modifier la légende"; font.pixelSize: 20; font.bold: true }
            TextField { id: editField; Layout.fillWidth: true }
            Label {
                Layout.fillWidth: true
                visible: text !== ""
                wrapMode: Text.Wrap
                color: Theme.negative
                text: Publications.error
            }
            RowLayout {
                Layout.alignment: Qt.AlignRight
                Button { flat: true; text: "Annuler"; onClicked: editDialog.close() }
                Button {
                    text: "Enregistrer"
                    onClicked: {
                        if (Publications.editPost(editDialog.postId, editField.text))
                            editDialog.close()
                    }
                }
            }
        }
    }
}
