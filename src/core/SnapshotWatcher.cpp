#include "SnapshotWatcher.hpp"
#include <QFileInfo>
#include <QDir>
#include <QDirListing>

namespace mrst {
    namespace {
        QSet<QString> stickerWatchPaths(const Snapshot& _snap, const QString& _stickersDir) {
            QSet<QString> stPaths;
            using Flag = QDirListing::IteratorFlag;
            const auto flags = Flag::DirsOnly | Flag::Recursive |
                Flag::IncludeHidden | Flag::FollowDirSymlinks;

            for (const auto& entry : QDirListing(_stickersDir, flags))
                stPaths.insert(QDir::cleanPath(entry.absoluteFilePath()));
            for (const auto& st : _snap.stickers)
                stPaths.insert(QDir::cleanPath(st.path));

            return stPaths;
        }
    }
    SnapshotWatcher::SnapshotWatcher(AppPaths _paths, int _debounceMs, QObject* _parent)
        : QObject(_parent), m_paths(std::move(_paths)) {
        m_debounce.setInterval(_debounceMs);
        m_debounce.setSingleShot(true);

        connect(&m_watcher, &QFileSystemWatcher::fileChanged, this, &SnapshotWatcher::onWatchEvent);
        connect(&m_watcher, &QFileSystemWatcher::directoryChanged, this, &SnapshotWatcher::onWatchEvent);
        connect(&m_debounce, &QTimer::timeout, this, &SnapshotWatcher::reload);
    }

    void SnapshotWatcher::start() {
        reload();
    }

    void SnapshotWatcher::onWatchEvent() {
        m_debounce.start();
    }
    void SnapshotWatcher::reload() {
        rearmWatches();
        auto res = loadSnapshot(m_paths);

        moveProfileWatch(res);
        moveStickerWatches(res);

        const bool snapshotDiffers = !m_lastEmitted or *m_lastEmitted != res.snapshot;
        const bool warningsDiffer = m_lastWarnings != res.warnings;

        m_current = std::move(res);
        if (snapshotDiffers) {
            m_lastEmitted = m_current.snapshot;
            emit snapshotChanged();
        }
        if (warningsDiffer) {
            m_lastWarnings = m_current.warnings;
            emit warningsChanged();
        }
    }
    void SnapshotWatcher::rearmWatches() {
        QStringList paths{ m_paths.configDir, m_paths.profilesDir(),
            m_paths.stateFile(), m_paths.stickersDir() };

        paths.append(m_watchedStickerPaths.values());
        if (m_watchedProfile)
            paths.append(*m_watchedProfile);

        m_watcher.addPaths(paths);
    }
    void SnapshotWatcher::moveProfileWatch(SnapshotResult& _res) {
        if (_res.profilePath != m_watchedProfile) {
            if (m_watchedProfile)
                m_watcher.removePath(*m_watchedProfile);

            m_watchedProfile = _res.profilePath;

            if (m_watchedProfile)
                m_watcher.addPath(*m_watchedProfile);

            _res = loadSnapshot(m_paths);
        }
    }
    void SnapshotWatcher::moveStickerWatches(SnapshotResult& _res) {
        const auto wanted = stickerWatchPaths(_res.snapshot, m_paths.stickersDir());
        if (wanted == m_watchedStickerPaths)
            return;

        const auto stale = m_watchedStickerPaths - wanted;
        if (!stale.isEmpty())
            m_watcher.removePaths(stale.values());

        m_watchedStickerPaths = wanted;
        m_watcher.addPaths(wanted.values());
        _res = loadSnapshot(m_paths);
    }
} // namespace mrst