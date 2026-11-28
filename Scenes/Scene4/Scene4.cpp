#include "Scene4.h"

namespace
{
	void PushVertex(std::vector<float>& data, const glm::vec3& pos, const glm::vec3& normal, float u, float v)
	{
		data.push_back(pos.x);
		data.push_back(pos.y);
		data.push_back(pos.z);
		data.push_back(normal.x);
		data.push_back(normal.y);
		data.push_back(normal.z);
		data.push_back(u);
		data.push_back(v);
	}

	void AddQuad(
		std::vector<float>& data,
		const glm::vec3& p0,
		const glm::vec3& p1,
		const glm::vec3& p2,
		const glm::vec3& p3,
		float u0, float v0, float u1, float v1)
	{
		glm::vec3 normal = glm::normalize(glm::cross(p1 - p0, p2 - p0));

		PushVertex(data, p0, normal, u0, v0);
		PushVertex(data, p1, normal, u1, v0);
		PushVertex(data, p2, normal, u1, v1);

		PushVertex(data, p0, normal, u0, v0);
		PushVertex(data, p2, normal, u1, v1);
		PushVertex(data, p3, normal, u0, v1);
	}

	void AddTriangle(
		std::vector<float>& data,
		const glm::vec3& p0,
		const glm::vec3& p1,
		const glm::vec3& p2,
		float u0, float v0, float u1, float v1, float u2, float v2)
	{
		glm::vec3 normal = glm::normalize(glm::cross(p1 - p0, p2 - p0));

		PushVertex(data, p0, normal, u0, v0);
		PushVertex(data, p1, normal, u1, v1);
		PushVertex(data, p2, normal, u2, v2);
	}
}

Scene4::Scene4()
{
	pCamera = new CCamera(glm::vec3(1.5f, 3.2f, 16.5f));
	pCamera->MovementSpeed = 20.0f;

	pTimer = new CTimer();
	pTimer->Init();

	pText = new CText();
	pText->InitTextManager();

	pShader = new CShader();
	pShader->LoadShader("Grid", "Scenes/Common/grid.vert", "Scenes/Common/grid.frag");
	pShader->LoadShader("Axis", "Scenes/Common/axis.vert", "Scenes/Common/axis.frag");
	pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");
	pShader->LoadShader("Primitives", "Scenes/Scene4/Primitives.vert", "Scenes/Scene4/Primitives.frag");

	pGridAxis = new CGridAxis(50.0f);

	pTextures = new CTextures();
	pTextures->LoadTextureAnisotropic(0, "Scenes/Scene4/grama.bmp");
	pTextures->LoadTextureAnisotropic(1, "Scenes/Scene4/CasaAtlas.jpg");
	pTextures->LoadTextureAnisotropic(2, "Scenes/Scene4/CRATE.BMP");

	cube.generateCube(1.0f);
	cube.setupBuffers();

	BuildGroundMesh();
	BuildHouseMesh();
}

Scene4::~Scene4()
{
	cube.cleanup();

	if (houseVBO) glDeleteBuffers(1, &houseVBO);
	if (houseVAO) glDeleteVertexArrays(1, &houseVAO);
	if (groundVBO) glDeleteBuffers(1, &groundVBO);
	if (groundVAO) glDeleteVertexArrays(1, &groundVAO);

	delete pCamera;
	delete pShader;
	delete pGridAxis;
	delete pTextures;
	delete pTimer;
	delete pText;
}

void Scene4::BuildGroundMesh()
{
	std::vector<float> vertices;
	const float size = 45.0f;
	const float repeat = 25.0f;

	AddQuad(
		vertices,
		glm::vec3(-size, 0.0f, size),
		glm::vec3(size, 0.0f, size),
		glm::vec3(size, 0.0f, -size),
		glm::vec3(-size, 0.0f, -size),
		0.0f, 0.0f, repeat, repeat
	);

	glGenVertexArrays(1, &groundVAO);
	glGenBuffers(1, &groundVBO);

	glBindVertexArray(groundVAO);
	glBindBuffer(GL_ARRAY_BUFFER, groundVBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));

	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));

	glBindVertexArray(0);
}

