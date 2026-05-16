#ifndef ABSTRACTSWITCHDRIVER_H
#define ABSTRACTSWITCHDRIVER_H
#include <QStringView>
#include <QMap>

class AbstractSwitchDriver {
protected:
    using stringView = QStringView;

    using string = QString;

    using Port2Mac = QMap<string, QList<string>>;

    // data = header + info
    // we ignore vlans and types, only care for macs and ports, therefore
    // fieldIndexes is a pair of (port, mac) indexes in the table
    // returns map<port, mac[]>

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
            auto port = fields[fieldIndexes.first].toString();
            auto mac = fields[fieldIndexes.second];
            res[port].push_back(normalizeMAC(mac));
        }
        return res;
    }

    // i want my MACs to be in the same form: AB:CD:EF:12:34:56
    // the ones provided may be all lowercase
    // or have - instead of : as separators
    [[nodiscard]] virtual string normalizeMAC(stringView mac) const = 0;

    AbstractSwitchDriver(QString self) : self(self) {};

public:
    [[nodiscard]] virtual Port2Mac parseMacTable(
        const string& data) const = 0;
    [[nodiscard]] virtual string createDescUpdateScript(
        const QMap<string, string>& data,
        bool clearOld) const = 0;
    const QString self;

    ~AbstractSwitchDriver() = default;
};

#endif // ABSTRACTSWITCHDRIVER_H
