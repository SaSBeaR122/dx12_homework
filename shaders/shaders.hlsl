cbuffer SceneCB : register(b0)
{
    float4x4 World;
    float4x4 View;
    float4x4 Projection;
    float4 LightDir;
    float4 LightColor;
    float4 CameraPos;
    float4 ObjectColor;
};

struct VSInput
{
    float3 Position : POSITION;
    float3 Normal   : NORMAL;
};

struct PSInput
{
    float4 Position : SV_POSITION;
    float3 WorldPos : TEXCOORD0;
    float3 Normal   : NORMAL;
};

PSInput VSMain(VSInput input)
{
    PSInput output;

    float4 worldPos = mul(float4(input.Position, 1.0f), World);
    float4 viewPos = mul(worldPos, View);
    output.Position = mul(viewPos, Projection);

    output.WorldPos = worldPos.xyz;
    output.Normal = normalize(mul(input.Normal, (float3x3)World));

    return output;
}

float4 PSMain(PSInput input) : SV_TARGET
{
    float3 N = normalize(input.Normal);
    float3 L = normalize(-LightDir.xyz);
    float3 V = normalize(CameraPos.xyz - input.WorldPos);
    float3 R = reflect(-L, N);

    // Ambient
    float3 ambient = 0.15f * ObjectColor.rgb;

    // Diffuse
    float diff = max(dot(N, L), 0.0f);
    float3 diffuse = diff * ObjectColor.rgb * LightColor.rgb;

    // Specular (Phong)
    float spec = pow(max(dot(V, R), 0.0f), 32.0f);
    float3 specular = 0.5f * spec * LightColor.rgb;

    float3 finalColor = ambient + diffuse + specular;
    return float4(finalColor, 1.0f);
}
