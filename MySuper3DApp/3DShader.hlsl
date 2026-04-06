cbuffer ConstantBuffer : register(b0)
{
    matrix WorldViewProj;
}

struct VS_IN
{
    float3 pos : POSITION;
    float4 color : COLOR;
};

struct PS_IN
{
    float4 pos : SV_POSITION;
    float4 color : COLOR;
};

PS_IN VSMain(VS_IN input)
{
    PS_IN output;
    output.pos = mul(float4(input.pos, 1.0f), WorldViewProj);
    output.color = input.color;
    return output;
}

float4 PSMain(PS_IN input) : SV_Target
{
    return input.color;
}