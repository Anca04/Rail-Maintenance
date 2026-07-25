#include "meshs.h"
#include "core/engine.h"
#include "utils/gl_utils.h"
#include <unordered_map>
#include <string>
#include <vector>

Mesh* meshs::CreatePatrat(const std::string& name) 
{
    // definesc punctele, adica vertecsii
    std::vector<VertexFormat> vertices = {
        VertexFormat(glm::vec3(0, 0, 0)),
        VertexFormat(glm::vec3(1, 0, 0)),
        VertexFormat(glm::vec3(1, 0, 1)),
        VertexFormat(glm::vec3(0, 0, 1)),
    };

    // definesc muchiile
    std::vector<unsigned int> indices = {
        0, 1, 2,
        0, 2, 3
    };

    Mesh* patrat = new Mesh(name);
    patrat ->InitFromData(vertices, indices);
    return patrat;
}

Mesh* meshs::CreateCilindru(const std::string& name, glm::vec3 center, float radius, float height)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    // creare puncte pentru cercul de jos
    // setare centru
    vertices.emplace_back(center + glm::vec3(0, 0, 0), glm::vec3(0, -1, 0));
    for (int i = 0; i <= 20; i++) {
        float unghi = i * 2 * M_PI / 20;
        float x = radius * cos(unghi);
        float z = radius * sin(unghi);
        vertices.emplace_back(center + glm::vec3(x, 0, z), glm::vec3(0, -1, 0));
    }

    // creare indici, adica muchiile
    for (int i = 1; i <= 20; i++) {
        indices.push_back(0);
        indices.push_back(i);
        indices.push_back(i % 20 + 1);
    }

    // creare puncte pentru cercul de sus
    // salvez de unde incep urmatorii indici
    int start = vertices.size();
    // setare centru
    vertices.emplace_back(center + glm::vec3(0, height, 0), glm::vec3(0, 1, 0));
    for (int i = 0; i <= 20; i++) {
        float unghi = i * 2 * M_PI / 20;
        float x = radius * cos(unghi);
        float z = radius * sin(unghi);
        vertices.emplace_back(center + glm::vec3(x, height, z), glm::vec3(0, 1, 0));
    }

    // creare indici, adica muchiile
    for (int i = 1; i <= 20; i++) {
        indices.push_back(start);
        indices.push_back(start + i % 20 + 1);
        indices.push_back(start + i);
    }

    // creare pereti cilindru
    // salvez de unde incep urmatorii indici
    start = vertices.size();
    for (int i = 0; i <= 20; i++) {
        // calculez coordonatele in functie de cerc
        float unghi = i * 2 * M_PI / 20;
        float x = radius * cos(unghi);
        float z = radius * sin(unghi);

        // punctele de sus si jos
        vertices.emplace_back(center + glm::vec3(x, 0, z), glm::vec3(x, 0, z));
        vertices.emplace_back(center + glm::vec3(x, height, z), glm::vec3(x, 0, z));

        // trebuie sa am minim 2 puncte
        if (i > 0) {
            // calculez indicii, adica muchiile
            int idx = start + (i - 1) * 2;
            indices.push_back(idx);
            indices.push_back(idx + 1);
            indices.push_back(idx + 3);

            indices.push_back(idx);
            indices.push_back(idx + 3);
            indices.push_back(idx + 2);
        }
    }

    Mesh* cilindru = new Mesh(name);
    cilindru->InitFromData(vertices, indices);
    return cilindru;
}

Mesh* meshs::CreateTetraedru(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float width,
    float height,
    glm::vec3 color,
    bool fill) 
{
    // definesc punctele, adica vertecsii
    std::vector<VertexFormat> vertices = {
        VertexFormat(leftBottomCorner, color),
        VertexFormat(leftBottomCorner + glm::vec3(width, 0, 0), color),
        VertexFormat(leftBottomCorner + glm::vec3(width / 2.0f, 0, width), color),
        VertexFormat(leftBottomCorner + glm::vec3(width / 2.0f, height, width / 2.0f), color)
    };

    // definesc muchiile
    std::vector<unsigned int> indices = {
        0, 1, 2,
        0, 1, 3,
        0, 2, 3,
        1, 2, 3
    };

    Mesh* tetraedru = new Mesh(name);
    tetraedru->InitFromData(vertices, indices);
    return tetraedru;
}

