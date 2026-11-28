#include "Scene2.h"
#include <cmath>

Scene2::Scene2()
{
	pCamera = new CCamera(glm::vec3(0.0f, 4.0f, 14.0f));
	pCamera->MovementSpeed = 20.0f;

	pTimer = new CTimer();
	pTimer->Init();

	pText = new CText();
	pText->InitTextManager();

	pShader = new CShader();
	pShader->LoadShader("Grid", "Scenes/Common/grid.vert", "Scenes/Common/grid.frag");
	pShader->LoadShader("Axis", "Scenes/Common/axis.vert", "Scenes/Common/axis.frag");
	pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");
	pShader->LoadShader("Primitives", "Scenes/Scene2/Primitives.vert", "Scenes/Scene2/Primitives.frag");

	pGridAxis = new CGridAxis(50.0f);

	pTextures = new CTextures();

	plane.generatePlane(60.0f, 60.0f);
	plane.setupBuffers();

	cube.generateCube(1.0f);
	cube.setupBuffers();

	sphere.generateSphere(1.0f);
	sphere.setupBuffers();

	cylinder.generateCylinder(0.5f, 2.0f);
	cylinder.setupBuffers();

	cone.generateCone(1.8f, 3.0f);
	cone.setupBuffers();
}

Scene2::~Scene2()
{
	plane.cleanup();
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

void Scene2::DrawScene(float deltaTime)
{
	pTimer->Update();

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();
	glm::mat4 model = glm::mat4(1.0f);

	float time = static_cast<float>(glfwGetTime());

	pShader->Use("Primitives");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);
	pShader->SetBool("isTextured", false);

	model = glm::mat4(1.0f);
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.95f, 0.95f, 1.0f, 1.0f));
	plane.render();

	DrawTree(glm::vec3(-4.5f, 0.0f, 4.5f), glm::vec3(1.1f, 1.2f, 1.1f));
	DrawTree(glm::vec3(-7.0f, 0.0f, 0.0f), glm::vec3(1.3f, 1.4f, 1.3f));
	DrawTree(glm::vec3(-4.0f, 0.0f, -4.5f), glm::vec3(1.4f, 1.5f, 1.4f));
	DrawTree(glm::vec3(1.0f, 0.0f, -6.5f), glm::vec3(1.2f, 1.3f, 1.2f));
	DrawTree(glm::vec3(8.5f, 0.0f, -5.0f), glm::vec3(1.1f, 1.2f, 1.1f));
	DrawTree(glm::vec3(-9.5f, 0.0f, -7.5f), glm::vec3(1.5f, 1.6f, 1.5f));

	float swayAngle = sin(time * 2.5f) * 22.5f;
	DrawSnowman(glm::vec3(3.0f, 0.0f, 2.0f), swayAngle);

	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH), 0.0f, static_cast<float>(SCR_HEIGHT));

	pShader->Use("Text2D");
	pShader->SetMat4("projection", projection);
	pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);

	pText->RenderText(std::format("FPS: {0:.0f}\tTimer: {1:.2f}s", pTimer->GetFPS(), pTimer->GetTime() / 1000.0f), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}

void Scene2::ProcessSceneInput(GLFWwindow* window, float deltaTime)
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

void Scene2::DrawTree(glm::vec3 pos, glm::vec3 size)
{
	glm::mat4 base = glm::mat4(1.0f);
	base = glm::translate(base, pos);
	base = glm::scale(base, size);

	glm::mat4 model = glm::translate(base, glm::vec3(0.0f, 1.0f, 0.0f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.95f, 0.45f, 0.05f, 1.0f));
	cylinder.render();

	model = glm::translate(base, glm::vec3(0.0f, 3.2f, 0.0f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.0f, 0.65f, 0.0f, 1.0f));
	cone.render();

	model = glm::translate(base, glm::vec3(0.0f, 5.2f, 0.0f));
	model = glm::scale(model, glm::vec3(0.75f, 0.9f, 0.75f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.0f, 0.8f, 0.0f, 1.0f));
	cone.render();
}

void Scene2::DrawSnowman(glm::vec3 pos, float angleDeg)
{
	glm::mat4 base = glm::mat4(1.0f);
	base = glm::translate(base, pos);
	base = glm::rotate(base, glm::radians(angleDeg), glm::vec3(0.0f, 0.0f, 1.0f));

	glm::mat4 model = glm::translate(base, glm::vec3(0.0f, 1.1f, 0.0f));
	model = glm::scale(model, glm::vec3(1.1f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.92f, 0.94f, 0.98f, 1.0f));
	sphere.render();

	model = glm::translate(base, glm::vec3(0.0f, 2.55f, 0.0f));
	model = glm::scale(model, glm::vec3(0.75f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.92f, 0.94f, 0.98f, 1.0f));
	sphere.render();

	model = glm::translate(base, glm::vec3(0.0f, 2.75f, 0.72f));
	model = glm::scale(model, glm::vec3(0.11f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.9f, 0.1f, 0.1f, 1.0f));
	sphere.render();

	model = glm::translate(base, glm::vec3(0.0f, 2.38f, 0.74f));
	model = glm::scale(model, glm::vec3(0.11f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.9f, 0.1f, 0.1f, 1.0f));
	sphere.render();

	model = glm::translate(base, glm::vec3(0.0f, 3.65f, 0.0f));
	model = glm::scale(model, glm::vec3(0.52f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.94f, 0.96f, 1.0f, 1.0f));
	sphere.render();

	model = glm::translate(base, glm::vec3(-0.18f, 3.78f, 0.48f));
	model = glm::scale(model, glm::vec3(0.08f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.05f, 0.05f, 0.05f, 1.0f));
	sphere.render();

	model = glm::translate(base, glm::vec3(0.18f, 3.78f, 0.48f));
	model = glm::scale(model, glm::vec3(0.08f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.05f, 0.05f, 0.05f, 1.0f));
	sphere.render();

	model = glm::translate(base, glm::vec3(0.0f, 3.63f, 0.65f));
	model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	model = glm::scale(model, glm::vec3(0.06f, 0.15f, 0.06f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(1.0f, 0.5f, 0.0f, 1.0f));
	cone.render();

	model = glm::translate(base, glm::vec3(0.0f, 4.12f, 0.0f));
	model = glm::scale(model, glm::vec3(1.35f, 0.07f, 1.35f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.15f, 0.25f, 0.95f, 1.0f));
	cylinder.render();

	model = glm::translate(base, glm::vec3(0.0f, 4.55f, 0.0f));
	model = glm::scale(model, glm::vec3(0.8f, 0.4f, 0.8f));
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.25f, 0.35f, 1.0f, 1.0f));
	cylinder.render();
}