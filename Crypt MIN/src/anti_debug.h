#ifndef ANTI_DEBUG_H
#define ANTI_DEBUG_H

class AntiDebug {
public:
    void checkForDebugger();
    void checkForVirtualization();
    void checkForSandbox();
    void obfuscateCode();
};

#endif // ANTI_DEBUG_H