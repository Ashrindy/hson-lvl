#include "stage-manager.h"
#include "../app.h"
#include <hedgelib/io/hl_mem_stream.h>

void StageManager::loadStage(const Template::Config& config, const Template::Config::Stage& stage) {
    auto* app = Application::instance;
    auto& templateManager = app->templateManager;
    auto& textureStreamingManager = app->textureStreamingManager;
    auto& terrainManager = app->terrainManager;
    auto& objectManager = app->objectManager;

    loadedStage.loadTime.start();

    loadedStage.config = config;
    loadedStage.stage = stage;
    const std::filesystem::path gameFolder{ templateManager.selectedTemplate->getGameFolder() };
    if (config.ntspFolder)
        textureStreamingManager.registerPackageFolder(gameFolder / config.ntspFolder.value());
    terrainManager.loadTerrain(gameFolder / stage.terrainDirName);
    loadedStage.layers = objectManager.loadSets(gameFolder / stage.setdataDirName);
    
    if (config.startCameraObjectType != "")
        if (auto* startCameraObject = objectManager.getObjectByType(config.startCameraObjectType))
        if (auto* camera = app->cameraManager.mainCamera) {
            camera->setPosition(startCameraObject->getPosition());
            camera->setRotation(startCameraObject->getEulerAngles());
        }

    loadedStage.loadTime.end();
}

void StageManager::saveLoaded() {
    if (loadedStage.layers.size() == 0) return;

    auto* app = Application::instance;
    auto& templateManager = app->templateManager;
    auto& hsonTemplate = templateManager.selectedTemplate->hsonTemplate;
    auto& objectManager = app->objectManager;

    loadedStage.saveTime.start();

    std::unordered_set<std::filesystem::path> directories{};
    for (auto& layerName : loadedStage.layers) {
        auto& layer = objectManager.layers[layerName];
        auto file = IFile::getFile(layer.filepath);
        directories.insert(layer.filepath.parent_path());
        auto ext = file->getFileExtension();
        if (ext == ".gedit") {
            hl::mem_stream stream{};
            hl::hh::gedit::v3::save(layer.hson, hsonTemplate,
                hl::bina::endian_flag::little, stream, true);
            if (stream.get_size() < file->getFileSize())
                file->clear();
            file->write(stream.get_data(), stream.get_size());
        }
    }

    for (auto& directoryPath : directories) {
        auto directory = IDirectory::getDirectory(directoryPath);
        directory->saveDirectory();
    }

    loadedStage.saveTime.end();
}
