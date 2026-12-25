#pragma once

#include "Component.h"
#include <string>
#include <vector>
#include <memory>
#include <glm/glm/vec3.hpp>
#include <glm/glm/mat4x4.hpp>
#include <glm/glm/ext/quaternion_float.hpp>

namespace engine
{
	class GameObject
	{
	protected:
		GameObject() = default;

	public:
		virtual ~GameObject() = default;
		virtual void Update(float deltaTime);
		const std::string& GetName() const;
		void SetName(const std::string& name);
		GameObject* GetParent();
		bool IsAlive() const;
		void MarkForDestroy();

		void AddComponent(Component* component);
		template<typename T, typename = typename std::enable_if<std::is_base_of_v<Component, T>>>
		T* GetComponent()
		{
			size_t typeId = Component::StaticTypeId<T>();

			for (auto& component : m_components)
			{
				if (component->GetTypeId() == typeId)
					return static_cast<T*>(component.get());
			}

			return nullptr;
		}

		const glm::vec3& GetPosition() const;
		void SetPosition(glm::vec3& position);

		const glm::quat& GetRotation() const;
		void SetRotation(glm::quat& rotation);

		const glm::vec3& GetScale() const;
		void SetScale(glm::vec3& scale);

		glm::mat4 GetLocalTransform() const;
		glm::mat4 GetWorldTransform() const;

	private:
		std::string m_name;
		GameObject* m_parent = nullptr;
		std::vector<std::unique_ptr<GameObject>> m_childern;
		std::vector<std::unique_ptr<Component>> m_components;
		bool m_isAlive = true;

		glm::vec3 m_position = glm::vec3(0.f);
		glm::quat m_rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
		glm::vec3 m_scale = glm::vec3(1.f);

		friend class Scene;
	};
}