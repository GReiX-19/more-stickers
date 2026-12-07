#include "sticker.hpp"
#include "json_read.hpp"
#include "json_warn.hpp"
#include "Warning.hpp"
#include "enumNames.hpp"
#include <QDir>
#include <QJsonArray>
#include <QStringList>
#include <algorithm>

namespace mrst {
    namespace {
        enum class Edge {
            Left,
            Right,
            Top,
            Bottom
        };
        std::optional<Edge> parseEdge(const QString& _anchor) {
            if (_anchor == "left")
                return Edge::Left;
            else if (_anchor == "right")
                return Edge::Right;
            else if (_anchor == "bottom")
                return Edge::Bottom;
            else if (_anchor == "top")
                return Edge::Top;

            return std::nullopt;
        }
        bool isSourcePathOk(const QString& _source) {
            if (QDir::isAbsolutePath(_source))
                return false;

            const QString clean = QDir::cleanPath(_source);
            return clean != "." and clean != ".." and !clean.startsWith("../");
        }
        bool readAnchors(const QJsonObject& _obj, HAnchor& _h, VAnchor& _v, const ParseContext& _ctx) {
            if (!_obj.contains("anchors"))
                return true;

            const auto val = _obj.value("anchors");
            if (!val.isArray()) {
                warnWrongType("anchors", "array", val, _ctx);
                return false;
            }

            QList<HAnchor> hs;
            QList<VAnchor> vs;
            for (const auto& elem : val.toArray()) {
                if (!elem.isString()) {
                    warnWrongType("anchors", "string", elem, _ctx);
                    return false;
                }
                const auto hedge = enumFromString(kAllHAnchors, elem.toString(), hanchorToString);
                const auto vedge = enumFromString(kAllVAnchors, elem.toString(), vanchorToString);
                if (!hedge and !vedge) {
                    QStringList allowed = enumNames(kAllHAnchors, hanchorToString) + enumNames(kAllVAnchors, vanchorToString);
                    warnInvalidValue("anchors", allowed, _ctx);
                    return false;
                }
                if (hedge) hs.append(*hedge);
                if (vedge) vs.append(*vedge);
            }

            if (hs.size() > 1 or vs.size() > 1) {
                warnConflictingAnchors("anchors", _ctx);
                return false;
            }

            _h = !hs.empty() ? hs[0] : HAnchor::Left;
            _v = !vs.empty() ? vs[0] : VAnchor::Top;
            return true;
        }
    }

    std::optional<Sticker> parseSticker(const QJsonObject& _obj, qsizetype _index, QList<Warning>& _warnings) {
        Sticker st{};
        st.raw = _obj;
        ParseContext ctx{ { "stickers[" + QString::number(_index) + "]" }, WarningEffect::StickerSkipped, _warnings };
        bool ok = true;

        ok = readString(_obj, "id", FieldOption::Required | FieldOption::NonEmpty, st.id, ctx) and ok;
        if (ok) ctx.where += " (id: \"" + st.id + "\")";

        QString source;
        const bool sourceRead = readString(_obj, "source", FieldOption::Required | FieldOption::NonEmpty, source, ctx);
        ok = sourceRead and ok;
        if (sourceRead) {
            if (isSourcePathOk(source)) {
                st.source = source;
            }
            else {
                warnInvalidSourcePath("source", ctx);
                ok = false;
            }
        }

        ok = readBool(_obj, "enabled", FieldOptions{}, st.enabled, ctx) and ok;

        QString monitorName;
        ok = readString(_obj, "monitor", FieldOptions{}, monitorName, ctx) and ok;
        if (!monitorName.isEmpty())
            st.monitor = monitorName;

        ok = readAnchors(_obj, st.hanchor, st.vanchor, ctx) and ok;

        ok = readDouble(_obj, "x", FieldOptions{}, st.x, ctx) and ok;
        ok = readDouble(_obj, "y", FieldOptions{}, st.y, ctx) and ok;

        if (_obj.contains("sizeMode")) {
            QString mode;
            if (!readString(_obj, "sizeMode", FieldOptions{}, mode, ctx)) {
                ok = false;
            }
            else if (auto parsed = enumFromString(kAllSizeModes, mode, sizeModeToString)) {
                st.sizeMode = *parsed;
            }
            else {
                warnInvalidValue("sizeMode", enumNames(kAllSizeModes, sizeModeToString), ctx);
                ok = false;
            }
        }

        if (st.sizeMode == SizeMode::Size) {
            ok = readDouble(_obj, "width", FieldOption::Positive, st.width, ctx) and ok;
            ok = readDouble(_obj, "height", FieldOption::Positive, st.height, ctx) and ok;
        }
        else {
            ok = readDouble(_obj, "scale", FieldOption::Positive, st.scale, ctx) and ok;
        }

        if (_obj.contains("layer")) {
            QString layer;
            if (!readString(_obj, "layer", FieldOptions{}, layer, ctx)) {
                ok = false;
            }
            else if (auto parsed = enumFromString(kAllLayers, layer, layerToString)) {
                st.layer = *parsed;
            }
            else {
                warnInvalidValue("layer", enumNames(kAllLayers, layerToString), ctx);
                ok = false;
            }
        }

        ok = readDouble(_obj, "rotation", FieldOptions{}, st.rotation, ctx) and ok;

        if (_obj.contains("opacity")) {
            double opacity;
            if (!readDouble(_obj, "opacity", FieldOptions{}, opacity, ctx)) {
                ok = false;
            }
            else if (opacity < 0 or opacity > 1) {
                st.opacity = std::clamp(opacity, 0.0, 1.0);
                warnClamped("opacity", opacity, ParseContext{ ctx.where, WarningEffect::ValueAdjusted, _warnings });
            }
            else {
                st.opacity = opacity;
            }
        }

        if (!ok)
            return std::nullopt;
        return st;
    }
} // namespace mrst