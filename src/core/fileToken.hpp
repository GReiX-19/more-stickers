#pragma once

#include <QString>
#include <optional>

namespace mrst {
    struct FileToken {
        qint64 mtimeMs = 0;
        qint64 size = 0;

        bool operator==(const FileToken&) const = default;
    };

    std::optional<FileToken> fileToken(const QString& _path);
} // namespace mrst