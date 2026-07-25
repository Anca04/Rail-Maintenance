#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"

#include <unordered_map>

namespace meshs
{
    Mesh* CreatePatrat(const std::string& name);
    Mesh* CreateCilindru(const std::string& name, glm::vec3 center, float radius, float height);
    Mesh* CreateTetraedru(const std::string& name, glm::vec3 leftBottomCorner, float width, float height, glm::vec3 color, bool fill);
    Mesh* CreateParalelipiped(const std::string& name, glm::vec3 center, glm::vec3 size, glm::vec3 color, bool fill);
    Mesh* CreateSfera(const std::string& name, glm::vec3 center, float radius, glm::vec3 color, bool fill);
    Mesh* CreateVagon(std::string name, std::unordered_map<std::string, Mesh*> meshes);
    Mesh* CreateLocomotiva(std::string name, std::unordered_map<std::string, Mesh*> meshes);
    Mesh* CreateDrezina(std::string name, std::unordered_map<std::string, Mesh*> meshes);
}
