import include.shared_structs;

[[vk::binding(1, 0)]]
Texture2D<float4> sTexture;
[[vk::binding(2, 0)]]
SamplerState sSampler;

[shader("pixel")]
float4 main(psInput input) : SV_Target {
    return sTexture.Sample(sSampler, input.uv) * input.color;
}
