#include <renderer/asset_loaders/gltf_loader.hpp>

#include <iostream>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/quaternion.hpp>
#include <glm/gtx/transform.hpp>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <aligar/scenes/scene.hpp>
#include <renderer/asset_loaders/asset_group.hpp>
#include <renderer/materials/mat_metrough.hpp>
#include <renderer/mesh_upload.hpp>
#include <renderer/renderables/meshnode.hpp>
#include <renderer/renderables/node.hpp>

std::optional<std::shared_ptr<scenes::Scene>> loader::gltf::load_gltf(gs::GraphicsContext& graphics_context,
                                                                      gs::AssetManagers& asset_managers,
                                                                      const scenes::Scene::SceneInfo& scene_info) {
    std::cout << "| INFO: loading GLTF: " << scene_info.file_path << "\n";

    std::shared_ptr<scenes::Scene> scene = std::make_shared<scenes::Scene>();
    scene->scene_info = scene_info;
    AssetGroup* assets = &scene->assets;
    constexpr auto gltf_options = fastgltf::Options::DontRequireValidAssetMember | fastgltf::Options::AllowDouble
                                | fastgltf::Options::LoadGLBBuffers | fastgltf::Options::LoadExternalBuffers;

    fastgltf::Asset gltf;
    fastgltf::Parser parser{};
    std::filesystem::path path = scene_info.file_path;

    auto data = fastgltf::GltfDataBuffer::FromPath(scene_info.file_path);
    auto type = fastgltf::determineGltfFileType(data.get());

    if (type == fastgltf::GltfType::glTF) {
        auto load = parser.loadGltf(data.get(), path.parent_path(), gltf_options);
        if (load)
            gltf = std::move(load.get());
        else {
            std::cout << "| ERROR: Failed to load gltf: " << fastgltf::to_underlying(load.error()) << "\n";
            return {};
        }
    } else if (type == fastgltf::GltfType::GLB) {
        auto load = parser.loadGltfBinary(data.get(), path.parent_path(), gltf_options);
        if (load)
            gltf = std::move(load.get());
        else {
            std::cout << "| ERROR: Failed to load gltf: " << fastgltf::to_underlying(load.error()) << "\n";
            return {};
        }
    } else {
        std::cout << "| ERROR: could not determine gltf container.\n";
        return {};
    }

    std::vector<vkc::desc::DescriptorAllocatorGrowable::PoolSizeRatio> sizes
        = {{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 3},
           {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 3},
           {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1}};

    assets->descriptor_pool_handle = loader::create_descriptor_pool_handle_name(scene_info.name);
    vkc::desc::DescriptorAllocatorGrowable scene_desc
        = vkc::desc::DescriptorAllocatorGrowable(graphics_context.core.device, gltf.materials.size(), sizes);
    asset_managers.descriptor_pool_manager.add_item(assets->descriptor_pool_handle, std::move(scene_desc));

    for (fastgltf::Sampler& sampler : gltf.samplers) {

        VkSamplerCreateInfo sampl = {.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO, .pNext = nullptr};
        sampl.maxLod = VK_LOD_CLAMP_NONE;
        sampl.minLod = 0;
        sampl.magFilter = extract_filter(sampler.magFilter.value_or(fastgltf::Filter::Nearest));
        sampl.minFilter = extract_filter(sampler.minFilter.value_or(fastgltf::Filter::Nearest));
        sampl.mipmapMode = extract_mipmap_mode(sampler.minFilter.value_or(fastgltf::Filter::Nearest));

        VkSampler new_sampler;
        vkCreateSampler(graphics_context.core.device, &sampl, nullptr, &new_sampler);

        assets->samplers.push_back(new_sampler);
    }

    std::vector<std::shared_ptr<gs::Node>> nodes;
    std::vector<gs::MeshAsset*> meshes;
    std::vector<vkc::MaterialInstance*> materials;
    std::vector<vkc::AllocatedImage> images;

    for (fastgltf::Image& image : gltf.images) {
        std::optional<vkc::AllocatedImage> img = load_image(graphics_context.gpu_allocator, gltf, image);

        if (img.has_value()) {
            images.push_back(*img);
            assets->image_handles.push_back(
                loader::create_image_handle_name(scene_info.name, assets->image_handles.size()));
            asset_managers.image_manager.add_texture(assets->image_handles.back(), std::move(*img));
        } else {
            images.push_back(*asset_managers.default_data.error_checkerboard);
            std::cout << "gltf failed to load texture " << image.name << std::endl;
        }
    }

    assets->buffer_handle = loader::create_buffer_handle_name(scene_info.name);
    vkc::AllocatedBuffer buffer = graphics_context.gpu_allocator.create_buffer(
        sizeof(gs::mat::GLTFMetallic_Roughness::MaterialConstants) * gltf.materials.size(),
        VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, VMA_MEMORY_USAGE_CPU_TO_GPU);
    auto* buff_pointer = asset_managers.buffer_manager.add_item(assets->buffer_handle, std::move(buffer));
    int data_index = 0;
    gs::mat::GLTFMetallic_Roughness::MaterialConstants* scene_material_constants
        = (gs::mat::GLTFMetallic_Roughness::MaterialConstants*)buff_pointer->info.pMappedData;

    for (fastgltf::Material& mat : gltf.materials) {
        vkc::MaterialInstance new_mat;
        assets->material_instance_handles.push_back(
            loader::create_material_instance_handle_name(scene_info.name, assets->material_instance_handles.size()));
        vkc::MaterialInstance* mat_ptr = asset_managers.mat_manager.add_material_instance(
            assets->material_instance_handles.back(), std::move(new_mat));
        materials.push_back(mat_ptr);

        gs::mat::GLTFMetallic_Roughness::MaterialConstants constants;
        constants.color_factors.x = mat.pbrData.baseColorFactor[0];
        constants.color_factors.y = mat.pbrData.baseColorFactor[1];
        constants.color_factors.z = mat.pbrData.baseColorFactor[2];
        constants.color_factors.w = mat.pbrData.baseColorFactor[3];

        constants.metal_rough_factors.x = mat.pbrData.metallicFactor;
        constants.metal_rough_factors.y = mat.pbrData.roughnessFactor;
        scene_material_constants[data_index] = constants;

        vkc::MaterialPass passType = vkc::MaterialPass::MainColor;
        if (mat.alphaMode == fastgltf::AlphaMode::Blend) {
            passType = vkc::MaterialPass::Transparent;
        }

        gs::mat::GLTFMetallic_Roughness::MaterialResources material_resources(graphics_context.gpu_allocator);
        material_resources.color_image = *asset_managers.default_data.white;
        material_resources.color_sampler = asset_managers.default_data.default_sampler_linear;
        material_resources.metal_rough_image = *asset_managers.default_data.white;
        material_resources.metal_rough_sampler = asset_managers.default_data.default_sampler_linear;

        material_resources.data_buffer = asset_managers.buffer_manager.get_item(assets->buffer_handle)->buffer;
        material_resources.data_buffer_offset = data_index * sizeof(gs::mat::GLTFMetallic_Roughness::MaterialConstants);
        if (mat.pbrData.baseColorTexture.has_value()) {
            size_t img = gltf.textures[mat.pbrData.baseColorTexture.value().textureIndex].imageIndex.value();
            size_t sampler = gltf.textures[mat.pbrData.baseColorTexture.value().textureIndex].samplerIndex.value();

            material_resources.color_image = images[img];
            material_resources.color_sampler = assets->samplers[sampler];
        }
        *mat_ptr
            = asset_managers.mat_manager.get_material("metal_mat")
                  ->write_material(graphics_context.core.device, passType, material_resources,
                                   *asset_managers.descriptor_pool_manager.get_item(assets->descriptor_pool_handle));
        data_index++;
    }
    std::vector<uint32_t> indices;
    std::vector<vkc::Vertex> vertices;

    for (fastgltf::Mesh& mesh : gltf.meshes) {
        gs::MeshAsset new_mesh = gs::MeshAsset();
        assets->mesh_handles.push_back(loader::create_mesh_handle_name(scene_info.name, assets->mesh_handles.size()));
        gs::MeshAsset* new_mesh_ptr
            = asset_managers.mesh_manager.add_item(assets->mesh_handles.back(), std::move(new_mesh));
        new_mesh_ptr->name = mesh.name;

        indices.clear();
        vertices.clear();

        for (auto&& p : mesh.primitives) {
            gs::GeoSurface newSurface;
            newSurface.start_idx = (uint32_t)indices.size();
            newSurface.count = (uint32_t)gltf.accessors[p.indicesAccessor.value()].count;
            size_t initial_vtx = vertices.size();
            {
                fastgltf::Accessor& indexaccessor = gltf.accessors[p.indicesAccessor.value()];
                indices.reserve(indices.size() + indexaccessor.count);

                fastgltf::iterateAccessor<std::uint32_t>(
                    gltf, indexaccessor, [&](std::uint32_t idx) { indices.push_back(idx + initial_vtx); });
            }
            {
                fastgltf::Accessor& posAccessor = gltf.accessors[p.findAttribute("POSITION")->accessorIndex];
                vertices.resize(vertices.size() + posAccessor.count);

                fastgltf::iterateAccessorWithIndex<glm::vec3>(gltf, posAccessor, [&](glm::vec3 v, size_t index) {
                    vkc::Vertex newvtx;
                    newvtx.position = v;
                    newvtx.normal = {1, 0, 0};
                    newvtx.color = glm::vec4{1.f};
                    newvtx.uv_x = 0;
                    newvtx.uv_y = 0;
                    vertices[initial_vtx + index] = newvtx;
                });
            }
            auto normals = p.findAttribute("NORMAL");
            if (normals != p.attributes.end()) {
                fastgltf::iterateAccessorWithIndex<glm::vec3>(
                    gltf, gltf.accessors[(*normals).accessorIndex],
                    [&](glm::vec3 v, size_t index) { vertices[initial_vtx + index].normal = v; });
            }
            auto uv = p.findAttribute("TEXCOORD_0");
            if (uv != p.attributes.end()) {
                fastgltf::iterateAccessorWithIndex<glm::vec2>(gltf, gltf.accessors[(*uv).accessorIndex],
                                                              [&](glm::vec2 v, size_t index) {
                                                                  vertices[initial_vtx + index].uv_x = v.x;
                                                                  vertices[initial_vtx + index].uv_y = v.y;
                                                              });
            }
            auto colors = p.findAttribute("COLOR_0");
            if (colors != p.attributes.end()) {
                fastgltf::iterateAccessorWithIndex<glm::vec4>(
                    gltf, gltf.accessors[(*colors).accessorIndex],
                    [&](glm::vec4 v, size_t index) { vertices[initial_vtx + index].color = v; });
            }

            auto tangents = p.findAttribute("TANGENT");
            if (tangents != p.attributes.end()) {
                fastgltf::iterateAccessorWithIndex<glm::vec4>(
                    gltf, gltf.accessors[(*tangents).accessorIndex],
                    [&](glm::vec4 t, size_t index) { vertices[initial_vtx + index].tangent = t; });
            }

            if (p.materialIndex.has_value()) {
                newSurface.material = materials[p.materialIndex.value()];
            } else {
                newSurface.material = materials[0];
            }
            glm::vec3 minpos = vertices[initial_vtx].position;
            glm::vec3 maxpos = vertices[initial_vtx].position;
            for (int i = initial_vtx; i < vertices.size(); i++) {
                minpos = glm::min(minpos, vertices[i].position);
                maxpos = glm::max(maxpos, vertices[i].position);
            }
            // calculate origin and extents from the min/max, use extent lenght for radius
            newSurface.bounds.origin = (maxpos + minpos) / 2.f;
            newSurface.bounds.extents = (maxpos - minpos) / 2.f;
            newSurface.bounds.sphereRadius = glm::length(newSurface.bounds.extents);

            new_mesh_ptr->surfaces.push_back(newSurface);
        }
        new_mesh_ptr->mesh_buffers = gs::upload_mesh(graphics_context, indices, vertices);
        meshes.push_back(new_mesh_ptr);
    }
    for (fastgltf::Node& node : gltf.nodes) {
        std::shared_ptr<gs::Node> newNode;
        if (node.meshIndex.has_value()) {
            newNode = std::make_shared<gs::MeshNode>();
            static_cast<gs::MeshNode*>(newNode.get())->mesh = meshes[*node.meshIndex];
        } else {
            newNode = std::make_shared<gs::Node>();
        }

        nodes.push_back(newNode);
        scene->nodes[node.name.c_str()] = newNode;

        std::visit(fastgltf::visitor{[&](fastgltf::math::fmat4x4 matrix) {
                                         memcpy(&newNode->local_transform, matrix.data(), sizeof(matrix));
                                     },
                                     [&](fastgltf::TRS transform) {
                                         glm::vec3 tl(transform.translation[0], transform.translation[1],
                                                      transform.translation[2]);
                                         glm::quat rot(transform.rotation[3], transform.rotation[0],
                                                       transform.rotation[1], transform.rotation[2]);
                                         glm::vec3 sc(transform.scale[0], transform.scale[1], transform.scale[2]);

                                         glm::mat4 tm = glm::translate(glm::mat4(1.f), tl);
                                         glm::mat4 rm = glm::toMat4(rot);
                                         glm::mat4 sm = glm::scale(glm::mat4(1.f), sc);

                                         newNode->local_transform = tm * rm * sm;
                                     }},
                   node.transform);
    }

    for (int i = 0; i < gltf.nodes.size(); i++) {
        fastgltf::Node& node = gltf.nodes[i];
        std::shared_ptr<gs::Node>& sceneNode = nodes[i];

        for (auto& c : node.children) {
            sceneNode->children.push_back(nodes[c]);
            nodes[c]->parent = sceneNode;
        }
    }

    for (auto& node : nodes) {
        if (node->parent.lock() == nullptr) {
            scene->top_nodes.push_back(node);
            node->refresh_transform(glm::mat4{1.f});
        }
    }
    return scene;
}
VkFilter loader::gltf::extract_filter(fastgltf::Filter filter) {
    switch (filter) {
        case fastgltf::Filter::Nearest:
        case fastgltf::Filter::NearestMipMapNearest:
        case fastgltf::Filter::NearestMipMapLinear:
            return VK_FILTER_NEAREST;

        case fastgltf::Filter::Linear:
        case fastgltf::Filter::LinearMipMapNearest:
        case fastgltf::Filter::LinearMipMapLinear:
        default:
            return VK_FILTER_LINEAR;
    }
}
VkSamplerMipmapMode loader::gltf::extract_mipmap_mode(fastgltf::Filter filter) {
    switch (filter) {
        case fastgltf::Filter::NearestMipMapNearest:
        case fastgltf::Filter::LinearMipMapNearest:
            return VK_SAMPLER_MIPMAP_MODE_NEAREST;
        case fastgltf::Filter::NearestMipMapLinear:
        case fastgltf::Filter::LinearMipMapLinear:
        default:
            return VK_SAMPLER_MIPMAP_MODE_LINEAR;
    }
}

