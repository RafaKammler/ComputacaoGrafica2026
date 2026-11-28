#include "Scene3.h"
#include <algorithm>
#include <random>

Scene3::Scene3()
{
	pCamera = new CCamera(glm::vec3(0.0f, 5.5f, 16.0f));
	pCamera->MovementSpeed = 20.0f;

	pTimer = new CTimer();
	pTimer->Init();

	pText = new CText();
	pText->InitTextManager();

	pShader = new CShader();
	pShader->LoadShader("Grid", "Scenes/Common/grid.vert", "Scenes/Common/grid.frag");
	pShader->LoadShader("Axis", "Scenes/Common/axis.vert", "Scenes/Common/axis.frag");
	pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");
	pShader->LoadShader("Primitives", "Scenes/Scene3/Primitives.vert", "Scenes/Scene3/Primitives.frag");

	pGridAxis = new CGridAxis(50.0f);
	pTextures = new CTextures();

	cube.generateCube(1.0f);
	cube.setupBuffers();

	sphere.generateSphere(1.0f);
	sphere.setupBuffers();

	cylinder.generateCylinder(0.5f, 3.0f);
	cylinder.setupBuffers();

	cone.generateCone(2.0f, 3.0f);
	cone.setupBuffers();

	ResetSimulation();
}

Scene3::~Scene3()
{
	cube.cleanup();
	sphere.cleanup();
	cylinder.cleanup();
	cone.cleanup();

	delete pCamera;
	delete pShader;
	delete pGridAxis;
	delete pTextures;
	delete pTimer;
	delete pText;
}

void Scene3::ResetSimulation()
{
	cubes.clear();
	for (int i = 0; i < 5; ++i)
		stackCounts[i] = 0;
	spawnTimer = 0.0f;
}

void Scene3::SpawnRandomCube()
{
	static std::mt19937 rng(std::random_device{}());

	std::vector<int> available;
	for (int i = 0; i < 5; ++i)
	{
		if (stackCounts[i] < 10)
			available.push_back(i);
	}

	if (available.empty())
	{
		ResetSimulation();
		return;
	}

	std::uniform_int_distribution<size_t> distCol(0, available.size() - 1);
	std::uniform_real_distribution<float> distColor(0.15f, 1.0f);

	int col = available[distCol(rng)];
	float targetY = static_cast<float>(stackCounts[col]) * 1.0f + 0.5f;
	glm::vec4 color(distColor(rng), distColor(rng), distColor(rng), 1.0f);

	cubes.push_back({ col, 11.5f, targetY, color });
	stackCounts[col]++;
}

void Scene3::DrawScene(float deltaTime)
{
	pTimer->Update();

	spawnTimer += deltaTime;
	if (spawnTimer >= 1.0f)
	{
		spawnTimer -= 1.0f;
		SpawnRandomCube();
	}

	for (auto& c : cubes)
	{
		if (c.currentY > c.targetY)
			c.currentY = max(c.targetY, c.currentY - 12.0f * deltaTime);
	}

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();
	glm::mat4 model = glm::mat4(1.0f);

	pShader->Use("Primitives");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);
	pShader->SetBool("isTextured", false);

	glm::vec4 frameColor(0.45f, 0.45f, 0.45f, 1.0f);
	pShader->SetVec4("Color", frameColor);

	model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -0.15f, 0.0f));
	model = glm::scale(model, glm::vec3(6.2f, 0.3f, 1.2f));
	pShader->SetMat4("model", model);
	cube.render();

	model = glm::translate(glm::mat4(1.0f), glm::vec3(-3.0f, 5.2f, 0.0f));
	model = glm::scale(model, glm::vec3(0.25f, 11.0f, 1.2f));
	pShader->SetMat4("model", model);
	cube.render();

	model = glm::translate(glm::mat4(1.0f), glm::vec3(3.0f, 5.2f, 0.0f));
	model = glm::scale(model, glm::vec3(0.25f, 11.0f, 1.2f));
	pShader->SetMat4("model", model);
	cube.render();

	for (const auto& c : cubes)
	{
		float x = (static_cast<float>(c.col) - 2.0f) * 1.15f;
		model = glm::translate(glm::mat4(1.0f), glm::vec3(x, c.currentY, 0.0f));
		pShader->SetMat4("model", model);
		pShader->SetVec4("Color", c.color);
		cube.render();
	}

	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH), 0.0f, static_cast<float>(SCR_HEIGHT));

	pShader->Use("Text2D");
	pShader->SetMat4("projection", projection);
	pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);

	pText->RenderText(std::format("Cubos: {0}/50", cubes.size()), 5.0f, 30.0f, 0.3f);
	pText->RenderText(std::format("FPS: {0:.0f}\tTimer: {1:.2f}s", pTimer->GetFPS(), pTimer->GetTime() / 1000.0f), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}

void Scene3::ProcessSceneInput(GLFWwindow* window, float deltaTime)
{
	InputManager& input = InputManager::GetInstance();

	if (input.IsKeyPressed(GLFW_KEY_W))
		pCamera->ProcessKeyboard(FORWARD, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_S))
		pCamera->ProcessKeyboard(BACKWARD, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_A))
		pCamera->ProcessKeyboard(LEFT, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_D))
		pCamera->ProcessKeyboard(RIGHT, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_E))
		pCamera->ProcessKeyboard(UP, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_Q))
		pCamera->ProcessKeyboard(DOWN, deltaTime);

	if (input.IsKeyPressed(GLFW_KEY_LEFT_SHIFT))
		pCamera->MovementSpeed = SPEED_MULTIPLIER;
	else
		pCamera->MovementSpeed = SPEED;

	glm::vec2 mouseDelta = input.GetMouseDelta();
	if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f)
		pCamera->ProcessMouseMovement(mouseDelta.x, mouseDelta.y);

	float scrollOffset = input.GetScrollOffset();
	if (scrollOffset != 0.0f)
		pCamera->ProcessMouseScroll(scrollOffset);
}

void Scene3::DrawTree(glm::vec3 pos, glm::vec3 size)
{
}