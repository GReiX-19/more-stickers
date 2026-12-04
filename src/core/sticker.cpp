#include "sticker.hpp"
#include "json_read.hpp"
#include "json_warn.hpp"
#include "Warning.hpp"
#include <QDir>
#include <QJsonArray>
#include <QStringList>
#include <algorithm>

namespace mrst {
    namespace {
        std::optional<SizeMode> parseSizeMode(const QString& _mode) {
            if (_mode == "size")
                return SizeMode::Size;
            else if (_mode == "scale")
                return SizeMode::Scale;

            return std::nullopt;
        }
        std::optional<Layer> parseLayer(const QString& _layer) {
            if (_layer == "background")
                return Layer::Background;
            else if (_layer == "bottom")
                return Layer::Bottom;
            else if (_layer == "top")
                return Layer::Top;
            else if (_layer == "overlay")
                return Layer::Overlay;

            return std::nullopt;
        }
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

            QList<Edge> edges;
            for (const auto& elem : val.toArray()) {
                if (!elem.isString()) {
                    warnWrongType("anchors", "string", elem, _ctx);
                    return false;
                }
                const auto edge = parseEdge(elem.toString());
                if (!edge) {
                    warnInvalidValue("anchors", { "left","right","top","bottom" }, _ctx);
                    return false;
                }
                edges.append(*edge);
            }

            const auto horizontal = edges.count(Edge::Left) + edges.count(Edge::Right);
            const auto vertical = edges.count(Edge::Top) + edges.count(Edge::Bottom);
            if (horizontal > 1 or vertical > 1) {
                warnConflictingAnchors("anchors", _ctx);
                return false;
            }

            _h = edges.contains(Edge::Right) ? HAnchor::Right : HAnchor::Left;
            _v = edges.contains(Edge::Bottom) ? VAnchor::Bottom : VAnchor::Top;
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
            else if (auto parsed = parseSizeMode(mode)) {
                st.sizeMode = parsed.value();
            }
            else {
                warnInvalidValue("sizeMode", { "size", "scale" }, ctx);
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
            else if (auto parsed = parseLayer(layer)) {
                st.layer = parsed.value();
            }
            else {
                warnInvalidValue("layer", { "background", "bottom", "top", "overlay" }, ctx);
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