Mesh* meshs::CreateParalelipiped(
    const std::string& name,
    glm::vec3 center,
    glm::vec3 size,
    glm::vec3 color,
    bool fill)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    // calculez jumatate din dimensiuni pentru a putea calcula punctele in functie de centru
    float xHalf = size.x / 2;
    float yHalf = size.y / 2;
    float zHalf = size.z / 2;

    // calculez punctele, adica vertecsii
    glm::vec3 puncte[8] = {
        center + glm::vec3(-xHalf, -yHalf, -zHalf),
        center + glm::vec3(xHalf, -yHalf, -zHalf),
        center + glm::vec3(xHalf, yHalf, -zHalf),
        center + glm::vec3(-xHalf, yHalf, -zHalf),

        center + glm::vec3(-xHalf, -yHalf, zHalf),
        center + glm::vec3(xHalf, -yHalf, zHalf),
        center + glm::vec3(xHalf, yHalf, zHalf),
        center + glm::vec3(-xHalf, yHalf, zHalf)
    };

    // adaug vertecsii
    for (int i = 0; i < 8; i++) {
        vertices.push_back(VertexFormat(puncte[i], color));
    }

    // calculez muchiile, cu indicii
    unsigned int idx[] = {
        0, 1, 2,  
        2, 3, 0,
        4, 5, 6,  
        6, 7, 4,
        0, 4, 7,  
        7, 3, 0,
        1, 5, 6,  
        6, 2, 1,
        0, 1, 5,  
        5, 4, 0,
        3, 2, 6,  
        6, 7, 3
    };

    // adaug muchiile
    for (int index : idx) {
		indices.push_back(index);
    }

    Mesh* paralelipiped = new Mesh(name);
    paralelipiped->InitFromData(vertices, indices);
    return paralelipiped;
}

Mesh* meshs::CreateSfera(
    const std::string& name,
    glm::vec3 center,
    float radius,
    glm::vec3 color,
    bool fill)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    // definesc din cate segmente sa fie sfera ca sa fie cat mai rotunda
    int peOrizontal = 30;
    int peVertical = 15;   

    // calculez punctele, adica vertecsii
    for (int i = 0; i <= peVertical; i++) {
        // unghiul o ia de la 90 la -90 de grade
        float unghi1 = M_PI / 2 - i * (M_PI / peVertical);
        float xy = radius * cos(unghi1);
        float z = radius * sin(unghi1);

        for (int j = 0; j <= peOrizontal; j++) {
            float unghi2 = j * (2 * M_PI / peOrizontal);
            float x = xy * cos(unghi2);
            float y = xy * sin(unghi2);

            vertices.push_back(VertexFormat(center + glm::vec3(x, y, z), color));
        }
    }

    // calculez muchiile
    for (int i = 0; i < peVertical; i++) {
        // inceputul curentului
        int k1 = i * (peOrizontal + 1);
        // urmatorul
        int k2 = k1 + peOrizontal + 1;

        // parcurg pe orizontal
        for (int j = 0; j < peOrizontal; j++) {
            // calculez primul triunghi al dreptunghiului
            if (i != 0) {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }

            // calculez al doilea triunghi al dreptunghiului
            if (i != (peVertical - 1)) {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }

            k1++;
            k2++;
        }
    }

    Mesh* sfera = new Mesh(name);
    sfera->InitFromData(vertices, indices);
    return sfera;
}

