#version 450

#extension GL_GOOGLE_include_directive : require
#include "pbr_input_structures.glsl"

layout(location = 0) in vec3 inNormal;
layout(location = 1) in vec3 inColor;
layout(location = 2) in vec2 inUV;
layout(location = 3) in vec4 inTangent;
layout(location = 4) in vec3 inWorldPos;

layout(location = 0) out vec4 outFragColor;

vec3 fresnelSchlick(float cosTheta, vec3 F0);
float DistributionGGX(vec3 N, vec3 H, float roughness);
float GeometrySchlickGGX(float NdotV, float roughness);
float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness);

vec3 getNormalFromTexture();

const float PI = 3.14159265359;

void main() {

    vec3 N = normalize(inNormal);
    vec3 T = normalize(inTangent.xyz - N * dot(N, inTangent.xyz));
    vec3 B = cross(N, T) * inTangent.w;
    vec3 tex_norm = texture(normalMap, inUV).xyz * 2.0 - 1.0;
    N = normalize(mat3(T, B, N) * normalize(tex_norm));
    vec3 V = normalize(sceneData.cameraPos.xyz - inWorldPos);

    // TODO: no need to pow this by 2.2, vulkan lets us tag an image as SRGB,
    // and Vulkan will automatically convert it to linear.
    vec3 albedo = texture(albedoMap, inUV).rgb * inColor;
    vec3 ORM = texture(ORMMap, inUV).rgb;
    ORM = vec3(ORM.r, ORM.gb * materialData.metalRoughFactors.yx);
    ORM.g = clamp(ORM.g, 0.045, 1.0);

    // Most dielectric surfaces look correct with this constant.
    vec3 F0 = vec3(0.04);
    // Use albedo for metallic surfaces
    F0 = mix(F0, albedo, ORM.b);

    // Direct Lighting
    vec3 Lo = vec3(0.0);

    // TODO: directional light
    vec3 L = normalize(sceneData.sunlightDirection.xyz);
    vec3 H = normalize(V + L);

    // float distance = length(lightPositions[i] - WorldPos);
    // float attenuation = 1.0 / (distance * distance); // UE4 apparently has a betterw ay of doing this. Also consider
    // constant-linear-quadratic attentuation vec3 radiance = lightColors[i] * attenuation;
    vec3 radiance = sceneData.sunlightColor.xyz * sceneData.sunlightDirection.w;

    vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);
    float NDF = DistributionGGX(N, H, ORM.g);
    float G = GeometrySmith(N, V, L, ORM.g);

    vec3 numerator = NDF * G * F;
    float denominator = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
    vec3 specular = numerator / denominator;

    vec3 kS = F;
    vec3 kD = vec3(1.0) - kS;
    kD *= 1.0 - ORM.b; // Metallic surfaces don't have diffuse

    float NdotL = max(dot(N, L), 0.0);
    Lo += (kD * albedo / PI + specular) * radiance * NdotL;

    vec3 ambient = sceneData.ambientColor.xyz * albedo * ORM.r;
    vec3 color = ambient + Lo;

    // Tone map using Reinhard operator.
    // These would normally be applied in post processing.
    color = color / (color + vec3(1.0));
    // Gamma correction
    color = pow(color, vec3(1.0 / 2.2));

    outFragColor = vec4(color, 1.0);
}

// F0 is how much the surface reflects if looking directly at it.
vec3 fresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;

    float num = a2;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;

    return num / denom;
}

float GeometrySchlickGGX(float NdotV, float roughness) {
    float r = (roughness + 1.0);
    float k = (r * r) / 8.0;

    float num = NdotV;
    float denom = NdotV * (1.0 - k) + k;

    return num / denom;
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2 = GeometrySchlickGGX(NdotV, roughness);
    float ggx1 = GeometrySchlickGGX(NdotL, roughness);

    return ggx1 * ggx2;
}