void Scene4::BuildHouseMesh()
{
	std::vector<float> v;

	const float x0 = -8.0f;
	const float x1 = -4.0f;
	const float x2 = 0.0f;
	const float x3 = 4.0f;
	const float zF = 3.0f;
	const float zB = -3.0f;
	const float h = 3.5f;
	const float peakY = 5.4f;
	const float eaveX = 0.7f;
	const float eaveZ = 3.65f;
	const float eaveY = 3.09f;

	AddQuad(v, { x0, 0.0f, zF }, { x1, 0.0f, zF }, { x1, h, zF }, { x0, h, zF }, 0.5f, 0.0f, 1.0f, 0.5f);
	AddQuad(v, { x1, 0.0f, zF }, { x2, 0.0f, zF }, { x2, h, zF }, { x1, h, zF }, 0.0f, 0.5f, 0.5f, 1.0f);
	AddQuad(v, { x2, 0.0f, zF }, { x3, 0.0f, zF }, { x3, h, zF }, { x2, h, zF }, 0.0f, 0.0f, 0.5f, 0.5f);

	AddQuad(v, { x3, 0.0f, zB }, { x2, 0.0f, zB }, { x2, h, zB }, { x3, h, zB }, 0.0f, 0.0f, 0.5f, 0.5f);
	AddQuad(v, { x2, 0.0f, zB }, { x1, 0.0f, zB }, { x1, h, zB }, { x2, h, zB }, 0.0f, 0.0f, 0.5f, 0.5f);
	AddQuad(v, { x1, 0.0f, zB }, { x0, 0.0f, zB }, { x0, h, zB }, { x1, h, zB }, 0.0f, 0.0f, 0.5f, 0.5f);

	AddQuad(v, { x0, 0.0f, zB }, { x0, 0.0f, zF }, { x0, h, zF }, { x0, h, zB }, 0.5f, 0.0f, 1.0f, 0.5f);
	AddQuad(v, { x3, 0.0f, zF }, { x3, 0.0f, zB }, { x3, h, zB }, { x3, h, zF }, 0.0f, 0.0f, 0.5f, 0.5f);

	AddTriangle(v, { x0, h, zB }, { x0, h, zF }, { x0, peakY, 0.0f }, 0.0f, 0.0f, 0.5f, 0.0f, 0.25f, 0.5f);
	AddTriangle(v, { x3, h, zF }, { x3, h, zB }, { x3, peakY, 0.0f }, 0.0f, 0.0f, 0.5f, 0.0f, 0.25f, 0.5f);

	AddQuad(
		v,
		{ x0 - eaveX, eaveY,  eaveZ },
		{ x3 + eaveX, eaveY,  eaveZ },
		{ x3 + eaveX, peakY,  0.0f },
		{ x0 - eaveX, peakY,  0.0f },
		0.5f, 0.5f, 1.0f, 1.0f
	);

	AddQuad(
		v,
		{ x3 + eaveX, eaveY, -eaveZ },
		{ x0 - eaveX, eaveY, -eaveZ },
		{ x0 - eaveX, peakY,  0.0f },
		{ x3 + eaveX, peakY,  0.0f },
		0.5f, 0.5f, 1.0f, 1.0f
	);

	houseVertexCount = static_cast<int>(v.size() / 8);

	glGenVertexArrays(1, &houseVAO);
	glGenBuffers(1, &houseVBO);

	glBindVertexArray(houseVAO);
	glBindBuffer(GL_ARRAY_BUFFER, houseVBO);
	glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(float), v.data(), GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));

	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));

	glBindVertexArray(0);
}

void Scene4::DrawScene(float deltaTime)
{
	pTimer->Update();

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();
	glm::mat4 model = glm::mat4(1.0f);

	pShader->Use("Primitives");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);
	pShader->SetBool("isTextured", true);
	pShader->SetVec4("Color", glm::vec4(1.0f));
	pShader->SetInt("Texture0", 0);

	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(0);
	pShader->SetMat4("model", glm::mat4(1.0f));
	glBindVertexArray(groundVAO);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glBindVertexArray(0);

	glDisable(GL_CULL_FACE);
	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(1);
	pShader->SetMat4("model", glm::mat4(1.0f));
	glBindVertexArray(houseVAO);
	glDrawArrays(GL_TRIANGLES, 0, houseVertexCount);
	glBindVertexArray(0);
	glEnable(GL_CULL_FACE);

	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(2);

	model = glm::translate(glm::mat4(1.0f), glm::vec3(8.0f, 2.0f, -0.5f));
	model = glm::scale(model, glm::vec3(2.2f, 4.0f, 2.2f));
	pShader->SetMat4("model", model);
	cube.render();

	model = glm::translate(glm::mat4(1.0f), glm::vec3(6.2f, 0.7f, 0.35f));
	model = glm::scale(model, glm::vec3(1.4f, 1.4f, 1.4f));
	pShader->SetMat4("model", model);
	cube.render();

	model = glm::translate(glm::mat4(1.0f), glm::vec3(6.35f, 2.1f, 0.2f));
	model = glm::scale(model, glm::vec3(1.4f, 1.4f, 1.4f));
	pShader->SetMat4("model", model);
	cube.render();

	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH), 0.0f, static_cast<float>(SCR_HEIGHT));

	pShader->Use("Text2D");
	pShader->SetMat4("projection", projection);
	pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);

	pText->RenderText(std::format("FPS: {0:.0f}\tTimer: {1:.2f}s", pTimer->GetFPS(), pTimer->GetTime() / 1000.0f), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}

void Scene4::ProcessSceneInput(GLFWwindow* window, float deltaTime)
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

void Scene4::DrawTree(glm::vec3 pos, glm::vec3 size)
{
}