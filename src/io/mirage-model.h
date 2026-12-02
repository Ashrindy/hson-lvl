#pragma once
#include "../engine/graphics/mesh.h"
#include <hedgelib/models/hl_hh_model.h>
#include "ifile.h"

std::vector<MeshResource*> loadMirageModel(const std::vector<hl::hh::mirage::mesh_group>& meshGroups, bool instanced);
bool isTerrainModel(IFile* file);
