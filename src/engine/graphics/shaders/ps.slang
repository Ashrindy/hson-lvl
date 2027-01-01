import include.shared_structs;

[shader("pixel")]
float4 main(psInput input) : SV_Target {
    return input.color;
}
