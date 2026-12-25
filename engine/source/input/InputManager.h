#pragma once

#include <array>
#include <glm/glm/vec2.hpp>

namespace engine
{
	class InputManager
	{
	private:
		InputManager() = default;
		InputManager(const InputManager&) = delete;
		InputManager(InputManager&&) = delete;
		InputManager& operator=(const InputManager&) = delete;
		InputManager& operator=(InputManager&&) = delete;

	public:
		void SetKeyPressed(int key, bool pressed);
		bool IsKeyPressed(int key);

		void SetMouseButtonPressed(int button, bool pressed);
		bool IsMouseButtonPressed(int button);

		void SetMousePositionOld(const glm::vec2& pos);
		const glm::vec2& GetMousePositionOld() const;

		void SetMousePositionCurrent(const glm::vec2& pos);
		const glm::vec2& GetMousePositionCurrent() const;

	private:
		std::array<bool, 256> m_keys = { false };
		std::array<bool, 16> m_MouseKeys = { false };

		glm::vec2 m_mousePositionOld = glm::vec2(0);
		glm::vec2 m_mousePositionCurrent = glm::vec2(0); 

		friend class Engine;
	};
}