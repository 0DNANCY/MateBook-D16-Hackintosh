#pragma once
// The BLTP7840 single-frame report describes all five contacts.
static inline bool useBLTP7840Collections(unsigned vendor, unsigned product,
                                         unsigned fingers, unsigned styli,
                                         unsigned report, unsigned usage) {
    return vendor == 0x347d && product == 0x7840 && fingers == 5 &&
           styli == 0 && report == 2 && usage == 5;
}
