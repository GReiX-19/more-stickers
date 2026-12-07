#include "profileSaver.hpp"
#include "sticker.hpp"
#include "profileJson.hpp"
#include <QJsonArray>
#include <QSaveFile>
#include <QIODevice>
#include <QJsonDocument>

namespace mrst {
    namespace {
        template<class T>
        void put(QJsonObject& _obj, const QString& _key, const T& _val, const T& _def) {
            if (_obj.contains(_key) or _val != _def)
                _obj[_key] = _val;
        }
    }
    QJsonObject stickerToJson(const Sticker& _st) {
        QJsonObject obj = _st.raw;
        obj["id"] = _st.id;
        obj["source"] = _st.source;
        const Sticker def{};
        put(obj, "enabled", _st.enabled, def.enabled);
        if (_st.monitor)
            obj["monitor"] = _st.monitor.value();
        else if (!obj.value("monitor").toString().isEmpty())
            obj.remove("monitor");
        const QJsonArray anchors{ hanchorToString(_st.hanchor), vanchorToString(_st.vanchor) };
        const QJsonArray defAnchors{ hanchorToString(def.hanchor), vanchorToString(def.vanchor) };
        put(obj, "anchors", anchors, defAnchors);
        put(obj, "x", _st.x, def.x);
        put(obj, "y", _st.y, def.y);
        put(obj, "sizeMode", sizeModeToString(_st.sizeMode), sizeModeToString(def.sizeMode));
        if (_st.sizeMode == SizeMode::Size) {
            put(obj, "width", _st.width, def.width);
            put(obj, "height", _st.height, def.height);
        }
        else {
            put(obj, "scale", _st.scale, def.scale);
        }
        put(obj, "layer", layerToString(_st.layer), layerToString(def.layer));
        put(obj, "rotation", _st.rotation, def.rotation);
        put(obj, "opacity", _st.opacity, def.opacity);

        return obj;
    }
    QJsonObject profileToJson(const Profile& _prof) {
        QJsonObject obj = _prof.raw;
        obj["schemaVersion"] = _prof.schemaVersion;
        if (!_prof.name.isEmpty() or obj.contains("name"))
            obj["name"] = _prof.name;

        QJsonArray arr;
        for (const auto& st : _prof.stickers)
            arr.append(stickerToJson(st));
        for (const auto& sk : _prof.skipped)
            arr.insert(qMin<qsizetype>(sk.index, arr.size()), sk.value);
        obj["stickers"] = arr;

        return obj;
    }
    bool saveProfileFile(const QString& _path, const Profile& _prof, QString* _error) {
        QSaveFile f(_path);
        if (!f.open(QIODevice::WriteOnly)) {
            if (_error) *_error = f.errorString();
            return false;
        }

        f.write(QJsonDocument(profileToJson(_prof)).toJson(QJsonDocument::Indented));
        if (!f.commit()) {
            if (_error) *_error = f.errorString();
            return false;
        }

        return true;
    }
} // namespace mrst