#include "Model.h"

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include <functional>
#include <glm/glm.hpp>

#include "model/Mesh.h"
#include "model/Vertex.h"
#include "render/Shader.h"

namespace {
glm::vec3 toGlm(const aiVector3D& v) {
    return {v.x, v.y, v.z};
}
}

Model::Model() = default;
Model::~Model() = default;

void Model::resetBounds() {
    m_hasBounds = false;
    m_min = glm::vec3(0.0f);
    m_max = glm::vec3(0.0f);
    m_center = glm::vec3(0.0f);
    m_radius = 1.0f;
}

void Model::expandBounds(const glm::vec3& p) {
    if (!m_hasBounds) {
        m_min = p;
        m_max = p;
        m_hasBounds = true;
        return;
    }
    m_min = glm::min(m_min, p);
    m_max = glm::max(m_max, p);
}

bool Model::loadModel(const std::string& path, std::string* error) {
    m_meshes.clear();
    resetBounds();

    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(
        path,
        aiProcess_Triangulate |
            aiProcess_GenSmoothNormals |
            aiProcess_JoinIdenticalVertices |
            aiProcess_ImproveCacheLocality |
            aiProcess_OptimizeMeshes |
            aiProcess_SortByPType);

    if (!scene || !scene->mRootNode) {
        if (error) *error = importer.GetErrorString();
        return false;
    }

    std::function<void(aiNode*)> processNode = [&](aiNode* node) {
        for (unsigned int i = 0; i < node->mNumMeshes; ++i) {
            const aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];

            std::vector<Vertex> vertices;
            vertices.reserve(mesh->mNumVertices);

            for (unsigned int v = 0; v < mesh->mNumVertices; ++v) {
                Vertex vert;
                vert.position = toGlm(mesh->mVertices[v]);
                expandBounds(vert.position);

                if (mesh->HasNormals()) {
                    vert.normal = toGlm(mesh->mNormals[v]);
                } else {
                    vert.normal = {0.0f, 1.0f, 0.0f};
                }

                if (mesh->HasTextureCoords(0)) {
                    vert.texCoord = {mesh->mTextureCoords[0][v].x, mesh->mTextureCoords[0][v].y};
                } else {
                    vert.texCoord = {0.0f, 0.0f};
                }
                vertices.push_back(vert);
            }

            std::vector<unsigned int> indices;
            indices.reserve(mesh->mNumFaces * 3);
            for (unsigned int f = 0; f < mesh->mNumFaces; ++f) {
                const aiFace& face = mesh->mFaces[f];
                for (unsigned int j = 0; j < face.mNumIndices; ++j) {
                    indices.push_back(face.mIndices[j]);
                }
            }

            m_meshes.push_back(std::make_unique<Mesh>(std::move(vertices), std::move(indices)));
        }

        for (unsigned int c = 0; c < node->mNumChildren; ++c) {
            processNode(node->mChildren[c]);
        }
    };

    processNode(scene->mRootNode);

    if (m_hasBounds) {
        m_center = (m_min + m_max) * 0.5f;
        m_radius = glm::length(m_max - m_center);
        if (m_radius < 1e-4f) m_radius = 1.0f;
    }

    return !m_meshes.empty();
}

void Model::draw(const Shader& shader) const {
    for (const auto& mesh : m_meshes) {
        mesh->draw(shader);
    }
}
