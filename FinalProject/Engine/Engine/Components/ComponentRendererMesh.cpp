#include "ComponentRendererMesh.h"
#include "glm/gtx/transform.hpp"

void ComponentRendererMesh::Init(rapidjson::Value& serializedData) {
	_mesh = sre::Mesh::create()
        .withPositions(positions)
        .withUVs(uvs)
        .withIndices(idxs, sre::MeshTopology::Triangles, 0)
        .build();
    _material = sre::Shader::getUnlit()->createMaterial();

    _texture = sre::Texture::create().withFile("data/decorations.png")
        .withGenerateMipmaps(false)
        .withFilterSampling(false)
        .build();
    _material->setTexture(_texture);
}

/// <summary>
/// Creates a mesh with one quad per tile. Assigns the texture per quad randomly to one of the sprites in the decorations.png texture
/// </summary>
/// <param name="layout"> Level layout </param>
void ComponentRendererMesh::CreateTilemapMesh(std::vector<std::vector<int>> layout)
{
    int rows = static_cast<int>(layout.size());
    int cols = (rows > 0) ? static_cast<int>(layout[0].size()) : 0;

    float quadSizeX = 1.0f / cols;
    float quadSizeY = 1.0f / rows;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {

            float posX = j * quadSizeX;
            float posY = i * quadSizeY;

            // Quad vertices
            std::vector<glm::vec3> positions = {
                {posX, posY, 0.0f},
                {posX + quadSizeX, posY, 0.0f},
                {posX + quadSizeX, posY + quadSizeY, 0.0f},
                {posX, posY + quadSizeY, 0.0f}
            };

            std::vector<uint32_t> indices = { 0, 1, 2, 0, 2, 3 };

            // Set UVs randomly
            // There are 12 possible tiles
            int randomIdx = rand() % 12;
            std::vector<glm::vec4> uvs = {
                glm::vec4(max.x + (randomIdx * (tileSize.x / textureSize.x)), max.y + (1 * (tileSize.y / textureSize.y)), 0, 0),
                glm::vec4(min.x + (randomIdx * (tileSizeWithBorder.x / textureSize.x)), max.y + (1 * (tileSize.y / textureSize.y)), 0, 0),
                glm::vec4(min.x + (randomIdx * (tileSizeWithBorder.x / textureSize.x)), min.y + (1 * (tileSizeWithBorder.y / textureSize.y)), 0, 0),
                glm::vec4(max.x + (randomIdx * (tileSize.x / textureSize.x)), min.y + (1 * (tileSizeWithBorder.y / textureSize.y)), 0, 0),
            };

            // build mesh for each quad
            _mesh = sre::Mesh::create()
                .withPositions(positions)
                .withIndices(indices)
                .withUVs(uvs)
                .build();
        }
    }
}


void ComponentRendererMesh::Update(float deltaTime) {

}

void ComponentRendererMesh::Render(sre::RenderPass& renderPass) {
    renderPass.draw(_mesh, ComponentRendererMesh::GetGameObject().lock()->transform, _material);
}