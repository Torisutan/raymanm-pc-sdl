/* The programs that draw everything: light, fog, texture matrices and the two texture stages as Direct3D 8 computed them.
 * tools/shaders.py compiles them into include/GLI/Specif/SDL_Shaders.h; docs/RENDERER.md has what the game uses.
 * Matrices are the engine's: rows in memory, a vector is multiplied from the left. */

struct Light
{
    float4 Position;    /* w: 1 point, 2 spot, 3 directional */
    float4 Direction;   /* w: range */
    float4 Diffuse;
    float4 Ambient;
    float4 Attenuation; /* constant, linear, quadratic */
    float4 Cone;        /* cosines of the half inner and outer angle */
};

cbuffer Draw : register(b0, space1)
{
    row_major float4x4 World, View, Projection, Normal;
    row_major float4x4 Texture[2];
    float4 MaterialDiffuse, MaterialAmbient, MaterialEmissive;
    float4 GlobalAmbient;
    float4 Viewport;    /* left, top, width, height */
    float4 Fog;         /* start, end */
    int4 Flags;         /* vertex on the screen, vertex with a colour, light on, normals made unit vectors */
    int4 TextureFlags;  /* per stage: 1 matrix, 2 the normal seen from the camera is the coordinate; number of lights; fog */
};

cbuffer Lights : register(b1, space1)
{
    Light a_Light[8];
};

struct VertexIn
{
    float4 Position : TEXCOORD0;    /* on the screen: x, y, z and 1/w */
    float3 Normal   : TEXCOORD1;
    float4 Color    : TEXCOORD2;    /* blue first */
    float2 Uv0      : TEXCOORD3;
    float2 Uv1      : TEXCOORD4;
};

struct VertexOut
{
    float4 Color : TEXCOORD0;
    float2 Uv0   : TEXCOORD1;
    float2 Uv1   : TEXCOORD2;
    float  Fog   : TEXCOORD3;
    precise float4 Position : SV_Position;
};

float2 Coordinate(int iFlags, float2 Uv, float3 CameraNormal, float4x4 Matrix)
{
    float4 c = (iFlags & 2) ? float4(CameraNormal, 1) : float4(Uv, 1, 0);

    return (iFlags & 1) ? mul(c, Matrix).xy : c.xy;
}

float4 Lit(float4 Diffuse, float3 Position, float3 N)
{
    float3 Ambient = GlobalAmbient.rgb, Sum = 0;

    for (int i = 0; i < TextureFlags.z; i++)
    {
        Light l = a_Light[i];
        float3 ToLight = -l.Direction.xyz;
        float  f = 1;

        if (l.Position.w != 3)
        {
            float d = distance(l.Position.xyz, Position);

            if (d > l.Direction.w)
                continue;
            ToLight = (l.Position.xyz - Position) / max(d, 1e-20);
            f = 1 / max(l.Attenuation.x + l.Attenuation.y * d + l.Attenuation.z * d * d, 1e-20);
            if (l.Position.w == 2)
                f *= saturate((dot(-ToLight, normalize(l.Direction.xyz)) - l.Cone.y) / max(l.Cone.x - l.Cone.y, 1e-20));
        }
        else
            ToLight = normalize(ToLight);
        Ambient += l.Ambient.rgb * f;
        Sum += l.Diffuse.rgb * f * max(dot(N, ToLight), 0);
    }
    return saturate(float4(MaterialEmissive.rgb + MaterialAmbient.rgb * Ambient + Diffuse.rgb * Sum, Diffuse.a));
}

