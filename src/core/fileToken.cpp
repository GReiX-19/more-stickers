#include "fileToken.hpp"
#include <QFileInfo>

namespace mrst {
    std::optional<FileToken> fileToken(const QString& _path) {
        QFileInfo info(_path);
        if (!info.exists() or !info.isFile())
            return std::nullopt;

        return FileToken{
            .mtimeMs = info.lastModified().toMSecsSinceEpoch(),
            .size = info.size()
        };
    }
} // namespace mrst