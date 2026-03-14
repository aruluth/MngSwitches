#ifndef SNR_S2985G_H
#define SNR_S2985G_H

#include "AbstractSwitchParser.h"

class SNR_S2985G : public AbstractSwitchParser
{
private:
    string normalizeMAC(stringView mac) const override;
public:
    SNR_S2985G();
    Port2Mac parseARP(const string&) const override;
    // QString self = "CPU";
};

#endif // SNR_S2985G_H
