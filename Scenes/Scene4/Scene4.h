#pragma once
#include <vector>
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"
#include "Engine/CPrimitives.h"

class Scene4 : public CSceneBase
{
public:
	Scene4();
	~Scene4();

	virtual void DrawScene(float deltaTime);
	virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

	void DrawTree(glm::vec3 pos, glm::vec3 size = glm::vec3(1.0f, 1.0f, 1.0f));

private:
	CCamera* pCamera;
	CGridAxis* pGridAxis;
	CShader* pShader;
	CTextures* pTextures;
	CTimer* pTimer;
	CText* pText;

	CPrimitives cube, sphere, cylinder, cone, plane;

	unsigned int houseVAO = 0;
	unsigned int houseVBO = 0;
	int houseVertexCount = 0;

	unsigned int groundVAO = 0;
	unsigned int groundVBO = 0;

	void BuildHouseMesh();
	void BuildGroundMesh();
};