struct vsInput {
    float3 position : POSITION;
    float2 uv : TEXCOORD0;
};

struct vsOutput {
    float4 position : SV_Position;
    float2 uv : TEXCOORD0;
    float4 color : COLOR0;
};

typedef vsOutput psInput;

struct worldBuffer {
    float4x4 view;
    float4x4 projection;
};

struct instanceBuffer {
    float4x4 world;
    float4 color;
};
