#include "MeshComponent.h"
#include "render/Mesh.h"
#include "render/Material.h"
#include <render/RenderQueue.h>
#include "scene/GameObject.h"
#include "Engine.h"

namespace engine
{
	MeshComponent::MeshComponent(std::shared_ptr<Material> material, std::shared_ptr<Mesh> mesh)
		: m_material(material)
		, m_mesh(mesh)
	{

	}

	void MeshComponent::Update(float deltaTime)
	{
		if (!m_material || !m_mesh)
		{
			return;
		}

		RenderCommand command;
		command.material = m_material.get();
		command.mesh = m_mesh.get();
		command.modelMatrix = GetOwner()->GetWorldTransform();

		auto& renderQueue = Engine::GetInstance().GetRenderQueue();
		renderQueue.Sumbmit(command);
	}
}