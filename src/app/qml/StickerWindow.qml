import QtQuick
import Quickshell
import Quickshell.Wayland

PanelWindow {
    id: win
    required property string modelData
    property var sticker

    readonly property var monitors: {
        const map = {}
        for (const scrn of Quickshell.screens) {
            map[scrn.name] = scrn
        }
        return map
    }
    readonly property var currentMonitor: {
        (sticker.monitor === "" || sticker.monitor === undefined) ? Quickshell.screens[0] : monitors[sticker.monitor]
    }

    readonly property var wlrLayer: {
        if (sticker.layer === "background")
            return WlrLayer.Background
        if (sticker.layer === "bottom")
            return WlrLayer.Bottom
        if (sticker.layer === "top")
            return WlrLayer.Top
        
        return WlrLayer.Overlay
    }

    readonly property string src: sticker.rev === undefined ? sticker.url : sticker.url + "?v=" + sticker.rev
    readonly property bool scaled: sticker.sizeMode === "scale"
    readonly property bool ready: img.status !== Image.Error && (!scaled || img.status === Image.Ready)

    readonly property bool hasMonitor: !!currentMonitor
    visible: ready && hasMonitor

    readonly property real stW: scaled ? img.implicitWidth * sticker.scale : sticker.width
    readonly property real stH: scaled ? img.implicitHeight * sticker.scale : sticker.height

    readonly property real rad: sticker.rotation * Math.PI / 180
    readonly property real boxW: Math.ceil(Math.abs(stW * Math.cos(rad)) + Math.abs(stH * Math.sin(rad)))
    readonly property real boxH: Math.ceil(Math.abs(stW * Math.sin(rad)) + Math.abs(stH * Math.cos(rad)))

    readonly property var edges: Array.isArray(sticker.anchors) ? sticker.anchors : ["left", "top"]
    readonly property bool atRight: edges.includes("right")
    readonly property bool atBottom: edges.includes("bottom")

    readonly property real offX: Math.round(sticker.x - (boxW - stW) / 2)
    readonly property real offY: Math.round(sticker.y - (boxH - stH) / 2)

    implicitWidth: win.boxW
    implicitHeight: win.boxH
    margins {
        left: win.atRight ? 0 : win.offX
        right: win.atRight ? win.offX : 0
        top: win.atBottom ? 0 : win.offY
        bottom: win.atBottom ? win.offY : 0
    }

    screen: currentMonitor
    anchors { 
        left: !win.atRight
        right: win.atRight
        top: !win.atBottom
        bottom: win.atBottom
    }
    WlrLayershell.layer: win.wlrLayer
    exclusionMode: ExclusionMode.Ignore
    color: "transparent"
    mask: Region {}

    AnimatedImage {
        id: img
        source: win.src
        anchors.centerIn: parent
        width: win.stW
        height: win.stH
        opacity: win.sticker.opacity
        rotation: win.sticker.rotation
        playing: true
        cache: false
        onStatusChanged: if (status === Image.Error) console.warn("sticker", win.modelData, "failed to load:", win.sticker.url)
    }
}