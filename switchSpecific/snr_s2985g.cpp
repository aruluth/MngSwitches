#include "snr_s2985g.h"

AbstractSwitchParser::Port2Mac SNR_S2985G::parseARP(const string & data) const
{
    auto res = parseSeparateFields(data, {4, 1}, 2);
    auto ports = res.keys();
    const string prefixToDelete = "Ethernet";
    for (auto& port : ports) {
        const auto mac = res.take(port);
        if (port.startsWith(prefixToDelete))
            port.slice(prefixToDelete.size());
        res[port] = mac;
    }
    return res;
}

SNR_S2985G::SNR_S2985G() : AbstractSwitchParser("CPU") {}
