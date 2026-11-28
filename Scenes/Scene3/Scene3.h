#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"

#include "Engine/CPrimitives.h"



class Scene3 : public CSceneBase
{
public:
		Scene3();
		~Scene3();

		virtual void DrawScene(float deltaTime);
        virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

		void DrawTree(glm::vec3 pos, glm::vec3 size = glm::vec3(1.0f, 1.0f, 1.0));

private:

	// Camera
	CCamera* pCamera;

	// Axis
	CGridAxis* pGridAxis;

	// Shader
	CShader* pShader;

	// Textures
	CTextures* pTextures;

	// Timer
	CTimer* pTimer;			

	// Texto
	CText* pText;			

	// Primitivas
	CPrimitives cube, sphere, cylinder, cone, plane;

	struct StackCube {
		int col;
		float currentY;
		float targetY;
		glm::vec4 color;
	};

	std::vector<StackCube> cubes;
	int stackCounts[5] = { 0, 0, 0, 0, 0 };
	float spawnTimer = 0.0f;

	void SpawnRandomCube();
	void ResetSimulation();
};

