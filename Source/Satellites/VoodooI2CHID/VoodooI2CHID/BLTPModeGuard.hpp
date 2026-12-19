#pragma once
struct BLTPModeGuard {
    unsigned streak = 0;
    unsigned attempts = 0;
    unsigned long long last = 0, previous = 0;
    // I2C report length includes a two-byte prefix.
    bool observe(unsigned length, unsigned id, unsigned long long ns) {
        if (length == 32 && id == 4) attempts = 0;
        if (length != 7 || id != 1) { streak = 0; return false; }
        if (ns - previous > 250000000ULL) streak = 0;
        previous = ns;
        if (streak < 3) ++streak;
        if (streak < 3 || attempts >= 2 || (last && ns-last < 2000000000ULL)) return false;
        last = ns;
        ++attempts;
        streak = 0;
        return true;
    }
};
