import include.shared_structs;

struct instanceVsInput {
    vsInput vsInput;
    instanceBuffer instance;
};

[[vk::binding(0, 0)]]
ConstantBuffer<worldBuffer> worldData : register(b0);

[shader("vertex")]
vsOutput main(instanceVsInput input) {
    vsOutput output;
    instanceBuffer instance = input.instance;
    output.position = mul(worldData.projection, mul(worldData.view, mul(instance.world, float4(input.vsInput.position, 1.0))));
    output.uv = input.vsInput.uv;
    output.color = instance.color;
    return output;
}
