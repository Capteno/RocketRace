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
    float2 coordTex : TEXCOORD4;
    float3 Norm : TEXCOORD7;
};

VS_Sortie MiniPhongVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie sortie = (VS_Sortie) 0;
    
    sortie.Pos = mul(Pos, matWorldViewProj);
    sortie.Norm = mul(float4(Normale, 0.0f), matWorld).xyz;
    
    sortie.coordTex = coordTex;

    return sortie;
}

Texture2D textureEntree; // la texture
SamplerState SampleState; // l’état de sampling 

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{
    if (bTex > 0)
    {
        // Échantillonner la couleur du pixel à partir de la texture 
        return textureEntree.Sample(SampleState, vs.coordTex);
    }
    else
    {
        return vAMat;
    }
        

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