Mesh* meshs::CreateVagon(std::string name, std::unordered_map<std::string, Mesh*> meshes)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    Mesh* paralelipiped = meshes["paralelipiped"];
    Mesh* cilindru = meshes["cilindru"];

    // adaug mesh cu mesh pana creez un mesh cu totul
    struct MeshAdder {
        std::vector<VertexFormat>* vertices;
        std::vector<unsigned int>* indices;

        // creez un mesh si il adaug la meshul per total
        void Add(Mesh* mesh, glm::mat4 transform, glm::vec3 color) {
            // de unde incep indecsii
            int startIndex = (int)vertices->size();

            // adaug vertectsii
            for (int i = 0; i < mesh->vertices.size(); i++) {
                // extrag vertexul
                VertexFormat originalVertex = mesh->vertices[i];

                // calculez pozitia
                glm::vec4 pos1 = transform * glm::vec4(originalVertex.position, 1.0f);
                glm::vec3 pos2 = glm::vec3(pos1);

                // creez vertexul nou
                VertexFormat newVertex(pos2, originalVertex.normal, color);
                vertices->push_back(newVertex);
            }

            // adaug indecsii
            for (int i = 0; i < mesh->indices.size(); i++) {
                unsigned int newIndex = mesh->indices[i] + startIndex;
                indices->push_back(newIndex);
            }
        }
    };

    // initializez meshul meu final
    MeshAdder adder;
    adder.vertices = &vertices;
    adder.indices = &indices;

    // creare roti
    glm::mat4 rot90 = glm::mat4(1);
    rot90 = glm::rotate(rot90, RADIANS(90.0f), glm::vec3(1, 0, 0));
    glm::mat4 scR = glm::mat4(1);
    scR = glm::scale(scR, glm::vec3(0.4f));

    // roata 1
    glm::mat4 trR1 = glm::mat4(1);
    trR1 = glm::translate(trR1, glm::vec3(-1.2f, 0.25f, 0.3f));
    glm::mat4 r1 = trR1 * rot90 * scR;
    adder.Add(cilindru, r1, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 2
    glm::mat4 trR2 = glm::mat4(1);
    trR2 = glm::translate(trR2, glm::vec3(1.2f, 0.25f, 0.3f));
    glm::mat4 r2 = trR2 * rot90 * scR;
    adder.Add(cilindru, r2, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 3
    glm::mat4 trR3 = glm::mat4(1);
    trR3 = glm::translate(trR3, glm::vec3(-1.2f, 0.25f, -0.7f));
    glm::mat4 r3 = trR3 * rot90 * scR;
    adder.Add(cilindru, r3, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 4
    glm::mat4 trR4 = glm::mat4(1);
    trR4 = glm::translate(trR4, glm::vec3(1.2f, 0.25f, -0.7f));
    glm::mat4 r4 = trR4 * rot90 * scR;
    adder.Add(cilindru, r4, glm::vec3(0.9f, 0.6f, 0.9f));

    // creare baza
    glm::mat4 trBaza = glm::mat4(1);
    trBaza = glm::translate(trBaza, glm::vec3(0.0f, 0.6f, 0.0f));
    glm::mat4 scBaza = glm::mat4(1);
    scBaza = glm::scale(scBaza, glm::vec3(3.0f, 0.3f, 1.4f));

    glm::mat4 bazaTransform = trBaza * scBaza;
    adder.Add(paralelipiped, bazaTransform, glm::vec3(0.6f, 0.3f, 0.2f));

    // creare corp
    glm::mat4 trCorp = glm::mat4(1);
    trCorp = glm::translate(trCorp, glm::vec3(0.0f, 1.25f, 0.0f));
    glm::mat4 scCorp = glm::mat4(1);
    scCorp = glm::scale(scCorp, glm::vec3(3.0f, 1.0f, 1.4f));

    glm::mat4 corpTransform = trCorp * scCorp;
    adder.Add(paralelipiped, corpTransform, glm::vec3(0.2f, 0.4f, 0.8f));

    Mesh* vagon = new Mesh(name);
    vagon->InitFromData(vertices, indices);
    return vagon;
}

Mesh* meshs::CreateLocomotiva(std::string name, std::unordered_map<std::string, Mesh*> meshes) 
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    Mesh* paralelipied = meshes["paralelipiped"];
    Mesh* cilindru = meshes["cilindru"];

    // adaug mesh cu mesh pana creez un mesh cu totul
    struct MeshAdder {
        std::vector<VertexFormat>* vertices;
        std::vector<unsigned int>* indices;

        // creez un mesh si il adaug la meshul per total
        void Add(Mesh* mesh, glm::mat4 transform, glm::vec3 color) {
            // de unde incep indecsii
            int startIndex = (int)vertices->size();

            // adaug vertectsii
            for (int i = 0; i < mesh->vertices.size(); i++) {
                // extrag vertexul
                VertexFormat originalVertex = mesh->vertices[i];

                // calculez pozitia
                glm::vec4 pos1 = transform * glm::vec4(originalVertex.position, 1.0f);
                glm::vec3 pos2 = glm::vec3(pos1);

                // creez vertexul nou
                VertexFormat newVertex(pos2, originalVertex.normal, color);
                vertices->push_back(newVertex);
            }

            // adaug indecsii
            for (int i = 0; i < mesh->indices.size(); i++) {
                unsigned int newIndex = mesh->indices[i] + startIndex;
                indices->push_back(newIndex);
            }
        }
    };

    // initializez meshul meu final
    MeshAdder adder;
    adder.vertices = &vertices;
    adder.indices = &indices;

    // creare roti
    glm::mat4 rot90 = glm::mat4(1);
    rot90 = glm::rotate(rot90, RADIANS(90.0f), glm::vec3(1, 0, 0));
    glm::mat4 scR = glm::mat4(1);
    scR = glm::scale(scR, glm::vec3(0.4f));

    // roata 1
    glm::mat4 trR1 = glm::mat4(1);
    trR1 = glm::translate(trR1, glm::vec3(-1.2f, 0.25f, 0.3f));
    glm::mat4 r1 = trR1 * rot90 * scR;
    adder.Add(cilindru, r1, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 2
    glm::mat4 trR2 = glm::mat4(1);
    trR2 = glm::translate(trR2, glm::vec3(-0.8f, 0.25f, 0.3f));
    glm::mat4 r2 = trR2 * rot90 * scR;
    adder.Add(cilindru, r2, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 3
    glm::mat4 trR3 = glm::mat4(1);
    trR3 = glm::translate(trR3, glm::vec3(-0.4f, 0.25f, 0.3f));
    glm::mat4 r3 = trR3 * rot90 * scR;
    adder.Add(cilindru, r3, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 4
    glm::mat4 trR4 = glm::mat4(1);
    trR4 = glm::translate(trR4, glm::vec3(0.0f, 0.25f, 0.3f));
    glm::mat4 r4 = trR4 * rot90 * scR;
    adder.Add(cilindru, r4, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 5
    glm::mat4 trR5 = glm::mat4(1);
    trR5 = glm::translate(trR5, glm::vec3(0.4f, 0.25f, 0.3f));
    glm::mat4 r5 = trR5 * rot90 * scR;
    adder.Add(cilindru, r5, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 6
    glm::mat4 trR6 = glm::mat4(1);
    trR6 = glm::translate(trR6, glm::vec3(0.8f, 0.25f, 0.3f));
    glm::mat4 r6 = trR6 * rot90 * scR;
    adder.Add(cilindru, r6, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 7
    glm::mat4 trR7 = glm::mat4(1);
    trR7 = glm::translate(trR7, glm::vec3(1.2f, 0.25f, 0.3f));
    glm::mat4 r7 = trR7 * rot90 * scR;
    adder.Add(cilindru, r7, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 8
    glm::mat4 trR8 = glm::mat4(1);
    trR8 = glm::translate(trR8, glm::vec3(-1.2f, 0.25f, -0.7f));
    glm::mat4 r8 = trR8 * rot90 * scR;
    adder.Add(cilindru, r8, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 9
    glm::mat4 trR9 = glm::mat4(1);
    trR9 = glm::translate(trR9, glm::vec3(-0.8f, 0.25f, -0.7f));
    glm::mat4 r9 = trR9 * rot90 * scR;
    adder.Add(cilindru, r9, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 10
    glm::mat4 trR10 = glm::mat4(1);
    trR10 = glm::translate(trR10, glm::vec3(-0.4f, 0.25f, -0.7f));
    glm::mat4 r10 = trR10 * rot90 * scR;
    adder.Add(cilindru, r10, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 11
    glm::mat4 trR11 = glm::mat4(1);
    trR11 = glm::translate(trR11, glm::vec3(-0.0f, 0.25f, -0.7f));
    glm::mat4 r11 = trR11 * rot90 * scR;
    adder.Add(cilindru, r11, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 12
    glm::mat4 trR12 = glm::mat4(1);
    trR12 = glm::translate(trR12, glm::vec3(0.4f, 0.25f, -0.7f));
    glm::mat4 r12 = trR12 * rot90 * scR;
    adder.Add(cilindru, r12, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 13
    glm::mat4 trR13 = glm::mat4(1);
    trR13 = glm::translate(trR13, glm::vec3(0.8f, 0.25f, -0.7f));
    glm::mat4 r13 = trR13 * rot90 * scR;
    adder.Add(cilindru, r13, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 14
    glm::mat4 trR14 = glm::mat4(1);
    trR14 = glm::translate(trR14, glm::vec3(1.2f, 0.25f, -0.7f));
    glm::mat4 r14 = trR14 * rot90 * scR;
    adder.Add(cilindru, r14, glm::vec3(0.9f, 0.6f, 0.9f));

    // creare baza
    glm::mat4 trBaza = glm::mat4(1);
    trBaza = glm::translate(trBaza, glm::vec3(0.0f, 0.6f, 0.0f));
    glm::mat4 scBaza = glm::mat4(1);
    scBaza = glm::scale(scBaza, glm::vec3(3.0f, 0.3f, 1.4f));

    glm::mat4 bazaTransform = trBaza * scBaza;
    adder.Add(paralelipied, bazaTransform, glm::vec3(0.6f, 0.3f, 0.2f));

    // creare cabina
    glm::mat4 trCorp = glm::mat4(1);
    trCorp = glm::translate(trCorp, glm::vec3(-0.75f, 1.25f, 0.0f));
    glm::mat4 scCorp = glm::mat4(1);
    scCorp = glm::scale(scCorp, glm::vec3(1.5f, 1.0f, 1.4f));

    glm::mat4 corpTransform = trCorp * scCorp;
    adder.Add(paralelipied, corpTransform, glm::vec3(0.2f, 0.4f, 0.8f));

    // creare motor 
    glm::mat4 rot90Motor = glm::mat4(1);
    rot90Motor = glm::rotate(rot90Motor, RADIANS(90.0f), glm::vec3(1, 0, 0));
    rot90Motor = glm::rotate(rot90Motor, RADIANS(90.0f), glm::vec3(0, 0, 1));
	glm::mat4 scMotor = glm::mat4(1);
	scMotor = glm::scale(scMotor, glm::vec3(0.8f, 1.55f, 0.8f));
    glm::mat4 trMotor = glm::mat4(1);
    trMotor = glm::translate(trMotor, glm::vec3(1.4f, 1.15f, 0.0f));

	glm::mat4 motorTransform = trMotor * rot90Motor * scMotor;
	adder.Add(cilindru, motorTransform, glm::vec3(0.8f, 0.1f, 0.1f));

    // creare bot
    glm::mat4 rot90Varf = glm::mat4(1);
    rot90Varf = glm::rotate(rot90Varf, RADIANS(90.0f), glm::vec3(1, 0, 0));
    rot90Varf = glm::rotate(rot90Varf, RADIANS(90.0f), glm::vec3(0, 0, 1));
    glm::mat4 scVarf = glm::mat4(1);
    scVarf = glm::scale(scVarf, glm::vec3(0.2f, 0.2f, 0.2f));
    glm::mat4 trVarf = glm::mat4(1);
    trVarf = glm::translate(trVarf, glm::vec3(1.5f, 1.15f, 0.0f));

    glm::mat4 varfTransform = trVarf * rot90Varf * scVarf;
    adder.Add(cilindru, varfTransform, glm::vec3(1.0f, 1.0f, 0.0f));

    Mesh* vagon = new Mesh(name);
    vagon->InitFromData(vertices, indices);
    return vagon;
}

Mesh* meshs::CreateDrezina(std::string name, std::unordered_map<std::string, Mesh*> meshes)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    Mesh* paralelipiped = meshes["paralelipiped"];
    Mesh* cylinder = meshes["cilindru"];

    // adaug mesh cu mesh pana creez un mesh cu totul
    struct MeshAdder {
        std::vector<VertexFormat>* vertices;
        std::vector<unsigned int>* indices;

        // creez un mesh si il adaug la meshul per total
        void Add(Mesh* mesh, glm::mat4 transform, glm::vec3 color) {
            // de unde incep indecsii
            int startIndex = (int)vertices->size();

            // adaug vertectsii
            for (int i = 0; i < mesh->vertices.size(); i++) {
                // extrag vertexul
                VertexFormat originalVertex = mesh->vertices[i];

                // calculez pozitia
                glm::vec4 pos1 = transform * glm::vec4(originalVertex.position, 1.0f);
                glm::vec3 pos2 = glm::vec3(pos1);

                // creez vertexul nou
                VertexFormat newVertex(pos2, originalVertex.normal, color);
                vertices->push_back(newVertex);
            }

            // adaug indecsii
            for (int i = 0; i < mesh->indices.size(); i++) {
                unsigned int newIndex = mesh->indices[i] + startIndex;
                indices->push_back(newIndex);
            }
        }
    };

    // initializez meshul meu final
    MeshAdder adder;
    adder.vertices = &vertices;
    adder.indices = &indices;

    // creare roti
    glm::mat4 rot90 = glm::mat4(1);
    rot90 = glm::rotate(rot90, RADIANS(90.0f), glm::vec3(1, 0, 0));
    glm::mat4 scR = glm::mat4(1);
    scR = glm::scale(scR, glm::vec3(0.4f, 0.2f, 0.4f));

    // roata 1
    glm::mat4 trR1 = glm::mat4(1);
    trR1 = glm::translate(trR1, glm::vec3(-1.2f, 0.25f, 0.3f));
    glm::mat4 r1 = trR1 * rot90 * scR;
    adder.Add(cylinder, r1, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 2
    glm::mat4 trR2 = glm::mat4(1);
    trR2 = glm::translate(trR2, glm::vec3(1.2f, 0.25f, 0.3f));
    glm::mat4 r2 = trR2 * rot90 * scR;
    adder.Add(cylinder, r2, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 3
    glm::mat4 trR3 = glm::mat4(1);
    trR3 = glm::translate(trR3, glm::vec3(-1.2f, 0.25f, -0.7f));
    glm::mat4 r3 = trR3 * rot90 * scR;
    adder.Add(cylinder, r3, glm::vec3(0.9f, 0.6f, 0.9f));

    // roata 4
    glm::mat4 trR4 = glm::mat4(1);
    trR4 = glm::translate(trR4, glm::vec3(1.2f, 0.25f, -0.7f));
    glm::mat4 r4 = trR4 * rot90 * scR;
    adder.Add(cylinder, r4, glm::vec3(0.9f, 0.6f, 0.9f));

    // creare baza
    glm::mat4 trBaza = glm::mat4(1);
    trBaza = glm::translate(trBaza, glm::vec3(0.0f, 0.35f, -0.1f));
    glm::mat4 scBaza = glm::mat4(1);
    scBaza = glm::scale(scBaza, glm::vec3(3.0f, 0.4f, 0.8f));

    glm::mat4 bazaTransform = trBaza * scBaza;
    adder.Add(paralelipiped, bazaTransform, glm::vec3(0.6f, 0.3f, 0.2f));

    // dreptunghiul de pe baza
    glm::mat4 rotParalelipiped = glm::mat4(1);
    rotParalelipiped = glm::rotate(rotParalelipiped, RADIANS(90.0f), glm::vec3(0, 0, 1));
    glm::mat4 trBazaParalelipiped = glm::mat4(1);
    trBazaParalelipiped = glm::translate(trBazaParalelipiped, glm::vec3(-0.0f, 1.0f, -0.1f));
    glm::mat4 scBazaParalelipiped = glm::mat4(1);
    scBazaParalelipiped = glm::scale(scBazaParalelipiped, glm::vec3(1.0f, 0.4f, 0.4f));

    glm::mat4 bazaTransformParalelipiped = trBazaParalelipiped * rotParalelipiped * scBazaParalelipiped;
    adder.Add(paralelipiped, bazaTransformParalelipiped, glm::vec3(0.6f, 0.3f, 0.2f));


    // cilindru deasupra de dreptunghi
    glm::mat4 rot1 = glm::mat4(1);
    glm::mat4 sc1 = glm::mat4(1);
    sc1 = glm::scale(sc1, glm::vec3(0.2f, 0.4f, 0.2f));
    glm::mat4 tr1 = glm::mat4(1);
    tr1 = glm::translate(tr1, glm::vec3(-0.0f, 1.5f, -0.1f));

    glm::mat4 rC1 = tr1 * rot1 * sc1;
    adder.Add(cylinder, rC1, glm::vec3(0.9f, 0.6f, 0.9f));

    Mesh* vagon = new Mesh(name);
    vagon->InitFromData(vertices, indices);
    return vagon;
}




