#include "TestObject.h"
#include <GLFW/glfw3.h>

TestObject::TestObject()
{
}

void TestObject::Update(float deltaTime)
{
	GameObject::Update(deltaTime);

	auto position = GetPosition();
	auto& input = engine::Engine::GetInstance().GetInputManager();
	SetScale(glm::vec3(0.5, 0.5, 1));
}