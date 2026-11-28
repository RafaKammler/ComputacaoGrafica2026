#include "SceneFinal.h"
#include <random>
#define NOMINMAX
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

SceneFinal::SceneFinal()
{
    pCamera = new CCamera(glm::vec3(0.0f, 3.0f, 12.0f));
    pCamera->MovementSpeed = 20.0f;

    pTimer = new CTimer();
    pTimer->Init();

    pText = new CText();
    pText->InitTextManager();

    pShader = new CShader();
    pShader->LoadShader("Axis", "Scenes/Common/axis.vert", "Scenes/Common/axis.frag");
    pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");
    pShader->LoadShader("SkyBox", "Scenes/Common/SkyBox.vert", "Scenes/Common/SkyBox.frag");
    pShader->LoadShader("Primitives", "Scenes/Scene1/Primitives.vert", "Scenes/Scene1/Primitives.frag");
    pShader->LoadShader("MaskTexture", "Scenes/SceneFinal/MaskTexture.vert", "Scenes/SceneFinal/MaskTexture.frag");
    pShader->LoadShader("LightMapping", "Scenes/Scene5/LightMapping.vert", "Scenes/SceneFinal/LightMapping.frag");
    pShader->LoadShader("OuterWilds", "Scenes/SceneFinal/OuterWilds.vert", "Scenes/SceneFinal/OuterWilds.frag");
    pShader->LoadShader("EnvMap", "Scenes/SceneFinal/EnvMap.vert", "Scenes/SceneFinal/EnvMap.frag");
    pShader->LoadShader("Particles", "Scenes/SceneFinal/Particles.vert", "Scenes/SceneFinal/Particles.frag");

    pGridAxis = new CGridAxis(50.0f);

    std::vector<std::string> skyboxFaces = {
            "Scenes/SceneFinal/Skybox/right.png",
            "Scenes/SceneFinal/Skybox/left.png",
            "Scenes/SceneFinal/Skybox/top.png",
            "Scenes/SceneFinal/Skybox/bottom.png",
            "Scenes/SceneFinal/Skybox/front.png",
            "Scenes/SceneFinal/Skybox/back.png"
    };
    pSkybox = new CSkybox(skyboxFaces);

    pTextures = new CTextures();
    pTextures->LoadTextureMipMap(0, "Scenes/Scene7/grass.bmp");
    pTextures->LoadTextureMipMap(1, "Scenes/Scene7/Mask.bmp");
    pTextures->LoadTextureMipMap(2, "Scenes/Scene7/mud.bmp");
    pTextures->LoadTextureMipMap(3, "Scenes/Scene6/Statue/Statue_N.jpg");
    pTextures->LoadTextureMipMap(4, "Scenes/Scene7/wood.jpg");
    pTextures->LoadTextureMipMap(5, "Scenes/SceneFinal/rocket_lightmap.jpg");
    pTextures->LoadTextureMipMap(6, "Scenes/SceneFinal/helmet.jpeg");
    pTextures->LoadTextureMipMap(7, "Scenes/SceneFinal/rocket_diffuse.jpg");
    pTextures->LoadTextureMipMap(8, "Scenes/SceneFinal/pine1_diffuse.jpg");
    pTextures->LoadTextureMipMap(9, "Scenes/SceneFinal/pine2_diffuse.jpg");
    pTextures->LoadTextureMipMap(10, "Scenes/SceneFinal/pine3_diffuse.jpg");

    pCampfire = new CAsset("Scenes/SceneFinal/campfire.3ds");
    pCampfireLogs = new CAsset("Scenes/SceneFinal/campfire_logs.3ds");
    pHelmetBody = new CAsset("Scenes/SceneFinal/helmet_body.3ds");
    pHelmetVisor = new CAsset("Scenes/SceneFinal/helmet_visor.3ds");
    pLanternBody = new CAsset("Scenes/SceneFinal/lantern.3ds");
    pLanternGlass = new CAsset("Scenes/SceneFinal/lantern_glass.3ds");
    pRocket = new CAsset("Scenes/SceneFinal/rocket.obj");

    pineTrees.push_back(new CAsset("Scenes/SceneFinal/PineTree_1.obj"));
    pineTrees.push_back(new CAsset("Scenes/SceneFinal/PineTree_2.obj"));
    pineTrees.push_back(new CAsset("Scenes/SceneFinal/PineTree_3.obj"));

    std::mt19937 rng(42);
    std::uniform_real_distribution<float> distAngle(0.0f, 6.283185f);
    std::uniform_real_distribution<float> distRadius(8.0f, 29.0f);
    std::uniform_real_distribution<float> distRot(0.0f, 360.0f);
    std::uniform_real_distribution<float> distScale(0.85f, 1.60f);
    std::uniform_int_distribution<int> distModel(0, static_cast<int>(pineTrees.size()) - 1);

    glm::vec2 rocketPos2D(-5.0f, -2.5f);
    int attempts = 0;

    while (treeInstances.size() < 260 && attempts < 6000)
    {
        ++attempts;
        float angle = distAngle(rng);
        float radius = distRadius(rng);
        glm::vec3 pos(cos(angle) * radius, 0.0f, sin(angle) * radius);

        if (glm::length(glm::vec2(pos.x, pos.z) - rocketPos2D) < 5.5f)
            continue;

        bool tooClose = false;
        for (const auto& existing : treeInstances)
        {
            if (glm::length(glm::vec2(pos.x, pos.z) - glm::vec2(existing.pos.x, existing.pos.z)) < 1.4f)
            {
                tooClose = true;
                break;
            }
        }

        if (tooClose)
            continue;

        treeInstances.push_back({ pos, distRot(rng), distScale(rng), distModel(rng) });
    }

    pGround.generatePlane(60.0f, 60.0f);
    pGround.setupBuffers();

    pFireCore.generateSphere();
    pFireCore.setupBuffers();

    bActiveGUI = false;

    firePos = glm::vec3(0.0f, 0.45f, 0.0f);
    fireColor = glm::vec3(1.0f, 0.52f, 0.18f);
    ambientStrenght = 0.25f;

    spotLightEnable = true;
    spotLightPos = glm::vec3(-4.0f, 4.0f, 5.0f);
    spotLightDir = glm::normalize(glm::vec3(0.5f, -0.5f, -1.0f));

    glassAlpha = 0.55f;
    refractionIndex = 1.52f;

    FogDensity = 0.025f;
    FogStart = 8.0f;
    FogEnd = 75.0f;
    FogColor = glm::vec4(0.04f, 0.06f, 0.12f, 1.0f);
    FogMode = 1;
    FogEnable = true;

    mciSendStringA("open \"Scenes/SceneFinal/campfire.mp3\" type mpegvideo alias campfire", NULL, 0, NULL);
    mciSendStringA("play campfire repeat", NULL, 0, NULL);

    InitParticles();
}

