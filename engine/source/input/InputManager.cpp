#include "input/InputManager.h"

namespace engine
{
	void InputManager::SetKeyPressed(int key, bool pressed)
	{
		if (key < 0 || key >= (int)m_keys.size())
			return;

		m_keys[key] = pressed;
	}

	bool InputManager::IsKeyPressed(int key)
	{
		if (key < 0 || key >= (int)m_keys.size())
			return false;

		return m_keys[key];
	}

	void InputManager::SetMouseButtonPressed(int button, bool pressed)
	{
		if (button < 0 || button >= (int)m_MouseKeys.size())
			return;

		m_MouseKeys[button] = pressed;
	}

	bool InputManager::IsMouseButtonPressed(int button)
	{
		if (button < 0 || button >= (int)m_MouseKeys.size())
			return false;

		return m_MouseKeys[button];
	}

	void InputManager::SetMousePositionOld(const glm::vec2& pos)
	{
		m_mousePositionOld = pos;
	}

	const glm::vec2& InputManager::GetMousePositionOld() const
	{
		return m_mousePositionOld;
	}

	void InputManager::SetMousePositionCurrent(const glm::vec2& pos)
	{
		m_mousePositionCurrent = pos;
	}

	const glm::vec2& InputManager::GetMousePositionCurrent() const
	{
		return m_mousePositionCurrent;
	}
}
