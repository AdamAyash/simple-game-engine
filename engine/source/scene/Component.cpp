#include "Component.h"
#include "GameObject.h"

namespace engine
{
	size_t Component::nextId = 1;

	GameObject* Component::GetOwner()
	{
		return m_owner;
	}
}