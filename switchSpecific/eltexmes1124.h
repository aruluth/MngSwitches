#ifndef ELTEXMES1124_H
#define ELTEXMES1124_H

#include "AbstractSwitchDriver.h"

class EltexMES1124: public AbstractSwitchDriver
{
private:
    string normalizeMAC(stringView sw) const override;
public:
    EltexMES1124();
    Port2Mac parseMacTable(const string& data) const override;
    string createDescUpdateScript(
        const QMap<string, string> &data,
        bool clearOld) const override;
};

#endif // ELTEXMES1124_H
