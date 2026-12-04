#include "sticker.hpp"
#include "Warning.hpp"
#include <QStringList>
#include <QJsonArray>
#include <QtTest>

using namespace mrst;

class ParseStickerTest : public QObject {
    Q_OBJECT;

private slots:
    void happyPath() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "x", 123 },{ "y", 456 } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->id, "a");
        QCOMPARE(st->source, "a.png");
        QCOMPARE(st->x, 123);
        QCOMPARE(st->y, 456);
    }
    void missingRequiredField() {
        QJsonObject obj{ { "source", "a.png" } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "id");
        QCOMPARE(lw[0].kind, Warning::Kind::Missing);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
        QCOMPARE(lw[0].message, "is a required value");
    }
    void wrongType() {
        QJsonObject obj{ { "id", 123 },{ "source", "a.png" },{ "x", "456" } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 2);
        QCOMPARE(lw[0].key, "id");
        QCOMPARE(lw[0].kind, Warning::Kind::WrongType);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
        QCOMPARE(lw[1].key, "x");
        QCOMPARE(lw[1].kind, Warning::Kind::WrongType);
        QCOMPARE(lw[1].effect, WarningEffect::StickerSkipped);
    }
    void nonEmptyProps() {
        QJsonObject obj{ { "id", "" },{ "source", "" } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 2);
        QCOMPARE(lw[0].key, "id");
        QCOMPARE(lw[0].kind, Warning::Kind::Empty);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
        QCOMPARE(lw[1].key, "source");
        QCOMPARE(lw[1].kind, Warning::Kind::Empty);
        QCOMPARE(lw[1].effect, WarningEffect::StickerSkipped);
    }
    void optionalFields() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->id, "a");
        QCOMPARE(st->source, "a.png");
        QCOMPARE(st->enabled, true);
        QCOMPARE(st->monitor, std::nullopt);
        QCOMPARE(st->hanchor, HAnchor::Left);
        QCOMPARE(st->vanchor, VAnchor::Top);
        QCOMPARE(st->x, 0);
        QCOMPARE(st->y, 0);
        QCOMPARE(st->sizeMode, SizeMode::Size);
        QCOMPARE(st->layer, Layer::Overlay);
        QCOMPARE(st->width, 200);
        QCOMPARE(st->height, 200);
        QCOMPARE(st->scale, 1.0);
        QCOMPARE(st->rotation, 0);
        QCOMPARE(st->opacity, 1);
    }
    void enabledBoolCheck() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "enabled", false } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->enabled, false);
    }
    void wrongTypeEnabled() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "enabled", "yes" } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "enabled");
        QCOMPARE(lw[0].kind, Warning::Kind::WrongType);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
    }
    void emptyMonitorName() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "monitor", "" } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->monitor, std::nullopt);
    }
    void wrongTypeMonitor() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "monitor", 5 } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "monitor");
        QCOMPARE(lw[0].kind, Warning::Kind::WrongType);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
    }
    void emptyAnchors() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "anchors", QJsonArray{} } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->hanchor, HAnchor::Left);
        QCOMPARE(st->vanchor, VAnchor::Top);
    }
    void validAnchors_data() {
        QTest::addColumn<QStringList>("anchors");
        QTest::addColumn<HAnchor>("hanchor");
        QTest::addColumn<VAnchor>("vanchor");

        QTest::newRow("left") << QStringList{ "left" } << HAnchor::Left << VAnchor::Top;
        QTest::newRow("top") << QStringList{ "top" } << HAnchor::Left << VAnchor::Top;
        QTest::newRow("right") << QStringList{ "right" } << HAnchor::Right << VAnchor::Top;
        QTest::newRow("bottom") << QStringList{ "bottom" } << HAnchor::Left << VAnchor::Bottom;
        QTest::newRow("right and bottom") << QStringList{ "right", "bottom" } << HAnchor::Right << VAnchor::Bottom;
        QTest::newRow("bottom and right") << QStringList{ "bottom", "right" } << HAnchor::Right << VAnchor::Bottom;
        QTest::newRow("left and top") << QStringList{ "left", "top" } << HAnchor::Left << VAnchor::Top;
    }
    void validAnchors() {
        QFETCH(QStringList, anchors);
        QFETCH(HAnchor, hanchor);
        QFETCH(VAnchor, vanchor);

        QJsonObject obj{ { "id", "a" },{ "source","a.png" },
            { "anchors", QJsonArray::fromStringList(anchors) } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->hanchor, hanchor);
        QCOMPARE(st->vanchor, vanchor);
    }
    void wrongTypeAnchors() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "anchors", "right" } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "anchors");
        QCOMPARE(lw[0].kind, Warning::Kind::WrongType);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
    }
    void nullAnchors() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "anchors", QJsonValue::Null } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "anchors");
        QCOMPARE(lw[0].kind, Warning::Kind::WrongType);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
    }
    void wrongTypeAnchorElement() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "anchors", QJsonArray{ 5 } } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "anchors");
        QCOMPARE(lw[0].kind, Warning::Kind::WrongType);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
    }
    void unknownAnchorValue() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },
            { "anchors", QJsonArray{ "banana" } } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "anchors");
        QCOMPARE(lw[0].kind, Warning::Kind::InvalidValue);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
    }
    void caseSensetiveAnchorValue() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },
            { "anchors", QJsonArray{ "Right" } } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "anchors");
        QCOMPARE(lw[0].kind, Warning::Kind::InvalidValue);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
        QVERIFY(lw[0].message.contains("must be only"));
    }
    void conflictAnchors_data() {
        QTest::addColumn<QStringList>("anchors");

        QTest::newRow("left and left") << QStringList{ "left", "left" };
        QTest::newRow("left and right") << QStringList{ "left", "right" };
        QTest::newRow("bottom and bottom") << QStringList{ "bottom", "bottom" };
        QTest::newRow("top and bottom") << QStringList{ "top", "bottom" };
    }
    void conflictAnchors() {
        QFETCH(QStringList, anchors);

        QJsonObject obj{ { "id", "a" },{ "source","a.png" },
            { "anchors", QJsonArray::fromStringList(anchors) } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "anchors");
        QCOMPARE(lw[0].kind, Warning::Kind::InvalidValue);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
        QVERIFY(lw[0].message.contains("must not contain two edges on the same axis"));
    }
    void unknownBeforeConflict() {
        QJsonObject obj{ { "id", "a" },{ "source","a.png" },
            { "anchors",QJsonArray{ "right", "right", "banana" } } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "anchors");
        QCOMPARE(lw[0].kind, Warning::Kind::InvalidValue);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
        QVERIFY(lw[0].message.contains("must be only"));
    }
    void rightTypeSizeMode() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "sizeMode", "scale" } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->sizeMode, SizeMode::Scale);
    }
    void wrongTypeSizeMode() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "sizeMode", 5 } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "sizeMode");
        QCOMPARE(lw[0].kind, Warning::Kind::WrongType);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
    }
    void invalidValueSizeMode() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "sizeMode", "huge" } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "sizeMode");
        QCOMPARE(lw[0].kind, Warning::Kind::InvalidValue);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
    }
    void skipWrongScaleIfSizeModeSize() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "scale", -3 } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->sizeMode, SizeMode::Size);
    }
    void rightTypeLayer() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "layer", "top" } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->layer, Layer::Top);
    }
    void wrongTypeLayer() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "layer", 5 } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "layer");
        QCOMPARE(lw[0].kind, Warning::Kind::WrongType);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
    }
    void invalidValueLayer() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "layer", "above_all" } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "layer");
        QCOMPARE(lw[0].kind, Warning::Kind::InvalidValue);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
    }
    void outOfRangeWidthHeight() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "width", -10 },{ "height", 0 } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 2);
        QCOMPARE(lw[0].key, "width");
        QCOMPARE(lw[0].kind, Warning::Kind::OutOfRange);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
        QCOMPARE(lw[1].key, "height");
        QCOMPARE(lw[1].kind, Warning::Kind::OutOfRange);
        QCOMPARE(lw[1].effect, WarningEffect::StickerSkipped);
    }
    void correctWidthHeight() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "width", 300 },{ "height", 400 } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->width, 300);
        QCOMPARE(st->height, 400);
    }
    void outOfRangeScale() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "sizeMode", "scale" },{ "scale", -10 } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "scale");
        QCOMPARE(lw[0].kind, Warning::Kind::OutOfRange);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
    }
    void wrongTypeSize() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "width", "wide" } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "width");
        QCOMPARE(lw[0].kind, Warning::Kind::WrongType);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
    }
    void correctScaleAndDefaultSizes() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "sizeMode", "scale" },{ "scale", 2 },
            { "width", 500 },{ "height", 150 } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->scale, 2);
        QCOMPARE(st->width, 200);
        QCOMPARE(st->height, 200);
    }
    void clampOpacity() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "opacity", 20 } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(st->opacity, 1);
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "opacity");
        QCOMPARE(lw[0].kind, Warning::Kind::Clamped);
        QCOMPARE(lw[0].effect, WarningEffect::ValueAdjusted);
    }
    void correctOpacity() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "opacity", 0.5 } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->opacity, 0.5);
    }
    void wrongTypeOpacity() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "opacity", "high" } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "opacity");
        QCOMPARE(lw[0].kind, Warning::Kind::WrongType);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
    }
    void correctRotation() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "rotation", 45 } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->rotation, 45);
    }
    void unknownKeyStays() {
        QJsonObject obj{ { "id", "a" },{ "source", "a.png" },{ "depth", 20 } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->raw.contains("depth"), true);
    }
    void invalidSourcePaths_data() {
        QTest::addColumn<QString>("source");

        QTest::newRow("a/../../x.png") << "a/../../x.png";
        QTest::newRow("a/..") << "a/..";
        QTest::newRow("/etc/passwd") << "/etc/passwd";
        QTest::newRow(":/x.png") << ":/x.png";
        QTest::newRow("..") << "..";
        QTest::newRow("../x.png") << "../x.png";
        QTest::newRow(".") << ".";
    }
    void invalidSourcePaths() {
        QFETCH(QString, source);

        QJsonObject obj{ { "id", "a" },{ "source", source } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 1);
        QCOMPARE(lw[0].key, "source");
        QCOMPARE(lw[0].kind, Warning::Kind::InvalidValue);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
    }
    void validSourcePaths_data() {
        QTest::addColumn<QString>("source");

        QTest::newRow("a.png") << "a.png";
        QTest::newRow("sub/../a.png") << "sub/../a.png";
        QTest::newRow("..hidden.png") << "..hidden.png";
        QTest::newRow("./a.png") << "./a.png";
        QTest::newRow("sub/a.png") << "sub/a.png";
        QTest::newRow("a..b.png") << "a..b.png";
    }
    void validSourcePaths() {
        QFETCH(QString, source);

        QJsonObject obj{ { "id", "a" },{ "source", source } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(st.has_value());
        QCOMPARE(lw.size(), 0);
        QCOMPARE(st->source, source);
    }
    void wrongIdAndSource() {
        QJsonObject obj{ { "id", 123 },{ "source", ":/x.png" } };
        QList<Warning> lw;
        auto st = parseSticker(obj, 0, lw);

        QVERIFY(!st.has_value());
        QCOMPARE(lw.size(), 2);
        QCOMPARE(lw[0].key, "id");
        QCOMPARE(lw[0].kind, Warning::Kind::WrongType);
        QCOMPARE(lw[0].effect, WarningEffect::StickerSkipped);
        QCOMPARE(lw[1].key, "source");
        QCOMPARE(lw[1].kind, Warning::Kind::InvalidValue);
        QCOMPARE(lw[1].effect, WarningEffect::StickerSkipped);
    }
};

QTEST_APPLESS_MAIN(ParseStickerTest)
#include "test_parse_sticker.moc"