import include.shared_structs;

struct modelParam {
    float4x4 world;
};

[[vk::binding(0, 0)]]
ConstantBuffer<worldBuffer> worldData : register(b0);
[[vk::push_constant]]
ConstantBuffer<modelParam> modelParamData;

[shader("vertex")]
vsOutput main(vsInput input) {
    vsOutput output;
    output.position = mul(worldData.projection, mul(worldData.view, mul(modelParamData.world, float4(input.position, 1.0))));
    output.uv = input.uv;
    output.color = { 1, 1, 1, 1 };
    return output;
}
