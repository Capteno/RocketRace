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
    //float2 remplissage; // Ne sert à rien, garanti le multiple de 16
};

static const int NB_LIGHTS = 9;

cbuffer param
{
    float4x4 matWorldViewProj; // la matrice totale
    float4x4 matWorld; // matrice de transformation dans le monde
    
    float4 vCamera; // la position de la caméra
    
    LightParams lights[NB_LIGHTS]; // la position de la source d’éclairage (Point)
    
    float4 vAMat; // la valeur ambiante du matériau
    float4 vDMat; // la valeur diffuse du matériau
    float4 vSMat; // la valeur spéculaire du matériau
    
    float puissance; // la puissance de spécularité
    float bTex; // Booléen pour la présence de texture
    float2 remplissage; // Ne sert à rien, garanti le multiple de 16
}

struct VS_Sortie
{
    float4 Pos      : SV_Position;
    float3 Norm     : TEXCOORD0;
    float3 vDirLum  : TEXCOORD1;
    float3 vDirLum2 : TEXCOORD2;
    float3 vDirCam  : TEXCOORD3;
    float2 coordTex : TEXCOORD4;
};

VS_Sortie MiniPhongVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie sortie = (VS_Sortie) 0;
    
    sortie.Pos = mul(Pos, matWorldViewProj);
    sortie.Norm = mul(float4(Normale, 0.0f), matWorld).xyz;
    float3 PosWorld = mul(Pos, matWorld).xyz;
    sortie.vDirLum = lights[0].Position.xyz - PosWorld;
    sortie.vDirLum2 = lights[1].Position.xyz - PosWorld;
    sortie.vDirCam = vCamera.xyz - PosWorld;
    
    sortie.coordTex = coordTex;

    return sortie;
}

Texture2D textureEntree; // la texture
SamplerState SampleState; // l’état de sampling 

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{
    float3 couleur;
    
    // Normaliser les paramètres
    float3 N = normalize(vs.Norm);
    float3 L = normalize(vs.vDirLum);
    float3 L2 = normalize(vs.vDirLum2);
    float3 V = normalize(vs.vDirCam);
    
    // Valeur de la composante diffuse
    float3 diff = saturate(dot(N, L));
    float3 diff2 = saturate(dot(N, L2));
    
    // R = 2 * (N.L) * N – L
    float3 R = normalize(2 * diff * N - L);
    float3 R2 = normalize(2 * diff2 * N - L2);
    
    // Calcul de la spécularité
    float3 S = pow(saturate(dot(R, V)), puissance);
    float3 S2 = pow(saturate(dot(R2, V)), puissance);
    
    if (bTex > 0)
    {
        // Échantillonner la couleur du pixel à partir de la texture
        float3 couleurTexture = textureEntree.Sample(SampleState, vs.coordTex).rgb;
        
        // I = A + D * N.L + (R.V)n
        couleur = couleurTexture * (lights[0].Ambient.rgb + lights[1].Ambient.rgb) / 2.0f +
                    couleurTexture * lights[0].Diffuse.rgb * diff + lights[0].Specular.rgb * vSMat.rgb * S +
                    couleurTexture * lights[1].Diffuse.rgb * diff2 + lights[1].Specular.rgb * vSMat.rgb * S2;
    }
    else
    {
        couleur = (lights[0].Ambient.rgb + lights[1].Ambient.rgb) / 2.0f * vAMat.rgb +
                    lights[0].Diffuse.rgb * vDMat.rgb * diff + lights[0].Specular.rgb * vSMat.rgb * S +
                    lights[1].Diffuse.rgb * vDMat.rgb * diff2 + lights[1].Specular.rgb * vSMat.rgb * S2;
    }

    return float4(couleur, 0.0f);

}
technique11 MiniPhong
{
    pass pass0
    {
        SetVertexShader(CompileShader(vs_5_0, MiniPhongVS()));
        SetPixelShader(CompileShader(ps_5_0, MiniPhongPS()));
        SetGeometryShader(NULL);
    }
}