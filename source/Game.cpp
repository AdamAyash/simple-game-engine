#include "Game.h"
#include <iostream>
#include "TestObject.h"

bool Game::Init() 
{
	m_scene = new engine::Scene();

	auto camera = m_scene->CreateObject("Camera");
	camera->SetPosition(glm::vec3(0.0f, 0.0f, 2.0f));
	camera->AddComponent(new engine::CameraComponent());
	camera->AddComponent(new engine::PlayerControllerComponent);

	m_scene->SetMainCamera(camera);
	m_scene->CreateObject<TestObject>("TestObject");

	auto vertexShader = R"(
	#version 330 core
	layout (location = 0) in vec3 oPosition;
	layout (location = 1) in vec3 oColor;

	uniform mat4 uModel;
	uniform mat4 uView;
	uniform mat4 uProjection;

	out vec3 ouputColor; 
	
	void main()
	{
		gl_Position = uProjection * uView * uModel * vec4(oPosition, 1.0);
		ouputColor = oColor;
	}
)";

	auto fragmentShader = R"(
	#version 330 core
	out vec4 color;
	in vec3	ouputColor;

	void main()
	{
		color = vec4(ouputColor, 1.0);
	}
)";

	auto& grpahicsAPI = engine::Engine::GetInstance().GetGraphicsAPI();
	auto shaderProgram = grpahicsAPI.CreateShaderProgram(vertexShader, fragmentShader);

	auto material = std::make_shared<engine::Material>();
	material->SetShaderProgram(shaderProgram);

	std::vector<float> vertices =
	{
		0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f,
		-0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
		-0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
		0.5f, -0.5f, 0.5f, 1.0f, 1.0f, 0.0f,

		0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
		-0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
		-0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f,
		0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.0f
	};

	std::vector<unsigned int> indices =
	{
		0, 1, 2,
		0, 2, 3,
		4, 5, 1,
		4, 1, 0,
		4,0,3,
		4, 3, 7,
		1, 5, 6,
		1, 6, 2,
		3, 2, 6,
		3, 6, 7,
		4, 7, 6,
		4, 6, 5
	};

	engine::VertexLayout vertexLayout;
	vertexLayout.elements.push_back({
		0,
		3,
		GL_FLOAT,
		0
		});

	vertexLayout.elements.push_back({
	1,
	3,
	GL_FLOAT,
	sizeof(float) * 3
		});

	vertexLayout.stride = sizeof(float) * 6;
	auto mesh = std::make_shared<engine::Mesh>(vertexLayout, vertices, indices);

	auto objectA = m_scene->CreateObject("ObjectA");
	objectA->AddComponent(new engine::MeshComponent(material, mesh));
	objectA->SetPosition(glm::vec3(0.0f, 2.0f, 0.0f));

	auto objectB = m_scene->CreateObject("ObjectA");
	objectB->AddComponent(new engine::MeshComponent(material, mesh));
	objectB->SetPosition(glm::vec3(0.0f, 2.0f, 2.0f));

	engine::Engine::GetInstance().SetScene(m_scene);

	return true;
}

void Game::Update(float deltaTime)
{
	m_scene->Update(deltaTime);
}

void Game::Destroy()
{

}