cbuffer Params
{
	float4x4 matLightWorldViewProj; // la matrice totale
}

struct VSOutput
{
	float4 Pos : SV_Position;
	float4 clipPos : TEXCOORD0; // = Pos, lisible dans le PS : la position dans la shadow map sans connaître sa taille
};

Texture2D sourceTexture; // masque du projecteur (passe 3)
SamplerState linearClamp; // l’état de sampling 

VSOutput ShadowMapVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 uv : TEXCOORD)
{
	VSOutput output = (VSOutput) 0;
    
	output.Pos = mul(Pos, matLightWorldViewProj);
	output.clipPos = output.Pos;

	return output;
}

void ShadowMapSpotPS(VSOutput vs)
{
	const float2 ndc = vs.clipPos.xy / vs.clipPos.w; // [-1, 1]
	float distance = length(ndc);
    
	clip(1.0 - distance);
}

void ShadowMapProjPS(VSOutput vs)
{
	const float2 uv = vs.clipPos.xy / vs.clipPos.w * float2(0.5, -0.5) + 0.5; // [0, 1], y vers le bas
	float4 color = sourceTexture.Sample(linearClamp, uv);
    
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