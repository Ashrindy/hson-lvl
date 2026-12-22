#pragma once
#include "../pipeline.h"
#include "../compute.h"

struct MainCBuffer {
    glm::mat4x4 viewMat;
    glm::mat4x4 projMat;
};

struct MeshInfo {
    alignas(16) glm::vec3 aabbMax;
    alignas(16) glm::vec3 aabbMin;
};

struct LODInfo {
    uint32_t indexCount;
    uint32_t indexOffset;
};

struct InstanceOptimizationInfo {
    uint32_t instanceCount;
    uint32_t lodCount;
    uint32_t meshCount;
    alignas(16) glm::vec3 cameraPosition;
    Frustum frustum;
};

struct ModelDrawInfo {
    Model* model{ nullptr };
    std::unique_ptr<plume::RenderBuffer> meshInfoBuffer{};
    std::unique_ptr<plume::RenderBuffer> indexCountsBuffer{};
    std::unique_ptr<plume::RenderBuffer> drawCommandBuffers[FRAMES_IN_FLIGHT]{};
    std::unique_ptr<plume::RenderDescriptorSet> descriptorSets[FRAMES_IN_FLIGHT]{};

    inline ModelDrawInfo() = default;
    inline ModelDrawInfo(Model* model, RenderContext& context) : model{ model } { 
        initDescriptorSet(context);
    }
    void initDescriptorSet(RenderContext& context);
    void rebuild(RenderContext& context);
    void shutdown();
};

class BasicPipeline : public Pipeline, public GraphicsListener {
public:
    std::unique_ptr<plume::RenderBuffer> mainCBuffer;
    MainCBuffer* mappedGpuMemory{ nullptr };
    PipelineInfo prevPipelineInfo{};
    Compute computeShader{};
    std::vector<ModelDrawInfo> modelDrawInfos{};
    InstanceOptimizationInfo instanceOptimizationInfo{};
    /*std::unique_ptr<plume::RenderTexture> screenTex;
	std::unique_ptr<plume::RenderTexture> screenDTex;
	std::unique_ptr<plume::RenderTextureView> screenDTexView;
	std::unique_ptr<plume::RenderFramebuffer> screenFb;
    std::unique_ptr<plume::RenderDescriptorSet> screenDs;
    unsigned int width{ 1280 }, height{ 720 };*/

    virtual void init(RenderContext& context) override;
    virtual void render(RenderContext& context) override;
    //virtual void execute(RenderContext& context) override;
    virtual void shutdown() override;
    virtual void meshResourceAdded(MeshResource* meshResource) override;
    virtual void modelResourceAdded(Model* modelResource) override;
    virtual const char* getName() const { return "BasicPipeline"; }
    //void resize(unsigned int width, unsigned int height, RenderContext& context);
};
