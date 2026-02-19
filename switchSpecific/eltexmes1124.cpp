#include "eltexmes1124.h"

EltexMES1124::Port2Mac EltexMES1124::parseARP(const string& data) const {
    return parseSeparateFields(data, {2, 1}, 2);
}

EltexMES1124::EltexMES1124() : AbstractSwitchParser("0") {}