// TODO: need to check if image is albedo or not, and if so apply SRGB to it.
std::optional<vkc::AllocatedImage> loader::gltf::load_image(vkc::ImageBufferAllocator& allocator,
                                                            fastgltf::Asset& asset, fastgltf::Image& image) {
    vkc::AllocatedImage newImage;

    int width, height, nrChannels;

    std::visit(fastgltf::visitor{
                   [&](fastgltf::sources::URI& filePath) {
                       assert(filePath.fileByteOffset == 0); // We don't support offsets with stbi.
                       assert(filePath.uri.isLocalPath());   // We're only capable of loading
                       // local files.

                       const std::string path(filePath.uri.path().begin(),
                                              filePath.uri.path().end()); // Thanks C++.
                       unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrChannels, 4);
                       if (data) {
                           VkExtent3D imagesize;
                           imagesize.width = width;
                           imagesize.height = height;
                           imagesize.depth = 1;

                           newImage = allocator.create_image(data, imagesize, VK_FORMAT_R8G8B8A8_UNORM,
                                                             VK_IMAGE_USAGE_SAMPLED_BIT, false);

                           stbi_image_free(data);
                       }
                   },
                   [&](fastgltf::sources::Array& array) {
                       unsigned char* data = stbi_load_from_memory((unsigned char*)array.bytes.data(),
                                                                   static_cast<int>(array.bytes.size()), &width,
                                                                   &height, &nrChannels, 4);
                       if (data) {
                           VkExtent3D imagesize;
                           imagesize.width = width;
                           imagesize.height = height;
                           imagesize.depth = 1;

                           newImage = allocator.create_image(data, imagesize, VK_FORMAT_R8G8B8A8_UNORM,
                                                             VK_IMAGE_USAGE_SAMPLED_BIT, false);

                           stbi_image_free(data);
                       }
                   },
                   [&](fastgltf::sources::BufferView& view) {
                       auto& bufferView = asset.bufferViews[view.bufferViewIndex];
                       auto& buffer = asset.buffers[bufferView.bufferIndex];

                       std::visit(fastgltf::visitor{
                                      // We only care about VectorWithMime here, because we
                                      // specify LoadExternalBuffers, meaning all buffers
                                      // are already loaded into a vector
                                      [&](fastgltf::sources::Array& array) {
                                          unsigned char* data = stbi_load_from_memory(
                                              (unsigned char*)array.bytes.data() + bufferView.byteOffset,
                                              static_cast<int>(bufferView.byteLength), &width, &height, &nrChannels, 4);
                                          if (data) {
                                              VkExtent3D imagesize;
                                              imagesize.width = width;
                                              imagesize.height = height;
                                              imagesize.depth = 1;

                                              newImage
                                                  = allocator.create_image(data, imagesize, VK_FORMAT_R8G8B8A8_UNORM,
                                                                           VK_IMAGE_USAGE_SAMPLED_BIT, false);

                                              stbi_image_free(data);
                                          }
                                      },
                                      [](auto& arg) {},
                                  },
                                  buffer.data);
                   },
                   [](auto& arg) {},
               },
               image.data);

    // if any of the attempts to load the data failed, we havent written the image
    // so handle is null
    if (newImage.image == VK_NULL_HANDLE) {
        return std::nullopt;
    } else {
        return newImage;
    }
}
