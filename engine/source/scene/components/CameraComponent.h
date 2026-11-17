#pragma once

#include "scene/Component.h"
#include <glm/glm/mat4x4.hpp>

namespace engine 
{
	class CameraComponent : public Component
	{
		COMPONENT(CameraComponent)

	public:
		void Update(float deltaTime) override;

		glm::mat4 GetViewMatrix() const;
		glm::mat4 GetProjectionMatrix() const;
	};
}