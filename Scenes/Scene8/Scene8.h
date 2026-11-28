#pragma once
#include <string>
#include <vector>
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"
#include "Engine/CPrimitives.h"

class Scene8 : public CSceneBase
{
public:
	Scene8();
	~Scene8();

	virtual void DrawScene(float deltaTime);
	virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

private:
	CCamera* pCamera;
	CGridAxis* pGridAxis;
	CShader* pShader;
	CTextures* pTextures;
	CTimer* pTimer;
	CText* pText;

	unsigned int houseVAO = 0;
	unsigned int houseVBO = 0;
	int houseVertexCount = 0;

	unsigned int groundVAO = 0;
	unsigned int groundVBO = 0;

	bool bWireframe = false;

	void LoadCasaTxt(const std::string& path);
	void BuildGroundMesh();
};