SceneFinal::~SceneFinal()
{
    pGround.cleanup();
    pFireCore.cleanup();

    for (CAsset* tree : pineTrees)
    {
        delete tree;
    }
    delete pLanternGlass;
    delete pLanternBody;
    delete pHelmetVisor;
    delete pHelmetBody;
    delete pCampfireLogs;
    delete pCampfire;
    delete pSkybox;
    delete pCamera;
    delete pShader;
    delete pGridAxis;
    delete pTextures;
    delete pTimer;
    delete pText;
    delete pRocket;

    if (particleVBO) glDeleteBuffers(1, &particleVBO);
    if (particleVAO) glDeleteVertexArrays(1, &particleVAO);

    mciSendStringA("stop campfire", NULL, 0, NULL);
    mciSendStringA("close campfire", NULL, 0, NULL);
}

void SceneFinal::DrawScene(float deltaTime)
{
    pTimer->Update();

    glClearColor(FogColor.r, FogColor.g, FogColor.b, FogColor.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
    glm::mat4 view = pCamera->GetViewMatrix();
    glm::mat4 model = glm::mat4(1.0f);

    float time = static_cast<float>(glfwGetTime());
    float flicker = 0.85f + 0.15f * sin(time * 9.0f) * cos(time * 5.0f);
    glm::vec3 dynamicFireColor = fireColor * flicker;

    glDepthFunc(GL_LEQUAL);
    pShader->Use("SkyBox");
    pShader->SetMat4("projection", projection);
    pShader->SetMat4("view", glm::mat4(glm::mat3(view)));
    pSkybox->DrawSkybox();
    glDepthFunc(GL_LESS);

    pShader->Use("MaskTexture");
    pShader->SetMat4("projection", projection);
    pShader->SetMat4("view", view);
    model = glm::mat4(1.0f);
    pShader->SetMat4("model", model);
    pShader->SetVec3("viewPos", pCamera->Position);
    pShader->SetFloat("ambientStrenght", ambientStrenght);
    pShader->SetVec3("pointLightPos", firePos);
    pShader->SetVec3("pointLightColor", dynamicFireColor);
    pShader->SetVec4("FogColor", FogColor);
    pShader->SetFloat("FogDensity", FogDensity);
    pShader->SetFloat("FogStart", FogStart);
    pShader->SetFloat("FogEnd", FogEnd);
    pShader->SetInt("FogMode", FogMode);
    pShader->SetBool("FogEnable", FogEnable);

    glActiveTexture(GL_TEXTURE0);
    pTextures->ApplyTexture(0);
    pShader->SetInt("Texture0", 0);

    glActiveTexture(GL_TEXTURE1);
    pTextures->ApplyTexture(1);
    pShader->SetInt("Texture1", 1);

    glActiveTexture(GL_TEXTURE2);
    pTextures->ApplyTexture(2);
    pShader->SetInt("Texture2", 2);
    pGround.render();

    glm::mat4 helmetModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.59f, 0.0f, -1.11f));
    helmetModel = glm::rotate(helmetModel, glm::radians(-35.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    helmetModel = glm::scale(helmetModel, glm::vec3(0.02f));

    glm::mat4 lanternModel = glm::translate(glm::mat4(1.0f), glm::vec3(-1.15f, 0.225f, 1.03f));
    lanternModel = glm::scale(lanternModel, glm::vec3(0.002f));

    glm::mat4 campfireModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -0.07f, 0.0f));
    campfireModel = glm::scale(campfireModel, glm::vec3(0.15f));

    glm::mat4 rocketModel = glm::translate(glm::mat4(1.0f), glm::vec3(-5.0f, 0.0f, -2.5f));
    rocketModel = glm::rotate(rocketModel, glm::radians(-25.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    rocketModel = glm::scale(rocketModel, glm::vec3(0.02f));

    pShader->Use("OuterWilds");
    pShader->SetMat4("projection", projection);
    pShader->SetMat4("view", view);
    pShader->SetVec3("viewPos", pCamera->Position);
    pShader->SetFloat("ambientStrenght", ambientStrenght);
    pShader->SetVec3("pointLightPos", firePos);
    pShader->SetVec3("pointLightColor", dynamicFireColor);
    pShader->SetBool("spotLightEnable", spotLightEnable);
    pShader->SetVec3("spotLightPos", spotLightPos);
    pShader->SetVec3("spotLightDir", spotLightDir);
    pShader->SetVec4("FogColor", FogColor);
    pShader->SetFloat("FogDensity", FogDensity);
    pShader->SetFloat("FogStart", FogStart);
    pShader->SetFloat("FogEnd", FogEnd);
    pShader->SetInt("FogMode", FogMode);
    pShader->SetBool("FogEnable", FogEnable);
    pShader->SetFloat("alpha", 1.0f);

    glActiveTexture(GL_TEXTURE1);
    pTextures->ApplyTexture(3);
    pShader->SetInt("NormalMap", 1);
    pShader->SetBool("UseNormalMap", true);

    pShader->SetFloat("uTime", time);

    if (pCampfire != nullptr)
    {
        pShader->SetBool("IsEmissive", true);
        pShader->SetBool("IsFlame", true);
        pShader->SetBool("UseTexture", true);
        pShader->SetBool("UseNormalMap", false);
        pShader->SetMat4("model", campfireModel);
        pCampfire->Draw(pShader->GetProgram("OuterWilds"));
    }

    pShader->SetBool("IsEmissive", false);
    pShader->SetBool("IsFlame", false);

    pShader->SetBool("IsEmissive", false);

    if (pCampfireLogs != nullptr)
    {
        pShader->SetBool("UseTexture", true);
        pShader->SetBool("UseNormalMap", true);
        pShader->SetMat4("model", campfireModel);
        pCampfireLogs->Draw(pShader->GetProgram("OuterWilds"));
    }
    if (pHelmetBody != nullptr)
    {
        pShader->SetBool("UseTexture", true);
        pShader->SetBool("UseNormalMap", false);

        glActiveTexture(GL_TEXTURE0);
        pTextures->ApplyTexture(6);
        pShader->SetInt("Texture0", 0);

        pShader->SetMat4("model", helmetModel);
        pHelmetBody->Draw(pShader->GetProgram("OuterWilds"));
    }

    if (pLanternBody != nullptr)
    {
        pShader->SetBool("UseTexture", true);
        pShader->SetBool("UseNormalMap", false);
        pShader->SetMat4("model", lanternModel);
        pLanternBody->Draw(pShader->GetProgram("OuterWilds"));
    }

    if (!pineTrees.empty())
    {
        pShader->SetBool("UseTexture", false);
        pShader->SetBool("UseNormalMap", false);

        for (const auto& t : treeInstances)
        {
            float windAngle = sin(time * 1.5f + t.pos.x * 0.3f + t.pos.z * 0.3f) * 1.8f;

            glm::mat4 treeModel = glm::translate(glm::mat4(1.0f), t.pos);
            treeModel = glm::rotate(treeModel, glm::radians(t.rotY), glm::vec3(0.0f, 1.0f, 0.0f));
            treeModel = glm::rotate(treeModel, glm::radians(windAngle), glm::vec3(0.0f, 0.0f, 1.0f));
            treeModel = glm::scale(treeModel, glm::vec3(t.scale));

            pShader->SetMat4("model", treeModel);
            pineTrees[t.modelIndex]->Draw(pShader->GetProgram("OuterWilds"));
        }
    }

    if (pRocket != nullptr)
    {
        pShader->Use("LightMapping");
        pShader->SetMat4("projection", projection);
        pShader->SetMat4("view", view);
        pShader->SetMat4("model", rocketModel);

        glActiveTexture(GL_TEXTURE0);
        pTextures->ApplyTexture(7);
        pShader->SetInt("Texture0", 0);

        glActiveTexture(GL_TEXTURE1);
        pTextures->ApplyTexture(5);
        pShader->SetInt("Texture1", 1);
        pShader->SetFloat("uTime", 1.57f);
        pRocket->Draw(pShader->GetProgram("LightMapping"));
    }

    pShader->Use("EnvMap");
    pShader->SetMat4("projection", projection);
    pShader->SetMat4("view", view);
    pShader->SetVec3("cameraPos", pCamera->Position);
    pShader->SetInt("envMode", 0);
    pShader->SetFloat("alpha", 1.0f);

    glActiveTexture(GL_TEXTURE5);
    glBindTexture(GL_TEXTURE_CUBE_MAP, pSkybox->GetSkyboxTexture());
    pShader->SetInt("skybox", 5);

    if (pHelmetVisor != nullptr)
    {
        glDisable(GL_CULL_FACE);
        glm::mat4 visorModel = glm::scale(helmetModel, glm::vec3(1.03f));
        pShader->SetMat4("model", visorModel);
        pHelmetVisor->Draw(pShader->GetProgram("EnvMap"));
        glEnable(GL_CULL_FACE);
    }

    if (pLanternGlass != nullptr)
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDisable(GL_CULL_FACE);

        pShader->SetInt("envMode", 1);
        pShader->SetFloat("refractionRatio", 1.0f / refractionIndex);
        pShader->SetFloat("alpha", glassAlpha);

        pShader->SetMat4("model", lanternModel);
        pLanternGlass->Draw(pShader->GetProgram("EnvMap"));

        glEnable(GL_CULL_FACE);
        glDisable(GL_BLEND);
    }

    UpdateAndDrawParticles(deltaTime, view, projection);
    
    glDisable(GL_DEPTH_TEST);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH), 0.0f, static_cast<float>(SCR_HEIGHT));

    pShader->Use("Text2D");
    pShader->SetMat4("projection", projection);
    pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);
    pText->RenderText(std::format("FPS: {0:.0f}\tTimer: {1:.2f}s", pTimer->GetFPS(), pTimer->GetTime() / 1000.0f), 5.0f, 10.0f, 0.3f);
    glEnable(GL_DEPTH_TEST);
    pText->RenderText(
        std::format("Pos: ({:.2f}, {:.2f}, {:.2f})", pCamera->Position.x, pCamera->Position.y, pCamera->Position.z),
        5.0f, 30.0f, 0.3f
    );
}

