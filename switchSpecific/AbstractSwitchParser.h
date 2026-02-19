#ifndef ABSTRACTSWITCHPARSER_H
#define ABSTRACTSWITCHPARSER_H
#include <QStringView>
#include <QMap>
#include <utility>

class AbstractSwitchParser {
protected:
    using stringView = QStringView;

    using string = QString;

    using Port2Mac = QMap<stringView, QList<QStringView>>;

    // std::map<std::string_view, std::vector<std::string_view>>;

    [[nodiscard]] Port2Mac parseSeparateFields(
            stringView data,
            std::pair<int, int> fieldIndexes,
            int skipHeaderLines = 0) const {
        Port2Mac res;
        auto lines = data.tokenize(QChar('\n'), Qt::SkipEmptyParts);
        auto lineIt = lines.begin();

        while (skipHeaderLines--) ++lineIt;

        for (; lineIt != lines.end(); ++lineIt) {
            auto fields = lineIt->tokenize(QChar(' '), Qt::SkipEmptyParts).toContainer();
            res[fields[fieldIndexes.first]].push_back(fields[fieldIndexes.second]);
        }
        return res;
    }
public:
    AbstractSwitchParser(QString self) : self(std::move(self)) {};
    [[nodiscard]] virtual Port2Mac parseARP(const string& data) const = 0;
    const QString self;
    AbstractSwitchParser() = default;
    ~AbstractSwitchParser() = default;
};

#endif // ABSTRACTSWITCHPARSER_H
