#include "Scene8.h"
#include <fstream>
#include <iostream>
#include <sstream>

Scene8::Scene8()
{
	pCamera = new CCamera(glm::vec3(0.0f, 8.0f, 24.0f));
	pCamera->MovementSpeed = 20.0f;

	pTimer = new CTimer();
	pTimer->Init();

	pText = new CText();
	pText->InitTextManager();

	pShader = new CShader();
	pShader->LoadShader("Grid", "Scenes/Common/grid.vert", "Scenes/Common/grid.frag");
	pShader->LoadShader("Axis", "Scenes/Common/axis.vert", "Scenes/Common/axis.frag");
	pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");
	pShader->LoadShader("Primitives", "Scenes/Scene8/Primitives.vert", "Scenes/Scene8/Primitives.frag");

	pGridAxis = new CGridAxis(50.0f);

	pTextures = new CTextures();
	pTextures->LoadTextureAnisotropic(0, "Scenes/Textures/grass.BMP");
	pTextures->LoadTextureAnisotropic(1, "Scenes/Scene8/CasaTex.jpg");

	BuildGroundMesh();
	LoadCasaTxt("Scenes/Scene8/Casa.txt");
}

Scene8::~Scene8()
{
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

void Scene8::BuildGroundMesh()
{
	const float size = 60.0f;
	const float repeat = 20.0f;

	float vertices[] = {
		-size, 0.0f,  size,   0.0f, 1.0f, 0.0f,   0.0f,   0.0f,
		 size, 0.0f,  size,   0.0f, 1.0f, 0.0f,   repeat, 0.0f,
		 size, 0.0f, -size,   0.0f, 1.0f, 0.0f,   repeat, repeat,

		-size, 0.0f,  size,   0.0f, 1.0f, 0.0f,   0.0f,   0.0f,
		 size, 0.0f, -size,   0.0f, 1.0f, 0.0f,   repeat, repeat,
		-size, 0.0f, -size,   0.0f, 1.0f, 0.0f,   0.0f,   repeat
	};

	glGenVertexArrays(1, &groundVAO);
	glGenBuffers(1, &groundVBO);

	glBindVertexArray(groundVAO);
	glBindBuffer(GL_ARRAY_BUFFER, groundVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));

	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));

	glBindVertexArray(0);
}

void Scene8::LoadCasaTxt(const std::string& path)
{
	std::ifstream file(path);
	if (!file.is_open())
	{
		std::cerr << "Erro ao abrir arquivo: " << path << std::endl;
		return;
	}

	std::vector<float> rawValues;
	std::string line;

	while (std::getline(file, line))
	{
		for (char& c : line)
		{
			if (c == ',')
				c = ' ';
		}

		std::stringstream ss(line);
		float val;
		while (ss >> val)
			rawValues.push_back(val);
	}

	std::vector<float> gpuVertices;
	gpuVertices.reserve((rawValues.size() / 5) * 8);

	for (size_t i = 0; i + 14 < rawValues.size(); i += 15)
	{
		glm::vec3 p0(rawValues[i], rawValues[i + 1], rawValues[i + 2]);
		glm::vec2 uv0(rawValues[i + 3], rawValues[i + 4]);

		glm::vec3 p1(rawValues[i + 5], rawValues[i + 6], rawValues[i + 7]);
		glm::vec2 uv1(rawValues[i + 8], rawValues[i + 9]);

		glm::vec3 p2(rawValues[i + 10], rawValues[i + 11], rawValues[i + 12]);
		glm::vec2 uv2(rawValues[i + 13], rawValues[i + 14]);

		glm::vec3 normal = glm::cross(p1 - p0, p2 - p0);
		float len = glm::length(normal);
		normal = (len > 1e-6f) ? (normal / len) : glm::vec3(0.0f, 1.0f, 0.0f);

		auto push = [&](const glm::vec3& p, const glm::vec2& uv)
			{
				gpuVertices.push_back(p.x);
				gpuVertices.push_back(p.y);
				gpuVertices.push_back(p.z);
				gpuVertices.push_back(normal.x);
				gpuVertices.push_back(normal.y);
				gpuVertices.push_back(normal.z);
				gpuVertices.push_back(uv.x);
				gpuVertices.push_back(uv.y);
			};

		push(p0, uv0);
		push(p1, uv1);
		push(p2, uv2);
	}

	houseVertexCount = static_cast<int>(gpuVertices.size() / 8);

	glGenVertexArrays(1, &houseVAO);
	glGenBuffers(1, &houseVBO);

	glBindVertexArray(houseVAO);
	glBindBuffer(GL_ARRAY_BUFFER, houseVBO);
	glBufferData(GL_ARRAY_BUFFER, gpuVertices.size() * sizeof(float), gpuVertices.data(), GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));

	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));

	glBindVertexArray(0);
}

void Scene8::DrawScene(float deltaTime)
{
	pTimer->Update();

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();

	pShader->Use("Axis");
	pShader->SetMat4("uProj", projection);
	pShader->SetMat4("uView", view);
	pGridAxis->DrawAxis();

	glPolygonMode(GL_FRONT_AND_BACK, bWireframe ? GL_LINE : GL_FILL);

	pShader->Use("Primitives");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);
	pShader->SetMat4("model", glm::mat4(1.0f));
	pShader->SetBool("isTextured", true);
	pShader->SetVec4("Color", glm::vec4(1.0f));
	pShader->SetInt("Texture0", 0);

	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(0);
	glBindVertexArray(groundVAO);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glBindVertexArray(0);

	glDisable(GL_CULL_FACE);
	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(1);
	glBindVertexArray(houseVAO);
	glDrawArrays(GL_TRIANGLES, 0, houseVertexCount);
	glBindVertexArray(0);
	glEnable(GL_CULL_FACE);

	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH), 0.0f, static_cast<float>(SCR_HEIGHT));

	pShader->Use("Text2D");
	pShader->SetMat4("projection", projection);
	pShader->SetVec3("textColor", 1.0f, 1.0f, 0.0f);

	pText->RenderText(bWireframe ? "[TAB] Modo FILL" : "[TAB] Modo LINE", 5.0f, 70.0f, 0.3f);
	pText->RenderText(std::format("Player Position: {:.2f}, {:.2f}, {:.2f}", pCamera->Position.x, pCamera->Position.y, pCamera->Position.z), 5.0f, 40.0f, 0.3f);
	pText->RenderText(std::format("FPS: {:.0f} --- Timer: {:.1f} segundos", pTimer->GetFPS(), pTimer->GetTime() / 1000.0f), 5.0f, 15.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}

void Scene8::ProcessSceneInput(GLFWwindow* window, float deltaTime)
{
	InputManager& input = InputManager::GetInstance();

	if (input.IsKeyJustPressed(GLFW_KEY_TAB))
		bWireframe = !bWireframe;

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