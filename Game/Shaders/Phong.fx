struct LightParams
{
	float4x4 matWorldViewProj; // les matrices totales des sources d’éclairage
	float4 Position; // Position de la lumière
	float4 Ambient; // Composante ambiante
	float4 Diffuse; // Composante diffuse
	float4 Specular; // Composante spéculaire
	bool isSpot; // Booléen pour la présence d’un spot
	bool isProj; // Booléen pour la présence d’une projection
	bool isReductionAmbient; // Booléen pour la réduction de l’ambiante
	float maxDistanceAmbient; // Distance maximale pour la réduction de l’ambiante
	float nearPlane; // Plans de la projection : retrouver la vraie distance depuis la shadow map (spots)
	float farPlane;
	float attenuationRange; // Distance où un spot s'éteint, indépendante des plans
	float padding; // Ne sert à rien, garanti le multiple de 16
};

static const int NB_LIGHTS = 9;

static const float3 HEADLIGHT_MATERIAL_KEY = float3(1.0, 0.886850, 0.0); // couleur ambiante du matériau des phares (modèle Blender) : sert à les reconnaître
static const float3 REARLIGHT_MATERIAL_KEY = float3(1.0, 0.172802, 0.210455); // idem pour les feux arrière

cbuffer Params
{
	float4x4    matWorldViewProj;       // la matrice totale
	float4x4    matWorld;               // matrice de transformation dans le monde
    
	float4      vCamera;                // la position de la caméra
    
	LightParams lights[NB_LIGHTS];      // la position de la source d’éclairage (Point)
    
	float4      vAMat;                  // la valeur ambiante du matériau
	float4      vDMat;                  // la valeur diffuse du matériau
	float4      vSMat;                  // la valeur spéculaire du matériau
    
	float       puissance;              // la puissance de spécularité
	float       bTex;                   // Booléen pour la présence de texture
	float2      padding;                // Ne sert à rien, garanti le multiple de 16
}

struct VSOutput
{
	float4 Pos : SV_Position;
	float4 PosLight[NB_LIGHTS] : TEXCOORD0;
	float3 Norm : TEXCOORD9;
	float3 vDirLum[NB_LIGHTS] : TEXCOORD10;
	float3 vDirCam : TEXCOORD19;
	float2 uv : TEXCOORD20;
	float3 posWorld : TEXCOORD21;
};

float LinearizeDepth(float depth, float nearPlane, float farPlane)
{
	return nearPlane * farPlane / (farPlane + depth * (nearPlane - farPlane));
}

SamplerComparisonState shadowSampler
{
   // sampler state
   Filter = COMPARISON_MIN_MAG_MIP_LINEAR;
   AddressU = MIRROR;
   AddressV = MIRROR;
 
   // sampler comparison state
   ComparisonFunc = LESS_EQUAL;
};

VSOutput PhongVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 uv : TEXCOORD)
{
	VSOutput output = (VSOutput) 0;
    
	output.Pos = mul(Pos, matWorldViewProj);
	output.Norm = mul(float4(Normale, 0.0f), matWorld).xyz;
    
	float3 PosWorld = mul(Pos, matWorld).xyz;
	output.vDirCam = vCamera.xyz - PosWorld;
	output.uv = uv;
    
	for (int i = 0; i < NB_LIGHTS; i++)
	{
		output.PosLight[i] = mul(Pos, lights[i].matWorldViewProj);
		output.vDirLum[i] = lights[i].Position.xyz - PosWorld;
	}
	output.posWorld = PosWorld;

	return output;
}

Texture2D sourceTexture; // la texture
SamplerState anisotropicWrap; // l’état de sampling 

Texture2DArray ShadowMaps;

