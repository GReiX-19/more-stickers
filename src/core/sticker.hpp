#pragma once

#include <QJsonObject>
#include <QList>
#include <QString>
#include <optional>

namespace mrst {
    enum class SizeMode {
        Size,
        Scale
    };
    enum class Layer {
        Background,
        Bottom,
        Top,
        Overlay
    };
    enum class HAnchor {
        Left,
        Right
    };
    enum class VAnchor {
        Top,
        Bottom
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