import shared_structs;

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

[[vk::binding(0, 0)]]
StructuredBuffer<instanceBuffer> instances;

[[vk::binding(1, 0)]]
StructuredBuffer<meshInfo> meshInfos;

[[vk::binding(2, 0)]]
StructuredBuffer<lodInfo> lodInfos;

[[vk::binding(3, 0)]]
RWStructuredBuffer<drawCommand> drawCommands;

struct modelInfo {
    uint instanceCount;
    uint lodCount;
    uint meshCount;
    float3 cameraPosition;
    float4 frustumPlanes[6];
};

[[vk::push_constant]]
ConstantBuffer<modelInfo> modelInfoData;

bool frustumCheck(float4 pos, float radius) {
    for (int i = 0; i < 6; i++)
        if (dot(pos, modelInfoData.frustumPlanes[i]) + radius < 0.0)
            return false;
    return true;
}

[shader("compute")]
[numthreads(1, 32, 1)]
void main(uint3 dispatchID : SV_DispatchThreadID) {
    uint meshIndex = dispatchID.x;
    uint instanceIndex = dispatchID.y;

    if (instanceIndex >= modelInfoData.instanceCount)
        return;

    uint drawCommandIndex = meshIndex * modelInfoData.instanceCount + instanceIndex;

    float4x4 world = instances[instanceIndex].world;
    float4 instancePos = float4(world[0][3], world[1][3], world[2][3], world[3][3]);
    if (frustumCheck(instancePos, 1.0)) {
        uint lodIndex = 0;
        float dist = distance(instancePos.xyz, modelInfoData.cameraPosition);
        if (dist > 5.0)
            lodIndex = modelInfoData.lodCount - 1;
        lodInfo lodInfo = lodInfos[meshIndex * modelInfoData.lodCount + lodIndex];
        drawCommands[drawCommandIndex].indexCount = lodInfo.indexCount;
        drawCommands[drawCommandIndex].instanceCount = 1;
        drawCommands[drawCommandIndex].firstIndex = lodInfo.indexOffset;
        drawCommands[drawCommandIndex].vertexOffset = 0;
        drawCommands[drawCommandIndex].firstInstance = instanceIndex;
    } else {
        drawCommands[drawCommandIndex].instanceCount = 0;
    }
}
