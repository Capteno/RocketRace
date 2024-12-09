cbuffer param
{
    float4x4 matWVP; // la matrice de travail
    float percentage; // le pourcentage de remplissage de la barre
    float3 remplissage; // Ne sert à rien, garanti le multiple de 16
}
struct VS_Sortie
{
    float4 Pos : SV_Position;
    float2 coordTex : TEXCOORD0;
};
VS_Sortie BarVS(float4 Pos : POSITION, float2 coordTex : TEXCOORD)
{
    VS_Sortie sortie = (VS_Sortie) 0;
    sortie.Pos = mul(Pos, matWVP);
    //sortie.Pos.z = sortie.Pos.w;
// Coordonnées d’application de texture
    sortie.coordTex = coordTex;
    return sortie;
}
Texture2D textureEntree; // la texture
SamplerState SampleState; // l’état de sampling
float4 BarPS(VS_Sortie vs) : SV_Target
{
    float4 couleurTexture;
    couleurTexture = textureEntree.Sample(SampleState, vs.coordTex);
    if (all(couleurTexture == float4(1, 1, 1, 1)))
    {
        if (vs.coordTex.x < percentage)
        {
            couleurTexture = float4(0.9, 0.1, 0.1, 1);
        }
        else
        {
            couleurTexture = float4(0.1, 0.85, 1, 1);
        }
    }
    return couleurTexture;        
    
}
technique11 AfficheSprite
{
    pass pass0
    {
        SetVertexShader(CompileShader(vs_5_0, BarVS()));
        SetPixelShader(CompileShader(ps_5_0, BarPS()));
        SetGeometryShader(NULL);
    }
}