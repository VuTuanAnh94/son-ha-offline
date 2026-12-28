#ifndef SAVE_TRANSFER_BRIDGE_H
#define SAVE_TRANSFER_BRIDGE_H

#include <string>

class SaveTransferBridge {
public:
    static void exportSave();
    static void importSave();
    static bool importSaveFromTemporaryFile(const std::string& temporaryPath);
};

#endif
