#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"
#include "Engine/CPrimitives.h"
#include "Engine/CAsset.h"
#include "Engine/CSkybox.h"
#include <vector>

class SceneFinal : public CSceneBase
{
public:
    SceneFinal();
    ~SceneFinal();

    virtual void DrawScene(float deltaTime);
    virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);
    void ShowGUI();

private:
    struct TreeInstance {
        glm::vec3 pos;
        float rotY;
        float scale;
        int modelIndex;
    };

    struct FireParticle {
        glm::vec3 pos;
        glm::vec3 vel;
        float life;
        float maxLife;
    };

    static constexpr int MAX_PARTICLES = 150;
    std::vector<FireParticle> particles;
    unsigned int particleVAO = 0;
    unsigned int particleVBO = 0;

    void InitParticles();
    void RespawnParticle(FireParticle& p, bool randomStartLife = false);
    void UpdateAndDrawParticles(float deltaTime, const glm::mat4& view, const glm::mat4& projection);
    void ResetSettings();

    CCamera* pCamera;
    CGridAxis* pGridAxis;
    CShader* pShader;
    CTextures* pTextures;
    CTimer* pTimer;
    CText* pText;
    CSkybox* pSkybox;

    CAsset* pCampfire;
    CAsset* pCampfireLogs;
    CAsset* pHelmetBody;
    CAsset* pHelmetVisor;
    CAsset* pLanternBody;
    CAsset* pLanternGlass;
    CAsset* pRocket;

    std::vector<CAsset*> pineTrees;
    std::vector<TreeInstance> treeInstances;

    CPrimitives pGround;
    CPrimitives pFireCore;

    bool bActiveGUI;

    // [REQ - ILUMINAÇÃO] Point Light (fogueira) e ambiente
    bool pointLightEnable;
    glm::vec3 firePos;
    glm::vec3 fireColor;
    float fireIntensity;
    bool fireFlickerEnable;
    float fireFlickerSpeed;
    float ambientStrenght;

    // [REQ - ILUMINAÇÃO] Spot Light (lanterna)
    bool spotLightEnable;
    glm::vec3 spotLightPos;
    glm::vec3 spotLightDir;
    glm::vec3 spotLightColor;
    float spotCutOffDeg;
    float spotOuterCutOffDeg;

    // [REQ - NORMAL MAP, LIGHTMAP, ENVMAP E BLENDING]
    bool normalMapEnable;
    int visorEnvMode;
    int lanternEnvMode;
    bool glassBlendEnable;
    float glassAlpha;
    float refractionIndex;
    float rocketLightMapTime;

    // [REQ - NEBLINA (FOG)]
    float FogDensity;
    float FogStart;
    float FogEnd;
    glm::vec4 FogColor;
    int FogMode;
    bool FogEnable;

    // [ADICIONAL - ANIMAÇÕES]
    bool flameAnimEnable;
    bool windEnable;
    float windSpeed;
    float windStrength;

    // [ADICIONAL - PARTÍCULAS]
    bool particlesEnable;
    int activeParticleCount;
    float particleSpeedScale;
    float particleTurbulence;

    // [ADICIONAL - SOM]
    bool audioMuted;
    int audioVolume;

    // Controles de visualização / debug
    bool wireframeMode;
    bool showSkybox;
    bool showGround;
    bool showTrees;
    bool showHUD;
};