float3 Shadow(float3 N, float3 V, float3 L, float4 vAEcl, float4 vDEcl, float4 vSEcl, int bTex, float3 couleurTexture, float4 PosLight, bool isSpot, bool isProj, bool isReductionAmbient, float distanceFactor, int nSM)
{
	float3 couleurAmbient;
	float3 couleurLight;
	float distanceFactorAmbient = (isReductionAmbient) ? distanceFactor : 1.0;
    
	// Valeur de la composante diffuse
	float3 diff = saturate(dot(N, L));
    
	// R = 2 * (N.L) * N – L
	float3 R = normalize(2 * diff * N - L);
    
	// Calcul de la spécularité
	// Base > 0 : pow(0, 0) (matériaux Ns 0) n'est pas défini en HLSL et peut donner NaN
	float3 S = pow(max(dot(R, V), 1e-4), puissance);
    
	if (bTex > 0)
	{
		couleurAmbient = couleurTexture * vAEcl.rgb * distanceFactorAmbient;
		couleurLight = couleurTexture * vDEcl.rgb * diff + vSEcl.rgb * vSMat.rgb * S;
	}
	else
	{
		couleurAmbient = vAEcl.rgb * vAMat.rgb * distanceFactorAmbient;
		couleurLight = vDEcl.rgb * vDMat.rgb * diff + vSEcl.rgb * vSMat.rgb * S;
	}
    
	PosLight.xyz /= PosLight.w;
    
	if ((isSpot || isProj) && (PosLight.x < -1.0f || PosLight.x > 1.0f || PosLight.y < -1.0f || PosLight.y > 1.0f || PosLight.z < 0.0f || PosLight.z > 1.0f)) 
	{
		return couleurAmbient;
	}
    
	if (!isSpot && !isProj && PosLight.z > 1.0f) 
	{
		return 0;
	}
    
	if (!isSpot && !isProj && (PosLight.x < -1.0f || PosLight.x > 1.0f || PosLight.y < -1.0f || PosLight.y > 1.0f /*|| PosLight.z < 0.0f || PosLight.z > 1.0f*/))
	{
		return couleurAmbient + couleurLight;
	}
    
	PosLight.x = PosLight.x * 0.5f + 0.5f;
	PosLight.y = -PosLight.y * 0.5f + 0.5f;
    
	if (ShadowMaps.Sample(anisotropicWrap, float3(PosLight.xy, nSM)).r == 1.0f)
	{
		return couleurAmbient;
	}
      
	float orientation = (1.0 - dot(N, L));
    
	if (orientation >= 0.999 && orientation <= 1.001)
	{
		return couleurAmbient;
	}
    
	float bias = max(0.003 * orientation, 0.001);
	PosLight.z -= bias;
    
	float width, height, count;
	ShadowMaps.GetDimensions(width, height, count);
	const float2 texelSize = 1.0 / float2(width, height);

	float sum = 0;
    
	for (float y = -1.5; y <= 1.5; y += 1.0) {
		for (float x = -1.5; x <= 1.5; x += 1.0) {
			float2 uv = PosLight.xy + float2(x, y) * texelSize;
			sum += ShadowMaps.SampleCmpLevelZero(shadowSampler, float3(uv, nSM), PosLight.z);
		}
	}
 
	float shadowFactor = sum / 16.0;

	if (isSpot)
	{
      
		PosLight.x = PosLight.x * 2.0f - 1.0f;
		PosLight.y = -PosLight.y * 2.0f + 1.0f;
		float d = saturate(length(PosLight.xy));
		d = smoothstep(0.0, 1.0, d);
        
		const float nearPlane = lights[nSM].nearPlane;
		const float farPlane = lights[nSM].farPlane;
		float depth = LinearizeDepth(PosLight.z, nearPlane, farPlane);
		const float range = lights[nSM].attenuationRange;
		float distanceFactor = (range - depth) / (range - nearPlane);
		distanceFactor = smoothstep(0.0, 1.0, distanceFactor);
		distanceFactor = distanceFactor * distanceFactor * distanceFactor;
        
		float factor = distanceFactor * (1 - d) * shadowFactor;
        
		return couleurAmbient + couleurLight * factor;
	}
	else
	{
		return couleurAmbient + shadowFactor * couleurLight;
	}
    
}

float4 PhongPS(VSOutput vs) : SV_Target
{    
	float3 couleurTexture = float3(1.0f, 1.0f, 1.0f);

	if (bTex > 0)
	{
		couleurTexture = sourceTexture.Sample(anisotropicWrap, vs.uv).rgb;
	}

	float3 N = normalize(vs.Norm);
	float3 V = normalize(vs.vDirCam);
    
	float3 couleurFinale = float3(0.0f, 0.0f, 0.0f);
    
	for (int i = 0; i < NB_LIGHTS; i++)
	{
		float distanceFactor = (lights[i].maxDistanceAmbient - length(lights[i].Position.xyz - vs.posWorld)) / lights[i].maxDistanceAmbient;
		distanceFactor = saturate(distanceFactor);
		distanceFactor = (exp(distanceFactor) - 1.0f) / (exp(1.0f) - 1.0f);
        
        
		couleurFinale += Shadow(N, V, normalize(vs.vDirLum[i]), lights[i].Ambient, lights[i].Diffuse, lights[i].Specular, bTex, couleurTexture, vs.PosLight[i], lights[i].isSpot, lights[i].isProj, lights[i].isReductionAmbient, distanceFactor, i);
	}
    
	bool isHeadlight = abs(vAMat.r - HEADLIGHT_MATERIAL_KEY.r) < 0.01 && abs(vAMat.g - HEADLIGHT_MATERIAL_KEY.g) < 0.01 && abs(vAMat.b - HEADLIGHT_MATERIAL_KEY.b) < 0.01;
	bool isRearlight = abs(vAMat.r - REARLIGHT_MATERIAL_KEY.r) < 0.01 && abs(vAMat.g - REARLIGHT_MATERIAL_KEY.g) < 0.01 && abs(vAMat.b - REARLIGHT_MATERIAL_KEY.b) < 0.01;
    
	if (isHeadlight) 
	{
		return float4(couleurFinale, 1.0);
	}
	else if (isRearlight)
	{
		return float4(couleurFinale, 0.99);
	}
    
	return float4(couleurFinale, 0);
}

technique11 Phong
{
	pass Phong
	{
		SetVertexShader(CompileShader(vs_5_0, PhongVS()));
		SetPixelShader(CompileShader(ps_5_0, PhongPS()));
		SetGeometryShader(NULL);
	}
}