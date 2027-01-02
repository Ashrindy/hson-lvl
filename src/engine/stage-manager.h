#pragma once
#include "template-manager.h"
#include "object-manager.h"

class Stage {
public:
    Template::Config config;
    Template::Config::Stage stage;
    std::vector<std::string> layers{};
    TimeMeasure<> loadTime{};
    TimeMeasure<> saveTime{};
};

class StageManager {
public:
    Stage loadedStage{};

    void loadStage(const Template::Config& config, const Template::Config::Stage& stage);
    void saveLoaded();
};
