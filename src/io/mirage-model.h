#pragma once
#include "../engine/graphics/mesh.h"
#include "../engine/graphics/model.h"
#include <hedgelib/models/hl_hh_model.h>
#include "ifile.h"

std::vector<std::vector<hl::hh::mirage::mesh_group>> loadMeshGroups(IFile* file);
std::vector<std::vector<MeshResource*>> loadMirageModel(const std::vector<std::vector<hl::hh::mirage::mesh_group>>& meshGroups, bool instanced, bool translucency);
Model* createMirageModel(const std::string& name, IFile* modelFile, const std::function<void(std::unordered_map<std::string, ModelInstance>&, Model*)>& instanceCreation, bool forceInstance = false);
Model* createMirageModel(const std::string& name, const std::function<void(std::unordered_map<std::string, ModelInstance>&, Model*)>& instanceCreation, bool forceInstance = false);
bool isTerrainModel(IFile* file);