void SceneFinal::ProcessSceneInput(GLFWwindow* window, float deltaTime)
{
    InputManager& input = InputManager::GetInstance();

    if (input.IsKeyJustPressed(GLFW_KEY_ENTER))
    {
        bActiveGUI = !bActiveGUI;
        input.SetCursorMode(bActiveGUI ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);
    }

    if (!bActiveGUI)
    {
        if (input.IsKeyPressed(GLFW_KEY_W)) pCamera->ProcessKeyboard(FORWARD, deltaTime);
        if (input.IsKeyPressed(GLFW_KEY_S)) pCamera->ProcessKeyboard(BACKWARD, deltaTime);
        if (input.IsKeyPressed(GLFW_KEY_A)) pCamera->ProcessKeyboard(LEFT, deltaTime);
        if (input.IsKeyPressed(GLFW_KEY_D)) pCamera->ProcessKeyboard(RIGHT, deltaTime);
        if (input.IsKeyPressed(GLFW_KEY_E)) pCamera->ProcessKeyboard(UP, deltaTime);
        if (input.IsKeyPressed(GLFW_KEY_Q)) pCamera->ProcessKeyboard(DOWN, deltaTime);

        pCamera->MovementSpeed = input.IsKeyPressed(GLFW_KEY_LEFT_SHIFT) ? SPEED_MULTIPLIER : SPEED;

        glm::vec2 mouseDelta = input.GetMouseDelta();
        if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f)
            pCamera->ProcessMouseMovement(mouseDelta.x, mouseDelta.y);

        float scrollOffset = input.GetScrollOffset();
        if (scrollOffset != 0.0f)
            pCamera->ProcessMouseScroll(scrollOffset);
    }
    else
    {
        ShowGUI();
    }
}

