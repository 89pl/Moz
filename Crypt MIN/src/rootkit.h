#ifndef ROOTKIT_H
#define ROOTKIT_H

class Rootkit {
public:
    void hideProcess();
    void hideFile(const std::string& filePath);
};

#endif // ROOTKIT_H