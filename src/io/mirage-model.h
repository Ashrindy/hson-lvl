#pragma once
#include "../engine/graphics/mesh.h"
#include <hedgelib/models/hl_hh_model.h>

std::vector<MeshResource*> loadMirageTerrainModel(hl::hh::mirage::terrain_model& terrainModel, ShaderResource* shader);
