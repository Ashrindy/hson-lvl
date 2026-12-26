import shared_structs;

struct cameraInfo {
    float3 cameraPosition;
    float4 frustumPlanes[6];
};

struct meshInfo {
    float3 aabbMin;
    float3 aabbMax;
};

struct lodInfo {
    uint indexCount;
    uint indexOffset;
};

struct drawCommand {
    uint indexCount;
    uint instanceCount;
    uint firstIndex;
    int vertexOffset;
    uint firstInstance;
};

struct modelInfo {
    uint instanceCount;
    uint lodCount;
    uint meshCount;
    bool isInstanced;
    Ptr<instanceBuffer> instances;
    Ptr<meshInfo> meshInfos;
    Ptr<lodInfo> lodInfos;
};

[[vk::binding(0, 0)]]
ConstantBuffer<cameraInfo> cameraInfoData;

[[vk::binding(1, 0)]]
StructuredBuffer<modelInfo> modelInfos;

[[vk::binding(2, 0)]]
StructuredBuffer<Ptr<drawCommand>> drawCommands;

bool frustumCheck(float4 pos, float radius) {
    for (int i = 0; i < 6; i++)
        if (dot(pos, cameraInfoData.frustumPlanes[i]) + radius < 0.0)
            return false;
    return true;
}

[shader("compute")]
[numthreads(8, 8, 16)]
void main(uint3 dispatchID : SV_DispatchThreadID) {
    uint modelIndex = dispatchID.x;
    uint meshIndex = dispatchID.y;
    uint instanceIndex = dispatchID.z;

    modelInfo mdlInfo = modelInfos[modelIndex];
    if (!mdlInfo.isInstanced || 
        instanceIndex >= mdlInfo.instanceCount || 
        meshIndex >= mdlInfo.meshCount ||
        !mdlInfo.instances || !mdlInfo.lodInfos || !mdlInfo.meshInfos)
        return;

    uint drawCommandIndex = meshIndex * mdlInfo.instanceCount + instanceIndex;

    float4x4 world = mdlInfo.instances[instanceIndex].world;
    float4 instancePos = float4(world[0][3], world[1][3], world[2][3], world[3][3]);
    if (frustumCheck(instancePos, 1.0)) {
        uint lodIndex = 0;
        float dist = distance(instancePos.xyz, cameraInfoData.cameraPosition);
        if (dist > 5.0)
            lodIndex = mdlInfo.lodCount - 1;
        lodInfo lodInfo = mdlInfo.lodInfos[meshIndex * mdlInfo.lodCount + lodIndex];
        if (lodInfo.indexCount == 0) {
            drawCommands[modelIndex][drawCommandIndex].instanceCount = 0;
            return;
        }
        drawCommands[modelIndex][drawCommandIndex].indexCount = lodInfo.indexCount;
        drawCommands[modelIndex][drawCommandIndex].instanceCount = 1;
        drawCommands[modelIndex][drawCommandIndex].firstIndex = lodInfo.indexOffset;
        drawCommands[modelIndex][drawCommandIndex].vertexOffset = 0;
        drawCommands[modelIndex][drawCommandIndex].firstInstance = instanceIndex;
    } else {
        drawCommands[modelIndex][drawCommandIndex].instanceCount = 0;
    }
}
