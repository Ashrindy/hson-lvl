#include "stage-manager.h"
#include "../app.h"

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
