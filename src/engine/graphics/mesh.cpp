#include "mesh.h"
#include "graphics.h"
#include "helpers.h"

void MeshResource::init(const MeshDescription& description, RenderContext& renderContext) {
    vertices = description.vertices;
    vertexCount = description.vertexCount;
    vertexLayout = description.vertexLayout;
    transparent = description.enableAlphaBlending;
    
    vertexStride = description.vertexStride;
    if (vertexStride == -1)
        vertexStride = getStride(vertexLayout);

    inputSlots = description.inputSlots;
    if (inputSlots.size() == 0)
        inputSlots.emplace_back(0, vertexStride);

    const unsigned int verticesSize = vertexCount * vertexStride;
    vertexBuffer = createBuffer(renderContext, vertices, verticesSize);
    vertexBufferView = plume::RenderVertexBufferView{ { vertexBuffer.get() }, verticesSize };

    int positionOffset{ 0 };
    for (auto& element : vertexLayout) {
        if (strcmp(element.semanticName, "POSITION") == 0) {
            positionOffset = element.alignedByteOffset;
            break;
        }
    }

    aabb.calc(vertices, vertexCount, vertexStride, positionOffset);

    indices = description.indices;
    indexCount = description.indexCount;

    const unsigned int indicesSize = indexCount * sizeof(unsigned short);
    indexBuffer = createBuffer(renderContext, indices, indicesSize, true);
    indexBufferView = plume::RenderIndexBufferView{ { indexBuffer.get() }, indicesSize, plume::RenderFormat::R16_UINT };

    shaderResource = description.shaderResource;
    
    std::vector<plume::RenderInputSlot> finalInputSlots{};
    finalInputSlots.insert(finalInputSlots.end(), inputSlots.begin(), inputSlots.end());
    if (shaderResource->extraInputSlots.size() > 0)
        finalInputSlots.insert(finalInputSlots.end(), shaderResource->extraInputSlots.begin(), shaderResource->extraInputSlots.end());
    inputSlots = finalInputSlots;

    std::vector<plume::RenderInputElement> finalLayout{};
    for (auto& elem : shaderResource->mainElements) {
        for (auto& otherElem : vertexLayout) {
            if (strcmp(elem.semanticName, otherElem.semanticName) == 0 && elem.semanticIndex == otherElem.semanticIndex) {
                finalLayout.emplace_back(elem.semanticName, elem.semanticIndex, elem.location, otherElem.format, elem.slotIndex, otherElem.alignedByteOffset);
                break;
            }
        }
    }
    finalLayout.insert(finalLayout.end(), shaderResource->extraElements.begin(), shaderResource->extraElements.end());

    plume::RenderGraphicsPipelineDesc pipelineDesc{};
    pipelineDesc.inputSlots = inputSlots.data();
    pipelineDesc.inputSlotsCount = inputSlots.size();
    pipelineDesc.inputElements = finalLayout.data();
    pipelineDesc.inputElementsCount = finalLayout.size();
    pipelineDesc.pipelineLayout = shaderResource->pipelineLayout.get();
    pipelineDesc.vertexShader = shaderResource->vertexShader.get();
    pipelineDesc.pixelShader = shaderResource->pixelShader.get();
    pipelineDesc.renderTargetFormat[0] = plume::RenderFormat::B8G8R8A8_UNORM;
    pipelineDesc.renderTargetBlend[0] = description.enableAlphaBlending ? plume::RenderBlendDesc::AlphaBlend() : plume::RenderBlendDesc::Copy();
    pipelineDesc.renderTargetCount = 1;
    // Here, no one gets to choose the culling mode.. nvm.
    pipelineDesc.cullMode = description.enableBackCulling ? plume::RenderCullMode::BACK : plume::RenderCullMode::NONE;
    pipelineDesc.primitiveTopology = plume::RenderPrimitiveTopology::TRIANGLE_LIST;
    pipelineDesc.depthEnabled = description.depthWriting;
    pipelineDesc.depthFunction = plume::RenderComparisonFunction::LESS;
    pipelineDesc.depthWriteEnabled = description.depthWriting;
    pipelineDesc.depthTargetFormat = plume::RenderFormat::D32_FLOAT;
    pipelineDesc.depthClipEnabled = description.depthWriting;
    pipelineDesc.wireframe = description.wireframe;

    pipeline = renderContext.device->createGraphicsPipeline(pipelineDesc);

    for (auto& desc : shaderResource->descriptorDescs)
        descriptors.push_back(std::move(renderContext.device->createDescriptorSet(desc)));

    unsigned int textureIdx{ 0 };
    unsigned int samplerIdx{ 0 };
    unsigned int descriptorIdx{ 0 };
    textures = description.textures;
    for (auto& descSet : shaderResource->descriptorDescs) {
        for (unsigned int i = 0; i < descSet.descriptorRangesCount; i++) {
            auto& desc = descSet.descriptorRanges[i];
            if (desc.type == plume::RenderDescriptorRangeType::TEXTURE) {
                auto* texture = textures[textureIdx];
                descriptors[descriptorIdx]->setTexture(desc.binding, texture->texture.get(), plume::RenderTextureLayout::SHADER_READ, texture->textureView.get());
                textureIdx++;
            }
            else if (desc.type == plume::RenderDescriptorRangeType::SAMPLER) {
                auto* texture = textures[samplerIdx];
                descriptors[descriptorIdx]->setSampler(desc.binding, texture->sampler.get());
                samplerIdx++;
            }
        }
        descriptorIdx++;
    }
}

void MeshResource::shutdown() {
    pipeline.reset();
    vertexBuffer.reset();
    indexBuffer.reset();
}
