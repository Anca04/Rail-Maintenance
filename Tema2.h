#pragma once

#include "components/simple_scene.h"
#include "components/transform.h"
#include "lab_m1/Tema2/camera.h"
#include "components/text_renderer.h"


namespace m1
{
    class Tema2 : public gfxc::SimpleScene
    {
    public:
        Tema2();
        ~Tema2();

        gfxc::TextRenderer* textRenderer = nullptr;

        void Init() override;

    private:
        enum RailType { 
            NORMAL, 
            POD, 
            TUNEL 
        };

        struct Rail {
            glm::vec3 startPosition;
            glm::vec3 endPosition;
            Rail* prev;
            Rail* next;
            RailType type;
            bool isDamaged;
            float damageAmount;
            float flicker;
        };

        struct Station {
            glm::vec3 position;  
            glm::vec3 size;
            Mesh* mesh;
            glm::vec3 color;
            glm::vec3 stopPoint;
        };

        struct Train {
            Rail* rail = nullptr;
            float progress = 0.0f;
            float speed = 5.0f;
            glm::vec3 position = glm::vec3(0.0f);
            glm::vec3 direction = glm::vec3(0.0f);
            float angle = 0.0f;
            Station* destination = nullptr;
            float stationWaitTimer = 0.0f;
            bool stopped = false;
            float stopTimer = 0.0f;
            float cooldown = 0.0f;
            float waitTimer = 0.0f;
        };

        struct BackInfo {
            glm::vec3 pos;
            Rail* rail;
            float localProgress;
        };

        struct AABB {
            glm::vec3 min;
            glm::vec3 max;
        };

        struct Drezina {
            Rail* rail;
            float progress;
            float speed;
            float angle;
            glm::vec3 position;
        };

        struct ViewportArea
        {
            int x, y, width, height;
        };

        struct RailState {
            float avarie = 0.0f;
            float repairTimer = 0.0f;
            float repairRequired = 3.0f;
            bool beingRepaired = false;
        };

        ViewportArea minimapViewport;
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;
        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;
        void RenderSimpleMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::vec3& color);
        void DrawRailNormal(Rail* rail);
        void DrawRailPod(Rail* rail);
        void DrawRailTunel(Rail* rail);
        BackInfo GetPositionBack(Rail* rail, float progress, float distance);
        bool CheckAABBColiziune(AABB& a, AABB& b);
        AABB CoordonateAABB(glm::vec3 pos, glm::vec3 scale);
        void DrawMinimap();
        void RenderMeshMinimap(Mesh* mesh, glm::mat4& model, glm::mat4& view, glm::mat4& proj, glm::vec3& color);
        void FereastraGameOver();
        void RestartGame();

    protected:
        implemented::CameraTema2* camera;
        glm::mat4 projectionMatrix;
        bool renderCameraTarget;
        float fov;
        float orthoLeft, orthoRight, orthoBottom, orthoTop;
        float zNear, zFar;
        bool perspective;

        glm::vec3 direction;
        float angle;

        Train train;

        glm::vec3 lightPosition;
        unsigned int materialShininess;
        float materialKd;
        float materialKs;

        int campie = 0;
        int apa = 1;
        int munte = 2;

        float tileSize = 4.0f;

        std::vector<Station> stations;

        float stationStopTimer = 0.0f;
        bool trainStopped = false;
        float stationCooldown = 0.0f;

        std::vector<Rail*> allRails;
        float damageTimer = 0.0f;
        float damageInterval = 2.0f;
        Drezina player;

        float repairRadius = 1.5f;

        glm::mat4 minimapProjection;
        glm::mat4 minimapView;

        bool gameOver = false;
        float gameTimer = 0.0f;
        float maxWaitTimer = 0.0f;

        std::unordered_map<Rail*, RailState> railStates;

        bool cameraPrincipala = false;

        std::vector<std::vector<int>> podea = {
            {campie, campie, campie, campie, campie, campie, campie, campie, campie, campie, campie, campie, campie, campie, campie},
            {campie, munte, munte, munte, munte, munte, munte, munte, munte, campie, campie, campie, campie, campie, campie},
            {campie, munte, munte, munte, munte, munte, munte, munte, munte, campie, campie, apa, apa, apa, apa},
            {campie, munte, munte, munte, munte, munte, munte, munte, munte, campie, campie, apa, campie, campie, campie},
            {campie, munte, munte, munte, munte, munte, munte, munte, munte, campie, campie, apa, campie, campie, campie},
            {campie, campie, campie, campie, campie, campie, campie, campie, campie, campie, campie, apa, campie, campie, campie},
            {campie, campie, campie, campie, campie, campie, campie, campie, campie, campie, campie, apa, campie, campie, campie},
            {campie, campie, campie, campie, apa, apa, apa, apa, apa, apa, apa, apa, campie, campie, campie},
            {campie, campie, campie, campie, apa, campie, campie, campie, campie, campie, campie, campie, campie, campie, campie},
            {campie, campie, campie, campie, apa, campie, campie, campie, campie, campie, campie, campie, campie, campie, campie},
            {campie, campie, campie, campie, apa, campie, campie, campie, campie, campie, campie, campie, campie, campie, campie},
        };

        float mapMinX = 0;
        float mapMinZ = 0;
        float mapMaxX = podea[0].size() * 4.0f;
        float mapMaxZ = podea.size() * 4.0f;
    };
}   // namespace m1
