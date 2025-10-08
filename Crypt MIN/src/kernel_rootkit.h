#ifndef KERNEL_ROOTKIT_H
#define KERNEL_ROOTKIT_H

class KernelRootkit {
public:
    void initialize();
    void hideProcesses();
    void hideFiles();
    void hookSystemCalls();
    void loadDriver();
};

#endif // KERNEL_ROOTKIT_H