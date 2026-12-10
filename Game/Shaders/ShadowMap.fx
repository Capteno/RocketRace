cbuffer Params
{
	float4x4 matLightWorldViewProj; // la matrice totale
}

struct VSOutput
{
	float4 Pos : SV_Position;
};

Texture2D sourceTexture; // masque du projecteur (passe 3)
SamplerState linearClamp; // l’état de sampling 

VSOutput ShadowMapVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 uv : TEXCOORD)
{
	VSOutput output = (VSOutput) 0;
    
	output.Pos = mul(Pos, matLightWorldViewProj);

	return output;
}

void ShadowMapSpotPS(VSOutput vs)
{
	float2 fragPos = vs.Pos.xy;
	fragPos = fragPos / 2048.0f;
    
	fragPos = fragPos * 2.0f - 1.0f;

	float distance = length(fragPos);
    
	clip(1.0 - distance);
}

void ShadowMapProjPS(VSOutput vs)
{
	float2 fragPos = vs.Pos.xy;
	fragPos = fragPos / 2048.0f;
    
	float4 color = sourceTexture.Sample(linearClamp, fragPos);
    
	bool mask = color.r <= 0.0f;
	if (!mask)
		clip(-1);
}

technique11 ShadowMap
{
	pass Directional
	{
		SetVertexShader(CompileShader(vs_5_0, ShadowMapVS()));
		SetPixelShader(NULL); // profondeur seule : aucun pixel shader
	}
	pass Spot
	{
		SetVertexShader(CompileShader(vs_5_0, ShadowMapVS()));
		SetPixelShader(CompileShader(ps_5_0, ShadowMapSpotPS()));
	}
	pass Projector
	{
		SetVertexShader(CompileShader(vs_5_0, ShadowMapVS()));
		SetPixelShader(CompileShader(ps_5_0, ShadowMapProjPS()));
	}
}