#pragma once

#include <QJsonObject>
#include <QList>
#include <QString>
#include <optional>
#include <array>

namespace mrst {
    enum class SizeMode {
        Size,
        Scale
    };
    inline QString sizeModeToString(SizeMode _mode) {
        switch (_mode) {
        case SizeMode::Scale: return "scale";
        case SizeMode::Size: return "size";
        }
        return QString{};
    }
    inline constexpr std::array kAllSizeModes{
        SizeMode::Size,
        SizeMode::Scale
    };
    enum class Layer {
        Background,
        Bottom,
        Top,
        Overlay
    };
    inline QString layerToString(Layer _layer) {
        switch (_layer) {
        case Layer::Background: return "background";
        case Layer::Bottom: return "bottom";
        case Layer::Top: return "top";
        case Layer::Overlay: return "overlay";
        }
        return QString{};
    }
    inline constexpr std::array kAllLayers{
        Layer::Background,
        Layer::Bottom,
        Layer::Top,
        Layer::Overlay
    };
    enum class HAnchor {
        Left,
        Right
    };
    inline QString hanchorToString(HAnchor _hanchor) {
        switch (_hanchor) {
        case HAnchor::Left: return "left";
        case HAnchor::Right: return "right";
        }
        return QString{};
    }
    inline constexpr std::array kAllHAnchors{
        HAnchor::Left,
        HAnchor::Right
    };
    enum class VAnchor {
        Top,
        Bottom
    };
    inline QString vanchorToString(VAnchor _vanchor) {
        switch (_vanchor) {
        case VAnchor::Top: return "top";
        case VAnchor::Bottom: return "bottom";
        }
        return QString{};
    }
    inline constexpr std::array kAllVAnchors{
        VAnchor::Top,
        VAnchor::Bottom
    };

    struct Sticker {
        std::optional<QString> monitor;
        QString id;
        QString source;
        QJsonObject raw;
        double x = 0, y = 0;
        double width = 200, height = 200;
        double scale = 1.0;
        double rotation = 0;
        double opacity = 1.0;
        SizeMode sizeMode = SizeMode::Size;
        Layer layer = Layer::Overlay;
        HAnchor hanchor = HAnchor::Left;
        VAnchor vanchor = VAnchor::Top;
        bool enabled = true;
    };

    struct Warning;

    std::optional<Sticker> parseSticker(const QJsonObject& _obj, qsizetype _index, QList<Warning>& _warnings);
} // namespace mrst