VertexOut VertexMain(VertexIn i)
{
    VertexOut o;
    precise float4 Position;
    float3 N = 0;

    o.Fog = 1;
    if (Flags.x)
    {
        Position = float4((i.Position.xy - Viewport.xy) / Viewport.zw * float2(2, -2) + float2(-1, 1), i.Position.z, 1) / i.Position.w;
        o.Color = i.Color.zyxw;
    }
    else
    {
        precise float4 InWorld = mul(float4(i.Position.xyz, 1), World);
        precise float4 InView = mul(InWorld, View);

        Position = mul(InView, Projection);
        N = mul(i.Normal, (float3x3)Normal);
        if (Flags.w)
            N = normalize(N);
        if (Flags.z)
            o.Color = Lit(Flags.y ? i.Color.zyxw : MaterialDiffuse, InWorld.xyz, N);
        else
            o.Color = Flags.y ? i.Color.zyxw : 1;
        if (TextureFlags.w)
            o.Fog = (Fog.y - abs(InView.z)) / (Fog.y - Fog.x);
        N = mul(N, (float3x3)View);
    }
    o.Uv0 = Coordinate(TextureFlags.x, i.Uv0, N, Texture[0]);
    o.Uv1 = Coordinate(TextureFlags.y, i.Uv1, N, Texture[1]);
    /* Direct3D 8 has the centre of a pixel at whole numbers, everything after it at the half */
    o.Position = Position + float4(float2(1, -1) / Viewport.zw * Position.w, 0, 0);
    return o;
}

cbuffer Pixel : register(b0, space3)
{
    int4 ColorStage[2]; /* operation, first and second argument */
    int4 AlphaStage[2];
    float4 FogColor;
    float4 AlphaLimit;  /* pixels with less are left out */
};

#ifdef __spirv__
#define PAIR [[vk::combinedImageSampler]]
#else
#define PAIR
#endif
PAIR Texture2D Texture0 : register(t0, space2);
PAIR SamplerState Sampler0 : register(s0, space2);
PAIR Texture2D Texture1 : register(t1, space2);
PAIR SamplerState Sampler1 : register(s1, space2);

/* the numbers are those of GLI/Specif/PC_DeviceState.h */
float4 Argument(int iArgument, float4 Diffuse, float4 Current, float4 Texel)
{
    return iArgument == 0 ? Diffuse : iArgument == 1 ? Current : Texel;
}

float4 Operation(int iOperation, float4 a, float4 b, float4 Current)
{
    switch (iOperation)
    {
    case 2:  return a;
    case 3:  return b;
    case 4:  return a * b;
    case 5:  return saturate(a * b * 2);
    case 7:  return saturate(a + b);
    case 16: return lerp(b, a, Current.a);
    default: return Current;
    }
}

float4 Stage(int i, float4 Diffuse, float4 Current, float4 Texel)
{
    float4 c = Operation(ColorStage[i].x, Argument(ColorStage[i].y, Diffuse, Current, Texel), Argument(ColorStage[i].z, Diffuse, Current, Texel), Current);
    float4 a = Operation(AlphaStage[i].x, Argument(AlphaStage[i].y, Diffuse, Current, Texel), Argument(AlphaStage[i].z, Diffuse, Current, Texel), Current);

    return float4(c.rgb, a.a);
}

/* the limits after the interpolation, as Direct3D has them on the cards of today: it shows in long polygons */
float4 Fogged(float4 Color, float Fog)
{
    return float4(lerp(FogColor.rgb, Color.rgb, saturate(Fog)), Color.a);
}

/* everything */
float4 PixelMain(VertexOut i) : SV_Target0
{
    float4 Color = Stage(0, i.Color, i.Color, Texture0.Sample(Sampler0, i.Uv0));

    if (ColorStage[1].x != 1)
        Color = Stage(1, i.Color, Color, Texture1.Sample(Sampler1, i.Uv1));
    if (Color.a < AlphaLimit.x)
        discard;
    return Fogged(Color, i.Fog);
}

/* The two for nearly all draws do the same with less work. Without "discard" a card can leave out what is hidden before it runs the
 * program: on a Raspberry Pi 4 53 pictures of a race a second became 78. */

/* one stage, no alpha test */
float4 PixelOneStage(VertexOut i) : SV_Target0
{
    return Fogged(Stage(0, i.Color, i.Color, Texture0.Sample(Sampler0, i.Uv0)), i.Fog);
}

/* the same, texture x diffuse */
float4 PixelModulate(VertexOut i) : SV_Target0
{
    return Fogged(i.Color * Texture0.Sample(Sampler0, i.Uv0), i.Fog);
}
