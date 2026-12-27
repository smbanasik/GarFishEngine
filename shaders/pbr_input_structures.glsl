layout(set = 0, binding = 0) uniform SceneData {

    mat4 view;
    mat4 proj;
    mat4 viewproj;
    vec4 ambientColor;
    vec4 sunlightDirection; // w for sun power
    vec4 sunlightColor;
    vec4 cameraPos;
}
sceneData;

layout(set = 1, binding = 0) uniform GLTFMaterialData {

    vec4 colorFactors;
    vec4 metalRoughFactors;
}
materialData;

layout(set = 1, binding = 1) uniform sampler2D albedoMap;
layout(set = 1, binding = 2) uniform sampler2D ORMMap; // r=ao, g=rough, b=metallic
layout(set = 1, binding = 3) uniform sampler2D normalMap;
