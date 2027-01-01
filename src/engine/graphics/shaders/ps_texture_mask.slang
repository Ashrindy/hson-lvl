import include.shared_structs;

[[vk::binding(1, 0)]]
Texture2D<float4> sTexture;
[[vk::binding(2, 0)]]
SamplerState sSampler;
[[vk::binding(3, 0)]]
Texture2D<float4> sMaskTexture;
[[vk::binding(4, 0)]]
SamplerState sMaskSampler;

[shader("pixel")]
float4 main(psInput input) : SV_Target {
    float4 textureColor = sTexture.Sample(sSampler, input.uv);
    float mask = sMaskTexture.Sample(sMaskSampler, input.uv).r;

    return lerp(textureColor, textureColor * input.color, mask);
}