void SceneFinal::ShowGUI()
{
    ImGuiColorEditFlags flags = ImGuiColorEditFlags_Float;

    ImGui::Begin("Outer Wilds - Controles");
    ImGui::SliderFloat("Ambient", &ambientStrenght, 0.0f, 1.0f, "%.2f");
    ImGui::ColorEdit3("Cor Fogueira", (float*)&fireColor, flags);
    ImGui::Checkbox("Spot Light (Lanterna)", &spotLightEnable);
    ImGui::SliderFloat("Alpha Vidro", &glassAlpha, 0.1f, 1.0f, "%.2f");
    ImGui::SliderFloat("Indice Refracao", &refractionIndex, 1.0f, 2.5f, "%.2f");
    ImGui::Separator();
    ImGui::Checkbox("Fog Enabled", &FogEnable);
    ImGui::RadioButton("Linear", &FogMode, 0); ImGui::SameLine();
    ImGui::RadioButton("Exp", &FogMode, 1); ImGui::SameLine();
    ImGui::RadioButton("Exp2", &FogMode, 2);
    ImGui::ColorEdit4("Fog Color", (float*)&FogColor, flags);
    ImGui::SliderFloat("Fog Density", &FogDensity, 0.001f, 0.1f, "%.3f");
    ImGui::SliderFloat("Fog Start", &FogStart, 0.0f, 30.0f, "%.1f");
    ImGui::SliderFloat("Fog End", &FogEnd, 10.0f, 150.0f, "%.1f");
    if (ImGui::Checkbox("Mutar Audio", &audioMuted))
    {
        if (audioMuted)
            mciSendStringA("pause campfire", NULL, 0, NULL);
        else
            mciSendStringA("resume campfire", NULL, 0, NULL);
    }
    ImGui::End();
}

