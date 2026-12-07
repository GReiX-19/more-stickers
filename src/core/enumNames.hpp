#pragma once

#include <QString>
#include <QStringList>
#include <optional>
#include <array>

namespace mrst {
    template<class E, std::size_t N>
    std::optional<E> enumFromString(const std::array<E, N>& _all, const QString& _text, QString(*_toString)(E)) {
        for (const E value : _all)
            if (_toString(value) == _text)
                return value;
        return std::nullopt;
    }

    template<class E, std::size_t N>
    QStringList enumNames(const std::array<E, N>& _all, QString(*_toString)(E)) {
        QStringList names;
        for (const E value : _all)
            names.append(_toString(value));
        return names;
    }
} // namespace mrst