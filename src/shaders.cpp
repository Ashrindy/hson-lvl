#include "shaders.h"
#include <vs.h>
#include <instance_vs.h>
#include <ps.h>
#include <ps_texture.h>
#include <ps_texture_mask.h>

void registerShaders(Graphics& graphics) {
    plume::RenderDescriptorRange cbufferDesc{ plume::RenderDescriptorRangeType::CONSTANT_BUFFER, 0, 1 };
    graphics.registerShaderResource("basic", {
        .vertexShaderData = vs_shader,
        .vertexShaderSize = sizeof(vs_shader),
        .pixelShaderData = ps_shader,
        .pixelShaderSize = sizeof(ps_shader),
        .descriptorSetDescs = {
            { cbufferDesc }
        },
        .pushConstantDescs = {
            { 0, 0, 0, sizeof(ModelInstance), plume::RenderShaderStageFlag::VERTEX }
        },
        .mainElements = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT,   0, 0 },
            { "TEXCOORD", 0, 1, plume::RenderFormat::R32G32_FLOAT,      0, 12 }
        }
    });

    graphics.registerShaderResource("instance", {
        .vertexShaderData = instance_vs_shader,
        .vertexShaderSize = sizeof(instance_vs_shader),
        .pixelShaderData = ps_shader,
        .pixelShaderSize = sizeof(ps_shader),
        .descriptorSetDescs = {
            { cbufferDesc }
        },
        .pushConstantDescs = {
        },
        .extraInputSlots = {
            { 1, sizeof(ModelInstance), plume::RenderInputSlotClassification::PER_INSTANCE_DATA }
        },
        .mainElements = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT,   0, 0 },
            { "TEXCOORD", 0, 1, plume::RenderFormat::R32G32_FLOAT,      0, 12 }
        },
        .extraElements = {
            { "MAT41",    0, 2, plume::RenderFormat::R32G32B32A32_FLOAT, 1, 0                  },
            { "MAT42",    0, 3, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 4  },
            { "MAT43",    0, 4, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 8  },
            { "MAT44",    0, 5, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 12 },
            { "COLOR",    0, 6, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 16 }
        }
    });

    std::vector<plume::RenderDescriptorRange> textureDescriptorDescs{ 
        cbufferDesc, 
        { plume::RenderDescriptorRangeType::TEXTURE, 1, 1 },
        { plume::RenderDescriptorRangeType::SAMPLER, 2, 1 }
    };
    graphics.registerShaderResource("texture_basic", {
        .vertexShaderData = vs_shader,
        .vertexShaderSize = sizeof(vs_shader),
        .pixelShaderData = ps_texture_shader,
        .pixelShaderSize = sizeof(ps_texture_shader),
        .descriptorSetDescs = {
            textureDescriptorDescs
        },
        .pushConstantDescs = {
            { 0, 0, 0, sizeof(ModelInstance), plume::RenderShaderStageFlag::VERTEX }
        },
        .mainElements = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT,   0, 0 },
            { "TEXCOORD", 0, 1, plume::RenderFormat::R32G32_FLOAT,      0, 12 }
        }
    });

    graphics.registerShaderResource("texture_instance", {
        .vertexShaderData = instance_vs_shader,
        .vertexShaderSize = sizeof(instance_vs_shader),
        .pixelShaderData = ps_texture_shader,
        .pixelShaderSize = sizeof(ps_texture_shader),
        .descriptorSetDescs = {
            textureDescriptorDescs
        },
        .pushConstantDescs = {
        },
        .extraInputSlots = {
            { 1, sizeof(ModelInstance), plume::RenderInputSlotClassification::PER_INSTANCE_DATA }
        },
        .mainElements = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT,   0, 0 },
            { "TEXCOORD", 0, 1, plume::RenderFormat::R32G32_FLOAT,      0, 12 }
        },
        .extraElements = {
            { "MAT41",    0, 2, plume::RenderFormat::R32G32B32A32_FLOAT, 1, 0                  },
            { "MAT42",    0, 3, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 4  },
            { "MAT43",    0, 4, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 8  },
            { "MAT44",    0, 5, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 12 },
            { "COLOR",    0, 6, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 16 }
        }
    });

    std::vector<plume::RenderDescriptorRange> textureMaskDescriptorDescs{ 
        cbufferDesc, 
        { plume::RenderDescriptorRangeType::TEXTURE, 1, 1 },
        { plume::RenderDescriptorRangeType::SAMPLER, 2, 1 },
        { plume::RenderDescriptorRangeType::TEXTURE, 3, 1 },
        { plume::RenderDescriptorRangeType::SAMPLER, 4, 1 }
    };
    graphics.registerShaderResource("texture_mask_basic", {
        .vertexShaderData = vs_shader,
        .vertexShaderSize = sizeof(vs_shader),
        .pixelShaderData = ps_texture_mask_shader,
        .pixelShaderSize = sizeof(ps_texture_mask_shader),
        .descriptorSetDescs = {
            textureMaskDescriptorDescs
        },
        .pushConstantDescs = {
            { 0, 0, 0, sizeof(ModelInstance), plume::RenderShaderStageFlag::VERTEX }
        },
        .mainElements = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT,   0, 0 },
            { "TEXCOORD", 0, 1, plume::RenderFormat::R32G32_FLOAT,      0, 12 }
        }
    });

    graphics.registerShaderResource("texture_mask_instance", {
        .vertexShaderData = instance_vs_shader,
        .vertexShaderSize = sizeof(instance_vs_shader),
        .pixelShaderData = ps_texture_mask_shader,
        .pixelShaderSize = sizeof(ps_texture_mask_shader),
        .descriptorSetDescs = {
            textureMaskDescriptorDescs
        },
        .pushConstantDescs = {
        },
        .extraInputSlots = {
            { 1, sizeof(ModelInstance), plume::RenderInputSlotClassification::PER_INSTANCE_DATA }
        },
        .mainElements = {
            { "POSITION", 0, 0, plume::RenderFormat::R32G32B32_FLOAT,   0, 0 },
            { "TEXCOORD", 0, 1, plume::RenderFormat::R32G32_FLOAT,      0, 12 }
        },
        .extraElements = {
            { "MAT41",    0, 2, plume::RenderFormat::R32G32B32A32_FLOAT, 1, 0                  },
            { "MAT42",    0, 3, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 4  },
            { "MAT43",    0, 4, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 8  },
            { "MAT44",    0, 5, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 12 },
            { "COLOR",    0, 6, plume::RenderFormat::R32G32B32A32_FLOAT, 1, sizeof(float) * 16 }
        }
    });
}
