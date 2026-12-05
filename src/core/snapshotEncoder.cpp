#include "snapshotEncoder.hpp"
#include <QString>
#include <QUrl>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>

namespace mrst {
    namespace {
        QString snapStatusToString(Snapshot::Status _snapStatus) {
            switch (_snapStatus) {
            case Snapshot::Status::NoActiveProfile: return QString{ "no_active_profile" };
            case Snapshot::Status::StateError: return QString{ "state_error" };
            case Snapshot::Status::ProfileError: return QString{ "profile_error" };
            case Snapshot::Status::Ok: return QString{ "ok" };
            }
            return QString{};
        }
        QString sizeModeToString(SizeMode _mode) {
            switch (_mode) {
            case SizeMode::Scale: return "scale";
            case SizeMode::Size: return "size";
            }
            return QString{};
        }
        QString layerToString(Layer _layer) {
            switch (_layer) {
            case Layer::Background: return "background";
            case Layer::Bottom: return "bottom";
            case Layer::Top: return "top";
            case Layer::Overlay: return "overlay";
            }
            return QString{};
        }
        QString hanchorToString(HAnchor _hanchor) {
            switch (_hanchor) {
            case HAnchor::Left: return "left";
            case HAnchor::Right: return "right";
            }
            return QString{};
        }
        QString vanchorToString(VAnchor _vanchor) {
            switch (_vanchor) {
            case VAnchor::Top: return "top";
            case VAnchor::Bottom: return "bottom";
            }
            return QString{};
        }
        QJsonObject snapStickerToJson(const SnapshotSticker& _st) {
            QJsonObject obj;
            obj["id"] = _st.id;
            obj["url"] = QString::fromUtf8(QUrl::fromLocalFile(_st.path).toEncoded());
            if (_st.monitor)
                obj["monitor"] = *_st.monitor;
            obj["anchors"] = QJsonArray{ hanchorToString(_st.hanchor),vanchorToString(_st.vanchor) };
            obj["x"] = _st.x;
            obj["y"] = _st.y;
            obj["width"] = _st.width;
            obj["height"] = _st.height;
            obj["scale"] = _st.scale;
            obj["rotation"] = _st.rotation;
            obj["opacity"] = _st.opacity;
            obj["sizeMode"] = sizeModeToString(_st.sizeMode);
            obj["layer"] = layerToString(_st.layer);
            return obj;
        }
    }
    QByteArray encodeSnapshot(const Snapshot& _snap) {
        QJsonObject obj;
        obj["v"] = kProtocolVersion;
        obj["status"] = snapStatusToString(_snap.status);
        obj["profile"] = _snap.profileName;
        QJsonArray arr;
        for (const auto& st : _snap.stickers)
            arr.append(snapStickerToJson(st));
        obj["stickers"] = arr;

        return QJsonDocument(obj).toJson(QJsonDocument::Compact);
    }
} // namespace mrst