void SceneFinal::RespawnParticle(FireParticle& p, bool randomStartLife)
{
    static std::mt19937 rng(1337);
    std::uniform_real_distribution<float> distOffset(-0.28f, 0.28f);
    std::uniform_real_distribution<float> distVelXZ(-0.25f, 0.25f);
    std::uniform_real_distribution<float> distVelY(0.8f, 1.9f);
    std::uniform_real_distribution<float> distLife(1.2f, 2.8f);

    p.pos = glm::vec3(firePos.x + distOffset(rng), firePos.y - 0.15f, firePos.z + distOffset(rng));
    p.vel = glm::vec3(distVelXZ(rng), distVelY(rng), distVelXZ(rng));
    p.maxLife = distLife(rng);
    p.life = randomStartLife ? distLife(rng) * 0.5f : p.maxLife;
}

void SceneFinal::InitParticles()
{
    const int particleCount = 75;
    particles.resize(particleCount);
    for (auto& p : particles)
        RespawnParticle(p, true);

    glGenVertexArrays(1, &particleVAO);
    glGenBuffers(1, &particleVBO);

    glBindVertexArray(particleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, particleVBO);
    glBufferData(GL_ARRAY_BUFFER, particleCount * sizeof(float) * 4, nullptr, GL_DYNAMIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 4, (void*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(float) * 4, (void*)(sizeof(float) * 3));

    glBindVertexArray(0);
}

void SceneFinal::UpdateAndDrawParticles(float deltaTime, const glm::mat4& view, const glm::mat4& projection)
{
    float time = static_cast<float>(glfwGetTime());
    std::vector<float> gpuData;
    gpuData.reserve(particles.size() * 4);

    for (size_t i = 0; i < particles.size(); ++i)
    {
        auto& p = particles[i];
        p.life -= deltaTime;

        if (p.life <= 0.0f)
            RespawnParticle(p, false);

        p.pos.x += (p.vel.x + sin(time * 2.5f + static_cast<float>(i)) * 0.15f) * deltaTime;
        p.pos.y += p.vel.y * deltaTime;
        p.pos.z += (p.vel.z + cos(time * 2.0f + static_cast<float>(i)) * 0.15f) * deltaTime;

        float lifeRatio = glm::clamp(p.life / p.maxLife, 0.0f, 1.0f);
        gpuData.push_back(p.pos.x);
        gpuData.push_back(p.pos.y);
        gpuData.push_back(p.pos.z);
        gpuData.push_back(lifeRatio);
    }

    glBindBuffer(GL_ARRAY_BUFFER, particleVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, gpuData.size() * sizeof(float), gpuData.data());

    glEnable(GL_PROGRAM_POINT_SIZE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);

    pShader->Use("Particles");
    pShader->SetMat4("projection", projection);
    pShader->SetMat4("view", view);

    glBindVertexArray(particleVAO);
    glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(particles.size()));
    glBindVertexArray(0);

    glDepthMask(GL_TRUE);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_BLEND);
    glDisable(GL_PROGRAM_POINT_SIZE);
}