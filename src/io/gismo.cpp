#include "gismo.h"

void Gismo::init(IFile* file) {
    if (!file) {
        WARNING_LOG("(Gismo) Failed to load '%s'", file->getName().c_str());
        return;
    }

    fileData = file->getFileData();
    data = hl::bina::fix64<gismo::GismoDesign>(fileData.data(), fileData.size());
}
