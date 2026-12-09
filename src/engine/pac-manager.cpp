#include "pac-manager.h"
#include <hedgelib/archives/hl_pacx.h>

void PACManager::registerPac(const std::filesystem::path& path) {
    if (pacs.contains(path)) return;

    auto& pac = pacs[path];
    pac.archive = hl::pacx::load(path);
    INFO_LOG("(PACManager) Successfully loaded PAC '%s'", path.string().c_str());
}
