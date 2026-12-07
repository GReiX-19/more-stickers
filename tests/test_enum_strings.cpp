#include "sticker.cpp"
#include "enumNames.hpp"
#include <QSet>
#include <QStringList>
#include <array>
#include <QTest>

using namespace mrst;

class EnumStringsTest : public QObject {
    Q_OBJECT;

    template<class E, std::size_t N>
    static QString roundTripProblem(const std::array<E, N>& _all, QString(*_toString)(E)) {
        QSet<QString> seen;
        for (const E value : _all) {
            const QString text = _toString(value);
            if (text.isEmpty())
                return "enumerator " + QString::number(static_cast<int>(value)) + " has an empty string";
            if (seen.contains(text))
                return "duplicate string \"" + text + "\"";
            seen.insert(text);

            const auto back = enumFromString(_all, text, _toString);
            if (!back or *back != value)
                return "\"" + text + "\" does not parse back to the same value";
        }
        return QString{};
    }
    template<class E, std::size_t N>
    static QString coverageProblem(const std::array<E, N>& _all, QString(*_toString)(E)) {
        if (!_toString(static_cast<E>(N)).isEmpty())
            return "an enumerator beyond the kAll array has a string: the array is missing a value";
        return QString{};
    }

private slots:
    void sizeModeRoundTrip() {
        const QString problem = roundTripProblem(kAllSizeModes, sizeModeToString);
        QVERIFY2(problem.isEmpty(), qPrintable(problem));
    }
    void layerRoundTrip() {
        const QString problem = roundTripProblem(kAllLayers, layerToString);
        QVERIFY2(problem.isEmpty(), qPrintable(problem));
    }
    void hanchorRoundTrip() {
        const QString problem = roundTripProblem(kAllHAnchors, hanchorToString);
        QVERIFY2(problem.isEmpty(), qPrintable(problem));
    }
    void vanchorRoundTrip() {
        const QString problem = roundTripProblem(kAllVAnchors, vanchorToString);
        QVERIFY2(problem.isEmpty(), qPrintable(problem));
    }
    void arraysCoverEveryEnumerator() {
        QVERIFY2(coverageProblem(kAllSizeModes, sizeModeToString).isEmpty(),
            qPrintable(coverageProblem(kAllSizeModes, sizeModeToString)));
        QVERIFY2(coverageProblem(kAllLayers, layerToString).isEmpty(),
            qPrintable(coverageProblem(kAllLayers, layerToString)));
        QVERIFY2(coverageProblem(kAllHAnchors, hanchorToString).isEmpty(),
            qPrintable(coverageProblem(kAllHAnchors, hanchorToString)));
        QVERIFY2(coverageProblem(kAllVAnchors, vanchorToString).isEmpty(),
            qPrintable(coverageProblem(kAllVAnchors, vanchorToString)));
    }
    void exactStrings() {
        QCOMPARE(sizeModeToString(SizeMode::Size), "size");
        QCOMPARE(sizeModeToString(SizeMode::Scale), "scale");
        QCOMPARE(layerToString(Layer::Background), "background");
        QCOMPARE(layerToString(Layer::Bottom), "bottom");
        QCOMPARE(layerToString(Layer::Top), "top");
        QCOMPARE(layerToString(Layer::Overlay), "overlay");
        QCOMPARE(hanchorToString(HAnchor::Left), "left");
        QCOMPARE(hanchorToString(HAnchor::Right), "right");
        QCOMPARE(vanchorToString(VAnchor::Top), "top");
        QCOMPARE(vanchorToString(VAnchor::Bottom), "bottom");
    }
    void unknownStringsAreRejected() {
        QVERIFY(!enumFromString(kAllLayers, "Top", layerToString).has_value());
        QVERIFY(!enumFromString(kAllLayers, " top", layerToString).has_value());
        QVERIFY(!enumFromString(kAllLayers, "", layerToString).has_value());
        QVERIFY(!enumFromString(kAllSizeModes, "huge", sizeModeToString).has_value());
    }
    void namesFollowArrayOrder() {
        QCOMPARE(enumNames(kAllSizeModes, sizeModeToString), (QStringList{ "size", "scale" }));
        QCOMPARE(enumNames(kAllLayers, layerToString),
            (QStringList{ "background", "bottom", "top", "overlay" }));
        QCOMPARE(enumNames(kAllHAnchors, hanchorToString), (QStringList{ "left", "right" }));
        QCOMPARE(enumNames(kAllVAnchors, vanchorToString), (QStringList{ "top", "bottom" }));
    }
    void anchorNamesAreDisjoint() {
        const QStringList h = enumNames(kAllHAnchors, hanchorToString);
        for (const QString& name : enumNames(kAllVAnchors, vanchorToString))
            QVERIFY2(!h.contains(name), qPrintable(name));
    }
};

QTEST_APPLESS_MAIN(EnumStringsTest)
#include "test_enum_strings.moc"