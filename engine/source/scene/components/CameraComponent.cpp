#include "scene/components/CameraComponent.h"
#include "scene/GameObject.h"
#include <glm/glm/gtc/matrix_transform.hpp>
#include <glm/glm/gtc/quaternion.hpp>

namespace engine
{
	void CameraComponent::Update(float deltaTime)
	{

	}

	glm::mat4 CameraComponent::GetViewMatrix() const
	{
		glm::mat4 mat = glm::mat4(1.0f);
		mat = glm::mat4_cast(m_owner->GetRotation());

		mat = glm::translate(mat, m_owner->GetPosition());


		if (m_owner->GetParent())
		{
			mat = m_owner->GetParent()->GetWorldTransform() * mat;
		}

		return glm::inverse(mat);

	}

	glm::mat4 CameraComponent::GetProjectionMatrix(float aspect) const 
	{
		return glm::perspective( glm::radians(m_fov), aspect, m_near, m_far);
	}
}