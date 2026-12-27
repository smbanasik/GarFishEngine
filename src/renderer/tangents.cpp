#include <renderer/tangents.hpp>

#include <mikktspace.h>

#include <renderer/mesh_geometry.hpp>
#include <vulkan_core/types.hpp>

namespace {
struct MikkUserData {
    gs::MeshGeometry* geometry;
};

constexpr int VERTS_PER_FACE = 3;

// Given a i_face and a vertex number, grab the vertex. We do triangles, so a face has 3 vertices.
vkc::Vertex& corner_vertex(const MikkUserData& user_data, const int face, const int vertex) {
    const uint32_t idx = user_data.geometry->indices[face * VERTS_PER_FACE + vertex];
    return user_data.geometry->vertices[idx];
}

int get_num_faces(const SMikkTSpaceContext* p_context) {
    auto* user_data = static_cast<MikkUserData*>(p_context->m_pUserData);
    return static_cast<int>(user_data->geometry->indices.size() / VERTS_PER_FACE);
}

int get_num_verts_of_face(const SMikkTSpaceContext* p_context, const int i_face) {
    return VERTS_PER_FACE;
}

void get_position(const SMikkTSpaceContext* p_context, float fv_pos_out[3], const int i_face, const int i_vert) {
    auto* user_data = static_cast<MikkUserData*>(p_context->m_pUserData);
    const glm::vec3& pos = corner_vertex(*user_data, i_face, i_vert).position;
    fv_pos_out[0] = pos.x;
    fv_pos_out[1] = pos.y;
    fv_pos_out[2] = pos.z;
}

void get_normal(const SMikkTSpaceContext* p_context, float fv_norm_out[3], const int i_face, const int i_vert) {
    auto* user_data = static_cast<MikkUserData*>(p_context->m_pUserData);
    const glm::vec3& norm = corner_vertex(*user_data, i_face, i_vert).normal;
    fv_norm_out[0] = norm.x;
    fv_norm_out[1] = norm.y;
    fv_norm_out[2] = norm.z;
}

void get_tex_coord(const SMikkTSpaceContext* p_context, float fv_texc_out[2], const int i_face, const int i_vert) {
    auto* user_data = static_cast<MikkUserData*>(p_context->m_pUserData);
    const vkc::Vertex& vertex = corner_vertex(*user_data, i_face, i_vert);
    fv_texc_out[0] = vertex.uv_x;
    fv_texc_out[1] = vertex.uv_y;
}

void set_tspace_basic(const SMikkTSpaceContext* p_context, const float fv_tangent[], const float f_sign,
                      const int i_face, const int i_vert) {
    auto* user_data = static_cast<MikkUserData*>(p_context->m_pUserData);
    corner_vertex(*user_data, i_face, i_vert).tangent = glm::vec4(fv_tangent[0], fv_tangent[1], fv_tangent[2], f_sign);
}

}; // namespace

bool gs::compute_tangents(gs::MeshGeometry& geometry) {
    if (geometry.indices.empty() || geometry.indices.size() % 3 != 0)
        return false;

    MikkUserData user_data{&geometry};
    SMikkTSpaceInterface interface{};
    interface.m_getNumFaces = get_num_faces;
    interface.m_getNumVerticesOfFace = get_num_verts_of_face;
    interface.m_getPosition = get_position;
    interface.m_getNormal = get_normal;
    interface.m_getTexCoord = get_tex_coord;
    interface.m_setTSpaceBasic = set_tspace_basic;

    SMikkTSpaceContext context{};
    context.m_pInterface = &interface;
    context.m_pUserData = &user_data;

    return genTangSpaceDefault(&context) == 1;
}
