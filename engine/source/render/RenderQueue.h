#pragma once

#include <vector>
#include <glm/glm/mat4x4.hpp>

namespace engine
{
	class Mesh;
	class Material;
	class GraphicsAPI;

	struct RenderCommand
	{
		Mesh* mesh = nullptr;
		Material* material = nullptr;
		glm::mat4 modelMatrix;
	};

	class RenderQueue
	{
	public:
		void Sumbmit(const RenderCommand& command);
		void Draw(GraphicsAPI& graphicsAPI);
	private:
		std::vector<RenderCommand> m_commands;
	};
}