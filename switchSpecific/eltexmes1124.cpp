#include "eltexmes1124.h"

//   Vlan        Mac Address         Port       Type
// -------- --------------------- ---------- ----------
//    1       cc:9d:a2:05:4f:f2    gi1/0/1    dynamic
//    1       e4:5a:d4:a7:28:00       0         self
//   1710     00:1a:81:00:6e:17    gi1/0/1    dynamic

EltexMES1124::Port2Mac EltexMES1124::parseMacTable(const string& data) const {
    return parseSeparateFields(data, {2, 1}, 2);
}

EltexMES1124::string EltexMES1124::normalizeMAC(stringView mac) const {
    return mac.toString().toUpper();
}

EltexMES1124::EltexMES1124() : AbstractSwitchDriver("0") {}

// console> enable
// console# configure
// console(config)# interface range fastethernet 1/0/1-24
// console(config - if)# no description
// console(config - if)# exit
// console(config)# interface fastethernet 1/0/1
// console(config - if)# description Wawawawa
// console(config - if)# exit
// console(config)# exit
// console# write
// console# disable
// 