#include "fileToken.hpp"
#include "helpers.hpp"
#include <QTemporaryDir>
#include <QTest>

using namespace mrst;
using namespace tests;

class FileTokenTest : public QObject {
    Q_OBJECT;

private slots:
    void missingFile() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.filePath("a.png");

        auto res = fileToken(path);
        QVERIFY(!res.has_value());
    }
    void sameFileTwice() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.filePath("a.png");
        QVERIFY(writeFile(path, "image a"));

        auto res1 = fileToken(path);
        auto res2 = fileToken(path);
        QVERIFY(res1.has_value());
        QVERIFY(res2.has_value());
        QVERIFY(res1 == res2);
        QCOMPARE(res1->mtimeMs, res2->mtimeMs);
        QCOMPARE(res1->size, res2->size);
    }
    void changedFile() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.filePath("a.png");
        QVERIFY(writeFile(path, "image a"));

        auto res1 = fileToken(path);
        QVERIFY(res1.has_value());

        QVERIFY(writeFile(path, "image abcd"));

        auto res2 = fileToken(path);
        QVERIFY(res2.has_value());
        QVERIFY(res1 != res2);
        QVERIFY(res1->size != res2->size);
    }
    void notFile() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());

        auto res = fileToken(dir.path());
        QVERIFY(!res.has_value());
    }
};

QTEST_APPLESS_MAIN(FileTokenTest)
#include "test_file_token.moc"