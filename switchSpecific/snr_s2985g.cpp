#include "snr_s2985g.h"


// Vlan Mac Address                 Type    Creator   Ports
// ---- --------------------------- ------- -------------------------------------
// 1    cc-9d-a2-14-2a-00           DYNAMIC Hardware Ethernet1/0/23
// 287  f8-f0-82-7d-05-a0           STATIC  System   CPU
// 1710 00-1a-81-00-6e-17           DYNAMIC Hardware Ethernet1/0/25

SNR_S2985G::Port2Mac SNR_S2985G::parseMacTable(const string & data) const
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

SNR_S2985G::string SNR_S2985G::normalizeMAC(stringView mac) const {
    auto res = mac.toString();
    res = res.toUpper();
    res.replace('-', ':');
    return res;
}

SNR_S2985G::SNR_S2985G() : AbstractSwitchDriver("CPU") {}

AbstractSwitchDriver::string SNR_S2985G::createDescUpdateScript(const QMap<string, string> &data, bool clearOld) const
{
    QStringList sl;
    sl << "enable" << "configure";
    if (clearOld)
        sl << "interface ethernet 1/0/1-24"
           << "no description"
           << "exit";
    for (auto i = data.begin(); i != data.end(); i++) {
        auto port = i.key(); port.slice(2);
        auto desc = i.value(); desc.truncate(80);
        auto interfaceCmd = QString("interface ethernet %0").arg(port);
        auto setDesc = QString("description %0").arg(desc);
        sl << interfaceCmd << setDesc << "exit";
    }
    sl << "exit" << "write" << "disable";

    return sl.join("\n");
}


// console> enable
// console# configure
// console(config)# interface ethernet 1/0/1-24
// console(config - if)# no description
// console(config - if)# exit
// console(config)# interface ethernet 1/0/1
// console(config - if)# description Wawawawa
// console(config - if)# exit
// console(config)# exit
// console# write
// console# disable
// 