#include "pac-manager.h"
#include <hedgelib/archives/hl_pacx.h>
#include "../io/ifile.h"

void PACManager::registerPac(const std::filesystem::path& path) {
    if (pacs.contains(path)) return;

    hl::bina::ver version{};
    {
        auto pacFile = IFile::getFile(path);
        pacFile->skip(sizeof(unsigned int)); // Signature
        pacFile->read(&version, sizeof(hl::bina::ver));
    }

    auto& pac = pacs[path];
    if (version._major == '4') {
        if (version.rev == '3') pac.version = PAC::Version::V403;
        else if (version.rev == '5') pac.version = PAC::Version::V405;
    }
    pac.archive = hl::pacx::load(path);
    INFO_LOG("(PACManager) Successfully loaded PAC '%s'", path.string().c_str());
}
