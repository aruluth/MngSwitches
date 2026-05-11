#ifndef SNR_S2985G_H
#define SNR_S2985G_H

#include "AbstractSwitchDriver.h"

class SNR_S2985G : public AbstractSwitchDriver
{
private:
    string normalizeMAC(stringView mac) const override;
public:
    SNR_S2985G();
    Port2Mac parseMacTable(const string&) const override;
    // QString self = "CPU";
};

#endif // SNR_S2985G_H
