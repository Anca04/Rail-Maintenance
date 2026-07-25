#include "lab_m1/Tema2/Tema2.h"
#include "lab_m1/Tema2/meshs.h"

#include <vector>
#include <string>
#include <iostream>
#include <limits>

using namespace std;
using namespace m1;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.cpp`.
 */


Tema2::Tema2()
{
}


Tema2::~Tema2()
{
}


void Tema2::Init()
{
    renderCameraTarget = false;
    camera = new implemented::CameraTema2();
    camera->Set(glm::vec3(27.0f, 30.0f, 50.0f), glm::vec3(27.0f, -30.0f, 0.0f), glm::vec3(0, 1, 0));

    // initializare text
    textRenderer = new gfxc::TextRenderer(window->props.selfDir, window->props.resolution.x, window->props.resolution.y);
    textRenderer->Load("assets/fonts/Hack-Bold.ttf", 48);

    // mesh pentru teren care e format din patrate
    Mesh* patrat = meshs::CreatePatrat("patrat");
    AddMeshToList(patrat);

    // mesh de tip tetraedru pentru statie
    Mesh* tetraedru = meshs::CreateTetraedru("tetraedru", glm::vec3(0, 0, 0), 0.5f, 1.0f, glm::vec3(1, 0, 0), true);
    AddMeshToList(tetraedru);

	// mesh de tip sfera pentru statie
    Mesh* sfera = meshs::CreateSfera("sfera", glm::vec3(0, 0, 0), 0.5f, glm::vec3(1, 0, 0), true);
    AddMeshToList(sfera);

    // mesh de tip paralelipiped pentru mai multe forme
    Mesh* paralelipiped = meshs::CreateParalelipiped("paralelipiped", glm::vec3(0, 0, 0), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec3(1, 0, 0), true);
    AddMeshToList(paralelipiped);

    // fac un vector de meshuri pentru vagon si locomotiva
    std::unordered_map<std::string, Mesh*> baseMeshes;
    baseMeshes["cilindru"] = meshs::CreateCilindru("cilindru", glm::vec3(0, 0, 0), 0.5f, 1.0f);
    AddMeshToList(baseMeshes["cilindru"]);
    baseMeshes["paralelipiped"] = meshs::CreateParalelipiped("paralelipiped", glm::vec3(0, 0, 0), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec3(1, 0, 0), true);
    AddMeshToList(baseMeshes["paralelipiped"]);

    // mesh pentru vagon
    Mesh* vagon = meshs::CreateVagon("vagon", baseMeshes);
    AddMeshToList(vagon);

    // mesh pentru locomotiva
    Mesh* locomotiva = meshs::CreateLocomotiva("locomotiva", baseMeshes);
    AddMeshToList(locomotiva);

	// mesh pentru drezina
    Mesh* drezina = meshs::CreateDrezina("drezina", baseMeshes);
    AddMeshToList(drezina);

    // initializare statii
    {
        Station s;
        s.position = glm::vec3(28.0f, 1.3f, 10.0f);
        s.size = glm::vec3(4.0f, 4.0f, 4.0f);
        s.mesh = meshes["sfera"];
        s.color = glm::vec3(1, 0, 0);
        s.stopPoint = glm::vec3(28.0f, 1.3f, 12.7f);

        stations.push_back(s);
    }

    {
        Station s;
        s.position = glm::vec3(47.0f, 1.0f, 38.5f);
        s.size = glm::vec3(3.0f, 2.0f, 2.0f);
        s.mesh = meshes["paralelipiped"];
        s.color = glm::vec3(1, 0, 0);
        s.stopPoint = glm::vec3(47.0f, 1.0f, 40.7f);

        stations.push_back(s);
    }

    {
        Station s;
        s.position = glm::vec3(6.0f, 0.0f, 12.0f);
        s.size = glm::vec3(5.0f, 3.0f, 5.0f);
        s.mesh = meshes["tetraedru"];
        s.color = glm::vec3(1, 0, 0);
        s.stopPoint = glm::vec3(4.7f, 0.0f, 12.0f);

        stations.push_back(s);
    }

    // generare sine
    Rail* r1 = new Rail{ glm::vec3(tileSize, 0, 1), glm::vec3(tileSize * 2, 0, 1), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r2 = new Rail{ glm::vec3(tileSize * 2, 0, 1), glm::vec3(tileSize * 3, 0, 1), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r3 = new Rail{ glm::vec3(tileSize * 3, 0, 1), glm::vec3(tileSize * 4, 0, 1), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r4 = new Rail{ glm::vec3(tileSize * 4 + (1.4f / 2), 0, 1 - (1.4f / 2)), glm::vec3(tileSize * 4 + (1.4f / 2), 0, tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r5 = new Rail{ glm::vec3(tileSize * 4 + (1.4f / 2), 0, tileSize), glm::vec3(tileSize * 4 + (1.4f / 2), 0, 2 * tileSize), nullptr, nullptr, TUNEL, false, 0.0f, 0.0f };
    Rail* r6 = new Rail{ glm::vec3(tileSize * 4 + (1.4f / 2), 0, 2 * tileSize), glm::vec3(tileSize * 4 + (1.4f / 2), 0, 3 * tileSize), nullptr, nullptr, TUNEL, false, 0.0f, 0.0f };
    Rail* r7 = new Rail{ glm::vec3(tileSize * 4, 0, 3 * tileSize + (1.4f / 2)), glm::vec3(tileSize * 5, 0, 3 * tileSize + (1.4f / 2)), nullptr, nullptr, TUNEL, false, 0.0f, 0.0f };
    Rail* r8 = new Rail{ glm::vec3(tileSize * 5, 0, 3 * tileSize + (1.4f / 2)), glm::vec3(tileSize * 6, 0, 3 * tileSize + (1.4f / 2)), nullptr, nullptr, TUNEL, false, 0.0f, 0.0f };
    Rail* r9 = new Rail{ glm::vec3(tileSize * 6, 0, 3 * tileSize + (1.4f / 2)), glm::vec3(tileSize * 7, 0, 3 * tileSize + (1.4f / 2)), nullptr, nullptr, TUNEL, false, 0.0f, 0.0f };
    Rail* r10 = new Rail{ glm::vec3(tileSize * 7, 0, 3 * tileSize + (1.4f / 2)), glm::vec3(tileSize * 8, 0, 3 * tileSize + (1.4f / 2)), nullptr, nullptr, TUNEL, false, 0.0f, 0.0f };
    Rail* r11 = new Rail{ glm::vec3(tileSize * 8, 0, 3 * tileSize + (1.4f / 2)), glm::vec3(tileSize * 9, 0, 3 * tileSize + (1.4f / 2)), nullptr, nullptr, TUNEL, false, 0.0f, 0.0f };
    Rail* r12 = new Rail{ glm::vec3(tileSize * 9, 0, 3 * tileSize + (1.4f / 2)), glm::vec3(tileSize * 10, 0, 3 * tileSize + (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r13 = new Rail{ glm::vec3(tileSize * 10 + (1.4f / 2), 0, 3 * tileSize + 1.4f), glm::vec3(tileSize * 10 + (1.4f / 2), 0, 3 * tileSize + 1.4f - tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r14 = new Rail{ glm::vec3(tileSize * 10 + (1.4f / 2), 0, 3 * tileSize + 1.4f - tileSize), glm::vec3(tileSize * 10 + (1.4f / 2), 0, 3 * tileSize + 1.4f - 2 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r15 = new Rail{ glm::vec3(tileSize * 10 + (1.4f / 2), 0, 3 * tileSize + 1.4f - 2 * tileSize), glm::vec3(tileSize * 10 + (1.4f / 2), 0, 3 * tileSize + 1.4f - 3 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r16 = new Rail{ glm::vec3(tileSize * 10, 0, 3 * tileSize + 1.4f - (1.4f / 2) - 3 * tileSize), glm::vec3(tileSize * 11, 0, 3 * tileSize + 1.4f - (1.4f / 2) - 3 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r17 = new Rail{ glm::vec3(tileSize * 11, 0, 3 * tileSize + 1.4f - (1.4f / 2) - 3 * tileSize), glm::vec3(tileSize * 12, 0, 3 * tileSize + 1.4f - (1.4f / 2) - 3 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r18 = new Rail{ glm::vec3(tileSize * 12, 0, 3 * tileSize + 1.4f - (1.4f / 2) - 3 * tileSize), glm::vec3(tileSize * 13, 0, 3 * tileSize + 1.4f - (1.4f / 2) - 3 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r19 = new Rail{ glm::vec3(tileSize * 13 + (1.4f / 2), 0, 0), glm::vec3(tileSize * 13 + (1.4f / 2), 0, tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r20 = new Rail{ glm::vec3(tileSize * 13 + (1.4f / 2), 0, tileSize), glm::vec3(tileSize * 13 + (1.4f / 2), 0, 2 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r21 = new Rail{ glm::vec3(tileSize * 13 + (1.4f / 2), 0, 2 * tileSize), glm::vec3(tileSize * 13 + (1.4f / 2), 0, 3 * tileSize), nullptr, nullptr, POD, false, 0.0f, 0.0f };
    Rail* r22 = new Rail{ glm::vec3(tileSize * 13 + (1.4f / 2), 0, 3 * tileSize), glm::vec3(tileSize * 13 + (1.4f / 2), 0, 4 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r23 = new Rail{ glm::vec3(tileSize * 13 + (1.4f / 2), 0, 4 * tileSize), glm::vec3(tileSize * 13 + (1.4f / 2), 0, 5 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r24 = new Rail{ glm::vec3(tileSize * 13 + (1.4f / 2), 0, 5 * tileSize), glm::vec3(tileSize * 13 + (1.4f / 2), 0, 6 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r25 = new Rail{ glm::vec3(tileSize * 13 + (1.4f / 2), 0, 6 * tileSize), glm::vec3(tileSize * 13 + (1.4f / 2), 0, 7 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r26 = new Rail{ glm::vec3(tileSize * 13 + (1.4f / 2), 0, 7 * tileSize), glm::vec3(tileSize * 13 + (1.4f / 2), 0, 8 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r27 = new Rail{ glm::vec3(tileSize * 13 + (1.4f / 2), 0, 8 * tileSize), glm::vec3(tileSize * 13 + (1.4f / 2), 0, 9 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r28 = new Rail{ glm::vec3(tileSize * 13 + (1.4f / 2), 0, 9 * tileSize), glm::vec3(tileSize * 13 + (1.4f / 2), 0, 10 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r29 = new Rail{ glm::vec3(tileSize * 13 + 1.4f, 0, 10 * tileSize + (1.4f / 2)), glm::vec3(tileSize * 12, 0, 10 * tileSize + (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r30 = new Rail{ glm::vec3(tileSize * 12, 0, 10 * tileSize + (1.4f / 2)), glm::vec3(tileSize * 11, 0, 10 * tileSize + (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r31 = new Rail{ glm::vec3(tileSize * 11, 0, 10 * tileSize + (1.4f / 2)), glm::vec3(tileSize * 10, 0, 10 * tileSize + (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r32 = new Rail{ glm::vec3(tileSize * 10 + (1.4f / 2), 0, 10 * tileSize), glm::vec3(tileSize * 10 + (1.4f / 2), 0, 9 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r33 = new Rail{ glm::vec3(tileSize * 10 + (1.4f / 2), 0, 9 * tileSize), glm::vec3(tileSize * 10 + (1.4f / 2), 0, 8 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r34 = new Rail{ glm::vec3(tileSize * 10 + (1.4f / 2), 0, 8 * tileSize), glm::vec3(tileSize * 10 + (1.4f / 2), 0, 7 * tileSize), nullptr, nullptr, POD, false, 0.0f, 0.0f };
    Rail* r35 = new Rail{ glm::vec3(tileSize * 10 + (1.4f / 2), 0, 7 * tileSize), glm::vec3(tileSize * 10 + (1.4f / 2), 0, 6 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r36 = new Rail{ glm::vec3(tileSize * 10 + 1.4f, 0, 6 * tileSize - (1.4f / 2)), glm::vec3(tileSize * 9, 0, 6 * tileSize - (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r37 = new Rail{ glm::vec3(tileSize * 9, 0, 6 * tileSize - (1.4f / 2)), glm::vec3(tileSize * 8, 0, 6 * tileSize - (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r38 = new Rail{ glm::vec3(tileSize * 8, 0, 6 * tileSize - (1.4f / 2)), glm::vec3(tileSize * 7, 0, 6 * tileSize - (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r39 = new Rail{ glm::vec3(tileSize * 7, 0, 6 * tileSize - (1.4f / 2)), glm::vec3(tileSize * 6, 0, 6 * tileSize - (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r40 = new Rail{ glm::vec3(tileSize * 6, 0, 6 * tileSize - (1.4f / 2)), glm::vec3(tileSize * 5, 0, 6 * tileSize - (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r41 = new Rail{ glm::vec3(tileSize * 5, 0, 6 * tileSize - (1.4f / 2)), glm::vec3(tileSize * 4, 0, 6 * tileSize - (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r42 = new Rail{ glm::vec3(tileSize * 4, 0, 6 * tileSize - (1.4f / 2)), glm::vec3(tileSize * 3, 0, 6 * tileSize - (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r43 = new Rail{ glm::vec3(tileSize * 3 - (1.4f / 2), 0, 6 * tileSize - 2 * (1.4f / 2)), glm::vec3(tileSize * 3 - (1.4f / 2), 0, 7 * tileSize - 2 * (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r44 = new Rail{ glm::vec3(tileSize * 3 - (1.4f / 2), 0, 7 * tileSize - 2 * (1.4f / 2)), glm::vec3(tileSize * 3 - (1.4f / 2), 0, 8 * tileSize - 2 * (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r45 = new Rail{ glm::vec3(tileSize * 3 - (1.4f / 2), 0, 8 * tileSize - 2 * (1.4f / 2)), glm::vec3(tileSize * 3 - (1.4f / 2), 0, 9 * tileSize - 2 * (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r46 = new Rail{ glm::vec3(tileSize * 3 - (1.4f / 2), 0, 9 * tileSize - 2 * (1.4f / 2)), glm::vec3(tileSize * 3 - (1.4f / 2), 0, 10 * tileSize - 2 * (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r47 = new Rail{ glm::vec3(tileSize * 3 - (1.4f / 2), 0, 10 * tileSize - 2 * (1.4f / 2)), glm::vec3(tileSize * 3 - (1.4f / 2), 0, 11 * tileSize - 2 * (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r48 = new Rail{ glm::vec3(tileSize * 3, 0, 11 * tileSize - (1.4f / 2)), glm::vec3(tileSize * 2, 0, 11 * tileSize - (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r49 = new Rail{ glm::vec3(tileSize * 2, 0, 11 * tileSize - (1.4f / 2)), glm::vec3(tileSize, 0, 11 * tileSize - (1.4f / 2)), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r50 = new Rail{ glm::vec3(tileSize + (1.4f / 2), 0, 11 * tileSize - 1.4f), glm::vec3(tileSize + (1.4f / 2), 0, 10 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r51 = new Rail{ glm::vec3(tileSize + (1.4f / 2), 0, 10 * tileSize), glm::vec3(tileSize + (1.4f / 2), 0, 9 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r52 = new Rail{ glm::vec3(tileSize + (1.4f / 2), 0, 9 * tileSize), glm::vec3(tileSize + (1.4f / 2), 0, 8 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r53 = new Rail{ glm::vec3(tileSize + (1.4f / 2), 0, 8 * tileSize), glm::vec3(tileSize + (1.4f / 2), 0, 7 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r54 = new Rail{ glm::vec3(tileSize + (1.4f / 2), 0, 7 * tileSize), glm::vec3(tileSize + (1.4f / 2), 0, 6 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r55 = new Rail{ glm::vec3(tileSize + (1.4f / 2), 0, 6 * tileSize), glm::vec3(tileSize + (1.4f / 2), 0, 5 * tileSize), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };
    Rail* r56 = new Rail{ glm::vec3(tileSize + (1.4f / 2), 0, 5 * tileSize), glm::vec3(tileSize + (1.4f / 2), 0, 4 * tileSize), nullptr, nullptr, TUNEL, false, 0.0f, 0.0f };
    Rail* r57 = new Rail{ glm::vec3(tileSize + (1.4f / 2), 0, 4 * tileSize), glm::vec3(tileSize + (1.4f / 2), 0, 3 * tileSize), nullptr, nullptr, TUNEL, false, 0.0f, 0.0f };
    Rail* r58 = new Rail{ glm::vec3(tileSize + (1.4f / 2), 0, 3 * tileSize), glm::vec3(tileSize + (1.4f / 2), 0, 2 * tileSize), nullptr, nullptr, TUNEL, false, 0.0f, 0.0f };
    Rail* r59 = new Rail{ glm::vec3(tileSize + (1.4f / 2), 0, 2 * tileSize), glm::vec3(tileSize + (1.4f / 2), 0, 1 * tileSize), nullptr, nullptr, TUNEL, false, 0.0f, 0.0f };
    Rail* r60 = new Rail{ glm::vec3(tileSize + (1.4f / 2), 0, 1 * tileSize), glm::vec3(tileSize + (1.4f / 2), 0, 1.7f), nullptr, nullptr, NORMAL, false, 0.0f, 0.0f };

    r1->next = r2;
    r2->next = r3;
    r3->next = r4;
    r4->next = r5;
    r5->next = r6;
    r6->next = r7;
    r7->next = r8;
    r8->next = r9;
    r9->next = r10;
    r10->next = r11;
    r11->next = r12;
    r12->next = r13;
    r13->next = r14;
    r14->next = r15;
    r15->next = r16;
    r16->next = r17;
    r17->next = r18;
    r18->next = r19;
    r19->next = r20;
    r20->next = r21;
    r21->next = r22;
    r22->next = r23;
    r23->next = r24;
    r24->next = r25;
    r25->next = r26;
    r26->next = r27;
    r27->next = r28;
    r28->next = r29;
    r29->next = r30;
    r30->next = r31;
    r31->next = r32;
    r32->next = r33;
    r33->next = r34;
    r34->next = r35;
    r35->next = r36;
    r36->next = r37;
    r37->next = r38;
    r38->next = r39;
    r39->next = r40;
    r40->next = r41;
    r41->next = r42;
    r42->next = r43;
    r43->next = r44;
    r44->next = r45;
    r45->next = r46;
    r46->next = r47;
    r47->next = r48;
    r48->next = r49;
    r49->next = r50;
    r50->next = r51;
    r51->next = r52;
    r52->next = r53;
    r53->next = r54;
    r54->next = r55;
    r55->next = r56;
    r56->next = r57;
    r57->next = r58;
    r58->next = r59;
    r59->next = r60;
    r60->next = r1;

    r2->prev = r1;
    r3->prev = r2;
    r4->prev = r3;
    r5->prev = r4;
    r6->prev = r5;
    r7->prev = r6;
    r8->prev = r7;
    r9->prev = r8;
    r10->prev = r9;
    r11->prev = r10;
    r12->prev = r11;
    r13->prev = r12;
    r14->prev = r13;
    r15->prev = r14;
    r16->prev = r15;
    r17->prev = r16;
    r18->prev = r17;
    r19->prev = r18;
    r20->prev = r19;
    r21->prev = r20;
    r22->prev = r21;
    r23->prev = r22;
    r24->prev = r23;
    r25->prev = r24;
    r26->prev = r25;
    r27->prev = r26;
    r28->prev = r27;
    r29->prev = r28;
    r30->prev = r29;
    r31->prev = r30;
    r32->prev = r31;
    r33->prev = r32;
    r34->prev = r33;
    r35->prev = r34;
    r36->prev = r35;
    r37->prev = r36;
    r38->prev = r37;
    r39->prev = r38;
    r40->prev = r39;
    r41->prev = r40;
    r42->prev = r41;
    r43->prev = r42;
    r44->prev = r43;
    r45->prev = r44;
    r46->prev = r45;
    r47->prev = r46;
    r48->prev = r47;
    r49->prev = r48;
    r50->prev = r49;
    r51->prev = r50;
    r52->prev = r51;
    r53->prev = r52;
    r54->prev = r53;
    r55->prev = r54;
    r56->prev = r55;
    r57->prev = r56;
    r58->prev = r57;
    r59->prev = r58;
    r60->prev = r59;
    r1->prev = r60;

    Rail* rails[] = {
      r1, r2, r3, r4, r5, r6, r7, r8, r9, r10,
      r11, r12, r13, r14, r15, r16, r17, r18, r19, r20,
      r21, r22, r23, r24, r25, r26, r27, r28, r29, r30,
      r31, r32, r33, r34, r35, r36, r37, r38, r39, r40,
      r41, r42, r43, r44, r45, r46, r47, r48, r49, r50,
      r51, r52, r53, r54, r55, r56, r57, r58, r59, r60
    };

    // salvez toate sinele intr-un vector
    for (int i = 0; i < 60; i++)
        allRails.push_back(rails[i]);

    // initializez ce damage are initial si setez cat de grava e avaria, timpul de 
    // repartie, cat timp imi ia sa o repar si daca e in reparare sau nu
    for (Rail* r : allRails) {
        r->damageAmount = 1.0f;
        railStates[r] = RailState{ 0.0f, 0.0f, 1.0f, false };
    }
    
    // initializare tren
    train.rail = r1;
    train.progress = 0.0f;
    train.speed = 5.0f;
    train.position = r1->startPosition;
    train.destination = &stations[rand() % stations.size()];
    train.stationWaitTimer = 0;
    train.waitTimer = 0.0f;

    // initializare drezina, adica jucator
    player.rail = r1;
    player.progress = 0.0f;
    player.speed = 8.0f;
    player.angle = 0.0f;
    player.position = player.rail->startPosition;

    // definire dimensiuni pentru viewport, pentru minimap
    glm::ivec2 res = window->GetResolution();
    minimapViewport = {-100, 400, res.x / 2, res.y / 2 };

    // definire shader
    {
        Shader* shader = new Shader("LabShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "VertexShader.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "FragmentShader.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }


    {
        lightPosition = glm::vec3(0, 1, 1);
        materialShininess = 30;
        materialKd = 0.5;
        materialKs = 0.5;
    }

    fov = RADIANS(60.0f);
    perspective = true;

    orthoLeft = -2.0f; orthoRight = 2.0f;
    orthoBottom = -1.5f; orthoTop = 1.5f;
    zNear = 0.01f; zFar = 200.0f;

    projectionMatrix = glm::perspective(fov, window->props.aspectRatio, zNear, zFar);  
}

void Tema2::RenderSimpleMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::vec3& color)
{
    if (!mesh || !shader || !shader->GetProgramID())
        return;

    // Render an object using the specified shader and the specified position
    glUseProgram(shader->program);

    // Set shader uniforms for light & material properties
    // TODO(student): Set light position uniform
    glUniform3fv(glGetUniformLocation(shader->program, "light_position"), 1, glm::value_ptr(lightPosition));

    glm::vec3 eyePosition = camera->position;
    // TODO(student): Set eye position (camera position) uniform
    glUniform3fv(glGetUniformLocation(shader->program, "eye_position"), 1, glm::value_ptr(eyePosition));

    // TODO(student): Set material property uniforms (shininess, kd, ks, object color)
    glUniform1f(glGetUniformLocation(shader->program, "material_kd"), materialKd);

    glUniform1f(glGetUniformLocation(shader->program, "material_ks"), materialKs);

    glUniform1i(glGetUniformLocation(shader->program, "material_shininess"), materialShininess);

    glUniform3fv(glGetUniformLocation(shader->program, "object_color"), 1, glm::value_ptr(color));

    // Bind model matrix
    GLint loc_model_matrix = glGetUniformLocation(shader->program, "Model");
    glUniformMatrix4fv(loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    // Bind view matrix
    glm::mat4 viewMatrix = camera->GetViewMatrix();
    int loc_view_matrix = glGetUniformLocation(shader->program, "View");
    glUniformMatrix4fv(loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));

    // Bind projection matrix
    glm::mat4 projectionMatrix = this->projectionMatrix;
    int loc_projection_matrix = glGetUniformLocation(shader->program, "Projection");
    glUniformMatrix4fv(loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

    // Draw the object
    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    glDrawElements(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, 0);
}


void Tema2::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
    glViewport(0, 0, resolution.x, resolution.y);
}


void Tema2::Update(float deltaTimeSeconds) 
{
    // daca jocul inca continua, masor timpul
    if (!gameOver) {
        gameTimer += deltaTimeSeconds;
    }

    // jocul se termina
    if (gameOver) {
        FereastraGameOver();
        return;
    }

    // generez terenul
    for (int i = 0; i < podea.size(); i++) {
        for (int j = 0; j < podea[i].size(); j++) {
            glm::mat4 model = glm::mat4(1);
            model = glm::translate(model, glm::vec3(j * tileSize, 0, i * tileSize));
            model = glm::scale(model, glm::vec3(tileSize, 1, tileSize));

            glm::vec3 color;
            if (podea[i][j] == campie) {
                color = glm::vec3(0, 0.5f, 0);
            }
            else if (podea[i][j] == apa) {
                color = glm::vec3(0, 0, 0.7f);
            } 
            else if (podea[i][j] == munte) {
                color = glm::vec3(0.6f, 0.4f, 0.2f);
            }

            RenderSimpleMesh(meshes["patrat"], shaders["LabShader"], model, color);
        }
    }

    // generez statiile
    for (Station& st : stations)
    {
        glm::mat4 model = glm::mat4(1);
        model = glm::translate(model, st.position);
        model = glm::scale(model, st.size);

        RenderSimpleMesh(st.mesh, shaders["LabShader"], model, st.color);
    }

    // stabilesc viteza drezinei
    if (window->KeyHold(GLFW_KEY_LEFT_SHIFT)) {
        player.speed = 12.0f;
    }
    else {
        player.speed = 8.0f;
    }

    // setez camera third person pentru drezina
    glm::mat4 view = camera->GetViewMatrix();
    // inversez pentru a obtine directiile reale
    glm::mat4 invView = glm::inverse(view);
    // vectorul inainte, adica in ce directie se uita camera
    glm::vec3 camForward = glm::normalize(glm::vec3(invView * glm::vec4(0.0f, 0.0f, -1.0f, 0.0f)));
    // elimin ce am pe axa y pentru ca drezina nu creste pe inaltime
    camForward.y = 0.0f;
    camForward = glm::normalize(camForward);
    // obtin directia laterala
    glm::vec3 camRight = glm::normalize(glm::cross(camForward, glm::vec3(0.0f, 1.0f, 0.0f)));

    // daca sunt in third person ma mut cu I, J, K, L, altfel ma mut cu sageti
    glm::vec3 moveVec(0.0f);
    if (cameraPrincipala) {
        if (window->KeyHold(GLFW_KEY_I)) moveVec += camForward;
        if (window->KeyHold(GLFW_KEY_K)) moveVec -= camForward;
        if (window->KeyHold(GLFW_KEY_L)) moveVec += camRight;
        if (window->KeyHold(GLFW_KEY_J)) moveVec -= camRight;
    }
    else {
        if (window->KeyHold(GLFW_KEY_UP)) moveVec += camForward;
        if (window->KeyHold(GLFW_KEY_DOWN)) moveVec -= camForward;
        if (window->KeyHold(GLFW_KEY_RIGHT)) moveVec += camRight;
        if (window->KeyHold(GLFW_KEY_LEFT)) moveVec -= camRight;
    }

    // daca jucatorul a apasat o tasta ca sa miste drezina
    if (glm::length(moveVec) > 0.001f) {
        // setez viteza de rotire
        float turnSpeed = 2.0f;
        // viteza reala cu care se misca
        float moveSpeed = player.speed * deltaTimeSeconds;

        // ca sa stiu ce tasta a apasat jucatorul
        bool forward = false;
        bool backward = false;
        bool left = false;
        bool right = false;

        // aici stabilesc pentru fiecare directie ce tasta am si de asemenea in functie de tipul camerei
        if (cameraPrincipala) {
            forward = window->KeyHold(GLFW_KEY_I);
            backward = window->KeyHold(GLFW_KEY_K);
            left = window->KeyHold(GLFW_KEY_J);
            right = window->KeyHold(GLFW_KEY_L);
        }
        else {
            forward = window->KeyHold(GLFW_KEY_UP);
            backward = window->KeyHold(GLFW_KEY_DOWN);
            left = window->KeyHold(GLFW_KEY_LEFT);
            right = window->KeyHold(GLFW_KEY_RIGHT);
        }

        // daca jucatorul face stanga sau dreapta, se roteste
        if (left) {
            player.angle += turnSpeed * deltaTimeSeconds;
        }
        else if (right) {
            player.angle -= turnSpeed * deltaTimeSeconds;
        }

        // calculez directia inainte a drezinei
        glm::vec3 forwardDir = glm::vec3(sin(player.angle + RADIANS(90)), 0, cos(player.angle + RADIANS(90)));

        // daca merge in fata, nu se roteste
        if (forward) {
            player.position += forwardDir * moveSpeed;
        }

        // daca merge cu spatele nu se roteste
        if (backward) {
            player.position -= forwardDir * moveSpeed;
        }
    }

    // ii pun bariere ca sa nu iasa de pe teren
    if (player.position.x < mapMinX + 1.0f) {
        player.position.x = mapMinX + 1.0f;
    }

    if (player.position.x > mapMaxX - 1.0f) {
        player.position.x = mapMaxX - 1.0f;
    }

    if (player.position.z < mapMinZ + 1.0f) {
        player.position.z = mapMinZ + 1.0f;
    }

    if (player.position.z > mapMaxZ - 1.0f) {
        player.position.z = mapMaxZ - 1.0f;
    }

    // pe y ii dau aceeasi pozitie ca la tren
    player.position.y = train.position.y;

    // pentru sine avariate
    Rail* sinaAvariata = nullptr;
    float minDist = 99999.0f;

    // caut cea mai apropiata sina avariata
    for (Rail* r : allRails) {
        // sar peste sinele neavariate
        if (!r->isDamaged) {
            continue;
        }

        // salvez pozitia de start si end a sinei avariate
        glm::vec3 s = r->startPosition;
        glm::vec3 e = r->endPosition;
        glm::vec3 directionSina = e - s;
        glm::vec3 directionPlayer = player.position - s;

        // aflu cat de departe se afla drezina de sina avariata
        float t = glm::dot(directionPlayer, directionSina) / glm::dot(directionSina, directionSina);
        t = glm::clamp(t, 0.0f, 1.0f);

        // calculez punctul de pe sina cel mai apropiat de drezina
        glm::vec3 closest = s + directionSina * t;
        float dist = glm::distance(closest, player.position);

        // daca drezina este destul de aproape de sina, o setez ca sina avariata cea mai apropiata
        if (dist < repairRadius && dist < minDist)
        {
            minDist = dist;
            sinaAvariata = r;
        }
    }

    // daca gasesc o sina avariata
    if (sinaAvariata) {
        // extrag starea curenta a sinei
        RailState& rs = railStates[sinaAvariata];

        // afisez text cu faptul ca pot repara sina deoarece sunt indeajuns de aproape
        textRenderer->RenderText("Press and hold F to repair", 900, 10, 0.5f, glm::vec3(1, 1, 1));

        // daca tin F apasat, incepe sa se repare sina
        if (window->KeyHold(GLFW_KEY_F)) {
            rs.beingRepaired = true;
            rs.repairTimer += deltaTimeSeconds;

            // actualizez timpul de reparare cu cat sina sta mai mult avariata
            rs.repairRequired = std::max(0.1f, 1.0f * rs.avarie);

            // calculez progresul de reparare in functie de cat timp am tinut F apasat si de cat timp am nevoie sa repar
            float pct = rs.repairTimer / rs.repairRequired;

            if (pct < 0.0f) {
                pct = 0.0f;
            }

            if (pct > 1.0f) {
                pct = 1.0f;
            }

            // afisez procentul de progres al reparatiei pe ecran
            std::string pctText = "Repair progress: " + std::to_string((int)(pct * 100.0f)) + "%";
            textRenderer->RenderText(pctText, 950, 40, 0.5f, glm::vec3(1, 1, 0));

            // daca repararea s-a terminat
            if (rs.repairTimer >= rs.repairRequired)
            {
                // resetez sina la starea normla, adica nu mai e avariata
                sinaAvariata->isDamaged = false;
                sinaAvariata->flicker = 0.0f;
                rs.avarie = 0.0f;
                rs.repairTimer = 0.0f;
                rs.repairRequired = 1.0f;
                rs.beingRepaired = false;
                sinaAvariata->damageAmount = 1.0f;
            }
        }
    }
    else
    {
        // daca am inceput reparatia, dar plec, ma asigur ca se reseteaza parametri si sina ramane avariata
        for (std::pair<Rail* const, RailState>& curr : railStates) {
            if (curr.second.beingRepaired) {
                curr.second.beingRepaired = false;
                curr.second.repairTimer = 0.0f;
            }
        }
    }

    // generez drezina
    {
        glm::mat4 model = glm::mat4(1);
        model = glm::translate(model, player.position);
        model = glm::rotate(model, player.angle, glm::vec3(0, 1, 0));

        RenderSimpleMesh(meshes["drezina"], shaders["VertexNormal"], model, glm::vec3(0, 0, 0));
    }

    // pozitii pentru piese si punctul in jurul caruia se intampla animatia
    glm::vec3 punctAnimatie = glm::vec3(-0.0f, 1.5f, -0.1f);
    glm::vec3 cilindruMare = glm::vec3(1.0f, 2.0f, -0.1f);
    glm::vec3 maner1 = glm::vec3(1.1f, 2.0f, -0.6f);
    glm::vec3 maner2 = glm::vec3(-1.1f, 2.0f, -0.6f);

    // pentru scalare
    glm::vec3 sc2 = glm::vec3(0.2f, 2.0f, 0.2f);
    glm::vec3 sc3 = glm::vec3(0.2f, 1.0f, 0.2f);

    // aici calculez animatia cu ce numere se va aplica
    float animatie = sin(gameTimer * 4.5f) * glm::radians(18.0f);

    // setez exact pozitia
    glm::mat4 world(1.0f);
    world = glm::translate(world, player.position);
    world = glm::rotate(world, player.angle, glm::vec3(0, 1, 0));

    // calculare pozitii relativa, adica diferenta intre cele 2 puncte, nu pozitia
    glm::vec3 relCilindru = cilindruMare - punctAnimatie;
    glm::vec3 relManer1 = maner1 - punctAnimatie;
    glm::vec3 relManer2 = maner2 - punctAnimatie;

    // generez cilindrul cel mai lung
    {
        glm::mat4 model = world;

        // aplic animatia
        model = glm::translate(model, punctAnimatie);
        model = glm::rotate(model, animatie, glm::vec3(0, 0, 1));
        model = glm::translate(model, relCilindru);
        model = glm::rotate(model, RADIANS(90.0f), glm::vec3(0, 0, 1));
        model = glm::scale(model, sc2);

        RenderSimpleMesh(meshes["cilindru"], shaders["LabShader"], model, glm::vec3(0.9f, 0.6f, 0.9f));
    }

    // generez maner 1
    {
        glm::mat4 model = world;

        // aplic animatia
        model = glm::translate(model, punctAnimatie);
        model = glm::rotate(model, animatie, glm::vec3(0, 0, 1));
        model = glm::translate(model, relManer1);
        model = glm::rotate(model, RADIANS(90.0f), glm::vec3(1, 0, 0));
        model = glm::scale(model, sc3);

        RenderSimpleMesh(meshes["cilindru"], shaders["LabShader"], model, glm::vec3(0.4f, 0.6f, 0.1f));
    }

    // generez maner 2
    {
        glm::mat4 model = world;

        // aplic animatia
        model = glm::translate(model, punctAnimatie);
        model = glm::rotate(model, animatie, glm::vec3(0, 0, 1));
        model = glm::translate(model, relManer2);
        model = glm::rotate(model, RADIANS(90.0f), glm::vec3(1, 0, 0));
        model = glm::scale(model, sc3);

        RenderSimpleMesh(meshes["cilindru"], shaders["LabShader"], model, glm::vec3(0.4f, 0.6f, 0.1f));
    }

    // calculez directia trenului
    glm::vec3 start = train.rail->startPosition;
    glm::vec3 end = train.rail->endPosition;
    train.direction = glm::normalize(end - start);
    train.angle = atan2(train.direction.x, train.direction.z) - RADIANS(90);

    // pozitia locomotivei pe sine
    glm::vec3 locoPos = glm::mix(start, end, train.progress) + glm::vec3(0, 0.4f, 0);
    train.position = locoPos;
    // definesc dimensiunea pentru coliziuni
    glm::vec3 locoSize = glm::vec3(4.0f, 0.6f, 1.5f);
    // construiesc dreptunghiul AABB
    AABB locoBox = CoordonateAABB(locoPos, locoSize);

    // pentru verificarea coliziunilor
    bool mustStop = false;

    // daca trenul aproape a ajuns la finalul unei sine, trece la urmatoarea
    Rail* nextRail = train.rail;
    if (train.progress > 0.9f) {
        nextRail = train.rail->next;
    }

    // daca sina e avariata
    if (nextRail->isDamaged) {
        // trenul trebuie sa se opreasca
        mustStop = true;

        // incep sa masor timpul
        train.waitTimer += deltaTimeSeconds;

        // calculez cat timp mai are ramas pana se incheie jocul
        float remaining = 30.0f - train.waitTimer;
        if (remaining < 0) {
            remaining = 0.0f;
        }

        // afisez si pe ecran
        int remaingSec = (int)std::ceil(remaining);
        std::string waitText = "Time until game over: " + std::to_string(remaingSec) + "s";
        textRenderer->RenderText(waitText, 400, 60, 0.7f, glm::vec3(1, 1, 0));
    }
    else {
        // resetez timpul de asteptare
        train.waitTimer = 0.0f;
    }
    
    // daca trenul inca merge
    if (!trainStopped && !mustStop && stationCooldown <= 0.0f) {
        // parcurg statiile
        for (Station& st : stations) {
            // daca nu a gasti statia destinatie, nu se opreste
            if (&st != train.destination)
                continue;

            // stabilesc zona de oprire
            glm::vec3 zoneSize = glm::vec3(1.5f, st.size.y, 1.5f);
            AABB zoneBox = CoordonateAABB(st.stopPoint, zoneSize);

            // verific coliziunea si stabilesc daca trenul trebuie sa se opreasca
            if (CheckAABBColiziune(locoBox, zoneBox)) {
                mustStop = true;
                break;
            }
        }
    }

    // daca am sina avariata si trenul sta mai mult de 30 s, gameover, altfel resetez timerul
    static float damageWaitTimer = 0.0f;
    if (nextRail->isDamaged) {
        damageWaitTimer += deltaTimeSeconds;

        if (damageWaitTimer >= 30.0f) {
            gameOver = true;
        }
    } else {
        damageWaitTimer = 0.0f;
    }

    // daca trenul s-a oprit
    if (trainStopped) {
        // scad timpul de stationare, e limitat
        stationStopTimer -= deltaTimeSeconds;

        // timpul a ajuns la 0
        if (stationStopTimer <= 0.0f) {
            // daca sina din fata e avariata, se opreste si asteapta sa fie reparata
            if (train.rail->isDamaged || train.rail->next->isDamaged) {
                // reverifica constant
                stationStopTimer = 1.0f;
            }
            else
            {
                // trenul porneste
                trainStopped = false;
                train.speed = 5.0f;
                stationCooldown = 1.0f; // ca sa nu se mai opreasca de 2 ori in statie
                train.destination = &stations[rand() % stations.size()];
            }
        }
    }
    else
    {
        // daca nu s-a oprit, dar trebuia, se opresete automat dupa 2 secunde
        if (mustStop && !trainStopped) {
            train.speed = 0;
            trainStopped = true;

            stationStopTimer = 2.0f;
        }
        else if (!mustStop)
        {
            // circula ca in mod normal
            train.speed = 5.0f;
        }
    }

    // ca sa nu mi se intample sa se opreasca de 2 ori in aceeasi statie consecutiv cand nici nu a plecat bine
    if (stationCooldown > 0.0f)
        stationCooldown -= deltaTimeSeconds;

    // trenul merge
    if (!trainStopped) {
        // calculez lungimea sinei
        Rail* r = train.rail;
        float sinaLength = glm::length(r->endPosition - r->startPosition);

        // calculez progress
        train.progress += (train.speed / sinaLength) * deltaTimeSeconds;

        // trec pe urmatorul segment cand depaseste 1.0f
        while (train.progress >= 1.0f) {
            train.progress -= 1.0f;
            train.rail = train.rail->next;

            // recalculez lungimea
            r = train.rail;
            sinaLength = glm::length(r->endPosition - r->startPosition);
        }
    }

    // generare locomotiva
    {
        glm::mat4 model = glm::mat4(1);
        model = glm::translate(model, locoPos);
        model = glm::rotate(model, train.angle, glm::vec3(0, 1, 0));

        RenderSimpleMesh(meshes["locomotiva"], shaders["VertexNormal"], model, glm::vec3(0, 0, 0));
    }

    int numVagoane = 3;
    float distVagon = 4.0f;

    // generare vagoane
    for (int i = 1; i <= numVagoane; i++) {
        // obtin poztia reala
        BackInfo B = GetPositionBack(train.rail, train.progress, i * distVagon);

        // aflu directia
        glm::vec3 s = B.rail->startPosition;
        glm::vec3 e = B.rail->endPosition;
        glm::vec3 direction = glm::normalize(e - s);
        float angle = atan2(direction.x, direction.z) + RADIANS(90);

        glm::mat4 model = glm::mat4(1);
        model = glm::translate(model, B.pos + glm::vec3(0, 0.4f, 0));
        model = glm::rotate(model, angle, glm::vec3(0, 1, 0));

        RenderSimpleMesh(meshes["vagon"], shaders["VertexNormal"], model, glm::vec3(0, 0, 0));
    }

    // generez o avarie la un anumit timp
    damageTimer += deltaTimeSeconds;

    if (damageTimer >= damageInterval) {
        damageTimer = 0.0f;

        // aleg o sina random
        int index = rand() % allRails.size();
        Rail* r = allRails[index];

        // o marchez ca si avariata
        r->isDamaged = true;
        r->flicker = 0.0f;

        // resetez starea sinei pentru avarie
        RailState& rs = railStates[r];
        rs.avarie = 1.0f;
        rs.repairTimer = 0.0f;
        rs.repairRequired = 1.0f * rs.avarie;
        rs.beingRepaired = false;

        r->damageAmount = rs.avarie;
    }

    for (auto& curr : railStates) {
        // extrag sina
        Rail* r = curr.first;
        RailState& s = curr.second;

        if (!r->isDamaged) 
            continue;

        // daca sina e avariata si nu e reparata cres nivelul de dificultate in repararea ei
        if (!s.beingRepaired) {
            s.avarie += 0.2f * deltaTimeSeconds;
            if (s.avarie > 5.0f) s.avarie = 5.0f;
        }

        // recalculez timpul pentru reparare
        s.repairRequired = std::max(0.1f, 1.0f * s.avarie);
        r->damageAmount = s.avarie;
    }

    // generare sine
    Rail* current = train.rail;
    Rail* startRail = current;

    do {
        glm::vec3 s = current->startPosition;
        glm::vec3 e = current->endPosition;
        current->flicker += deltaTimeSeconds * 20.0f;

        if (current->type == NORMAL) 
            DrawRailNormal(current);
        else if (current->type == POD)    
            DrawRailPod(current);
        else if (current->type == TUNEL)  
            DrawRailTunel(current);

        current = current->next;

    } while (current != startRail);

    int damagedCount = 0;

    // numar cate sine sunt avariate
    for (Rail* r : allRails) {
        if (r->isDamaged)
            damagedCount++;
    }

    // afisez pe ecran cate sine sunt nereparate
    std::string numSineText = "Sine nereparate: " + std::to_string(damagedCount);
    textRenderer->RenderText(numSineText, 10, 10, 0.5f, glm::vec3(1, 1, 1));

    // calculez daca s-au stricat peste jumatate
    float percentage = float(damagedCount) / float(allRails.size());
    // daca da, e gameOver
    if (percentage > 0.5f) {
        gameOver = true;
    }

    // pentru a nu cobora sub podea
    if (camera->position.y < 1.1f)
        camera->position.y = 1.1f;

    // salvez camera initiala, cea din Init
    static bool savedInitialCamera = false;
    static glm::vec3 initialCamPos;
    static glm::vec3 initialCamForward;
    static glm::vec3 initialCamUp;
    static bool wasTPSActive = false;

    // aici salvez datele camerei principale, o singura data 
    if (!savedInitialCamera) {
        initialCamPos = camera->position;
        glm::mat4 view = camera->GetViewMatrix();
        glm::mat4 invView = glm::inverse(view);
        initialCamForward = glm::normalize(glm::vec3(invView * glm::vec4(0.0f, 0.0f, -1.0f, 0.0f)));
        initialCamUp = glm::normalize(glm::vec3(invView * glm::vec4(0.0f, 1.0f, 0.0f, 0.0f)));
        savedInitialCamera = true;
    }

    // verific cu ce se misca jucatorul, cu drezina sau nu
    bool playerMovingKeys = window->KeyHold(GLFW_KEY_I) || window->KeyHold(GLFW_KEY_K) ||
        window->KeyHold(GLFW_KEY_J) || window->KeyHold(GLFW_KEY_L) || cameraPrincipala;

    // daca cu drezina, activez camera de tip third person
    if (playerMovingKeys) {
        // pentru a nu mai fi miscarile bruste, pastrez o directie a camerei daca drezina se misca brusc
        static glm::vec3 miscariLine = glm::vec3(0.0f, 0.0f, 1.0f);

        // directia incotro se uita drezina, nu tin cont de miscarile bruste
        glm::vec3 direction = glm::normalize(glm::vec3(sin(player.angle + RADIANS(90)), 0, cos(player.angle + RADIANS(90))));

        // fac ca miscarile bruste sa fie mai line prin interpolare, 8.0f e cat de repede se aliniaza camera
        float forward = glm::clamp(deltaTimeSeconds * 8.0f, 0.0f, 1.0f);
        miscariLine = glm::normalize(glm::mix(miscariLine, direction, forward));

        // calculez pozitia pentru camera, cat de in spate, cate de sus, si cat de lin se misca
        float followDistance = 8.0f;
        float followHeight = 6.0f;
        float speed = 6.0f;
        glm::vec3 targetOffset(0.0f, 1.2f, 0.0f);
        // pozitia camerei
        glm::vec3 pos = player.position - miscariLine * followDistance + glm::vec3(0.0f, followHeight, 0.0f);
        
        // fac miscarea mai lina, calculez cat de mult se misca camera spre pozitie
        float alpha = deltaTimeSeconds * speed;
        if (alpha < 0.0f)
            alpha = 0.0f;
        else if (alpha > 1.0f)
            alpha = 1.0f;

        // ma apropi treptat
        camera->position = glm::mix(camera->position, pos, alpha);

        // setez bariera pe oy
        if (camera->position.y < 1.1f) 
            camera->position.y = 1.1f;

        // setez pentru ultima data camera pentru drezina, dupa ce am facut miscarea mai lina
        glm::vec3 finalPos = player.position + targetOffset;
        camera->Set(camera->position, finalPos, glm::vec3(0, 1, 0));

        wasTPSActive = true;
    }
    else {
        // altfel revin la camera initiala
        if (wasTPSActive) {
            camera->position = initialCamPos;
            glm::vec3 restoreTarget = initialCamPos + initialCamForward;
            camera->Set(camera->position, restoreTarget, initialCamUp);
            wasTPSActive = false;
        }
    }

    // calculez timpul curent
    int seconds = (int)gameTimer;
    int minutes = seconds / 60;
    seconds = seconds % 60;

    // scriu timpul pe ecran
    std::string timeText = "Time: " + std::to_string(minutes) + ":" + (seconds < 10 ? "0" : "") + std::to_string(seconds);
    textRenderer->RenderText(timeText, 500, 10, 1.0f, glm::vec3(1, 1, 1));

    // desenare minimap
    glClear(GL_DEPTH_BUFFER_BIT);
    glViewport(minimapViewport.x, minimapViewport.y, minimapViewport.width, minimapViewport.height);
    DrawMinimap();
}


void Tema2::FereastraGameOver()
{
    glm::ivec2 res = window->GetResolution();

    glDisable(GL_DEPTH_TEST);
    glViewport(0, 0, res.x, res.y);

    textRenderer->RenderText("Game Over! ", 500, 100, 1.0f, glm::vec3(1, 1, 1));
    textRenderer->RenderText("Please press R to restart or Q to exit!", 400, 695, 0.5f, glm::vec3(1, 1, 1));

    glEnable(GL_DEPTH_TEST);
}


void Tema2::RenderMeshMinimap(Mesh* mesh, glm::mat4& model, glm::mat4& view, glm::mat4& proj, glm::vec3& color)
{
    Shader* shader = shaders["LabShader"];
    glUseProgram(shader->program);
    glUniform3fv(glGetUniformLocation(shader->program, "light_position"), 1, glm::value_ptr(lightPosition));
    glUniform3fv(glGetUniformLocation(shader->program, "eye_position"), 1, glm::value_ptr(camera->position));
    glUniform1f(glGetUniformLocation(shader->program, "material_kd"), 1.0f);
    glUniform1f(glGetUniformLocation(shader->program, "material_ks"), 0.0f);
    glUniform1i(glGetUniformLocation(shader->program, "material_shininess"), 1);
    glUniform3fv(glGetUniformLocation(shader->program, "object_color"), 1, glm::value_ptr(color));
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "Model"), 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "View"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "Projection"), 1, GL_FALSE, glm::value_ptr(proj));
    mesh->Render();
}


void Tema2::DrawMinimap()
{
    // setez camera ortografica
    glm::mat4 minimapProj = glm::ortho(-80.f, 80.f, -80.f, 80.f, 0.1f, 300.f);
    // de unde se vede, adica centru
    glm::vec3 center = glm::vec3(40, 0, 40);
    // pozitia camerei
    glm::vec3 eye = center + glm::vec3(0, 150, 0);
    // construiesc matricea, muta camera la pozitia eye, o roteste sa se uite spre centru si directia in sus
    glm::mat4 minimapView = glm::lookAt(eye, center, glm::vec3(0, 0, -1));

    // generez podeaua
    for (int i = 0; i < podea.size(); i++) {
        for (int j = 0; j < podea[i].size(); j++) {
            glm::mat4 model = glm::mat4(1);
            model = glm::translate(model, glm::vec3(j * tileSize, 0, i * tileSize));
            model = glm::scale(model, glm::vec3(tileSize, 0.1f, tileSize));

            glm::vec3 color;
            if (podea[i][j] == campie) {
                color = glm::vec3(0, 0.5f, 0);
            }
            else if(podea[i][j] == apa) {   
                color = glm::vec3(0, 0, 0.7f);
            }
            else if (podea[i][j] == munte) {
                color = glm::vec3(0.6f, 0.4f, 0.2f);
            }

            RenderMeshMinimap(meshes["patrat"], model, minimapView, minimapProj, color);
        }
    }

    // generez statiile
    for (Station& st : stations) {
        glm::mat4 model = glm::mat4(1);
        model = glm::translate(model, st.position);
        model = glm::scale(model, st.size);

        RenderMeshMinimap(st.mesh, model, minimapView, minimapProj, st.color);
    }

    // generez sinele
    for (Rail* r : allRails) {
        // extrag pozitia de start si end si calculez mijlocul
        glm::vec3 s = r->startPosition;
        glm::vec3 e = r->endPosition;
        glm::vec3 mid = (s + e) / 2.0f;

        // calculez lungimea si unghiul
        float len = glm::length(e - s);
        float angle = atan2(e.x - s.x, e.z - s.z);

        glm::mat4 model = glm::mat4(1);
        // calculez centrul si ii dau un mic offset ca sa nu am suprapuneri
        glm::vec3 center_offset = glm::normalize(e - s) / 4.0f;
        model = glm::translate(model, mid + glm::vec3(0, 0.6f, 0) + center_offset);
        model = glm::rotate(model, angle, glm::vec3(0, 1, 0));
        model = glm::scale(model, glm::vec3(1.0f, 0.1f, len + 0.5f));

        // setare culoare sina
        glm::vec3 railColor = glm::vec3(0.0f, 0.0f, 0.0f);
        if (r->isDamaged) {
            railColor = glm::vec3(1.0f, 0.0f, 0.0f);
        }
        else {
            railColor = glm::vec3(0.5f, 0.5f, 0.5f);
        }

        RenderMeshMinimap(meshes["paralelipiped"], model, minimapView, minimapProj, railColor);
    }

    // generez trenul
    glm::mat4 t = glm::mat4(1);
    t = glm::translate(t, train.position + glm::vec3(0, 1.0f, 0));
    t = glm::rotate(t, train.angle, glm::vec3(0, 1, 0));
    t = glm::scale(t, glm::vec3(1.0f, 0.2f, 1.0f));
    RenderMeshMinimap(meshes["paralelipiped"], t, minimapView, minimapProj, glm::vec3(0, 0, 1.0f));

    // generez drezina
    glm::mat4 d = glm::mat4(1);
    d = glm::translate(d, player.position + glm::vec3(0, 1.0f, 0));
    d = glm::scale(d, glm::vec3(1.0f, 0.2f, 1.0f));
    RenderMeshMinimap(meshes["paralelipiped"], d, minimapView, minimapProj, glm::vec3(0, 1.0f, 0));
}


Tema2::BackInfo Tema2::GetPositionBack(Rail* rail, float progress, float distance)
{
    // sina curenta
    Rail* r = rail;
    glm::vec3 s = r->startPosition;
    glm::vec3 e = r->endPosition;

    // calculez lungimea sinei si distanta din spate
    float length = glm::length(e - s);
    float distInSpate = progress * length;
    // cat mai am in spate ca distanta
    float remainingBack = distInSpate - distance;

    // cat timp mai am distanta in spate, recalculez info-ul
    while (remainingBack < 0.0f) {
        r = r->prev;
        s = r->startPosition;
        e = r->endPosition;

        // recalculez lungimea si distanta ramasa
        float len = glm::length(e - s);
        remainingBack += len;
    }

    // calculez progresul si directia
    float localProgress = remainingBack / glm::length(e - s);
    glm::vec3 direction = glm::normalize(e - s);

    // salvez datele
    BackInfo info;
    info.pos = s + direction * remainingBack;
    info.rail = r;
    info.localProgress = localProgress;
    return info;
}


void Tema2::DrawRailNormal(Rail* rail)
{
    // de unde incepe si unde se termina sina
    glm::vec3 start = rail->startPosition;
    glm::vec3 end = rail->endPosition;

    // calculez vectorul directie, lungimea si unghiul pentru rotatie
    glm::vec3 direction = normalize(end - start);
    float length = glm::length(end - start);
    float angle = atan2(direction.x, direction.z);

    // setez la ce inaltime sa fie sina normala
    float yHeight = 0.3f;

    glm::mat4 model = glm::mat4(1);
    // calculez centrul sinei
    glm::vec3 center = start + direction * (length / 2.0f) + glm::vec3(0, yHeight, 0);
    // translatez pe mijloc
    model = glm::translate(model, center);
    // rotesc dupa directia sinei
    model = glm::rotate(model, angle, glm::vec3(0, 1, 0));

    glm::vec3 color = glm::vec3(0, 0, 0);

    // daca sina e avariata, o deformez geometric cu un unghi de 45 de grade si face flicker
    if (rail->isDamaged)
    {
        // va face flicker intre alb si rosu, setez intervalul intre 0 si 1
        float f = sin(rail->flicker) / 2.0f + 0.5f;
        color = glm::mix(glm::vec3(1, 0, 0), glm::vec3(1, 1, 1), f);

        model = glm::rotate(model, RADIANS(45.0f), glm::vec3(0, 1, 0));
    }

    model = glm::scale(model, glm::vec3(1.4f, 0.2f, length));

    RenderSimpleMesh(meshes["paralelipiped"], shaders["LabShader"], model, color);
}


void Tema2::DrawRailTunel(Rail* rail)
{
    // de unde incepe si unde se termina sina
    glm::vec3 start = rail->startPosition;
    glm::vec3 end = rail->endPosition;

    // calculez vectorul directie, lungimea si unghiul pentru rotatie
    glm::vec3 direction = normalize(end - start);
    float length = glm::length(end - start);
    float angle = atan2(direction.x, direction.z);

    // setez la ce inaltime sa fie tunelul
    float yHeight = 0.3f;

    glm::mat4 model = glm::mat4(1);
    // calculez centrul sinei
    glm::vec3 center = start + direction * (length / 2.0f) + glm::vec3(0, yHeight, 0);
    // translatez pe mijloc
    model = glm::translate(model, center);
    // rotesc dupa directia sinei
    model = glm::rotate(model, angle, glm::vec3(0, 1, 0));

    // daca sina e avariata, o deformez geometric cu un unghi de 45 de grade
    if (rail->isDamaged) {
        model = glm::rotate(model, RADIANS(45.0f), glm::vec3(0, 1, 0));
    }

    // desenare intreaga sina
    for (int i = 0; i < 4; i++) {
        // setez culoarea din 2 in 2
        glm::vec3 color = glm::vec3(0, 0, 0);
        if (i % 2 == 0) {
            color = glm::vec3(0.6f, 0.1f, 0.1f);
        }
        else {
            color = glm::vec3(0.9f, 0.9f, 0.9f);
        }

        // flicker daca sina e avariata
        if (rail->isDamaged) {
            // va face flicker intre alb si rosu, setez intervalul intre 0 si 1
            float f = sin(rail->flicker) / 2.0f + 0.5f;
            color = glm::mix(glm::vec3(1, 0, 0), color, f);
        }

        // resetare matrice
        glm::mat4 model1 = model;

        // calculez offset pentru a alinia fiecare bucata in functie de centru
        float offset = (i - 1.5f) * 0.35f;

        // translatez si scalez in functie de ce am calculat deja
        model1 = glm::translate(model1, glm::vec3(offset, 0, 0));
        model1 = glm::scale(model1, glm::vec3(0.2f, 0.2f, length));

        RenderSimpleMesh(meshes["paralelipiped"], shaders["LabShader"], model1, color);
    }
}


void Tema2::DrawRailPod(Rail* rail)
{
    // de unde incepe si unde se termina sina
    glm::vec3 start = rail->startPosition;
    glm::vec3 end = rail->endPosition;

    // calculez vectorul directie, lungimea si unghiul pentru rotatie
    glm::vec3 direction = normalize(end - start);
    float length = glm::length(end - start);
    float angle = atan2(direction.x, direction.z);

    // setez la ce inaltime sa fie podul, ce lungime are, si generez lungimea unei bucati
    float yHeight = 0.3f;
    float width = 1.4f;
    float bucataLen = length / 4.0f;

    glm::mat4 model = glm::mat4(1);
    // calculez centrul sinei
    glm::vec3 center = start + direction * (length / 2.0f) + glm::vec3(0, yHeight, 0);
    // translatez pe mijloc
    model = glm::translate(model, center);
	// rotesc dupa directia sinei
    model = glm::rotate(model, angle, glm::vec3(0, 1, 0));

    // daca sina e avariata, o deformez geometric cu un unghi de 45 de grade
    if (rail->isDamaged) {
        model = glm::rotate(model, RADIANS(45.0f), glm::vec3(0, 1, 0));
    }

    // desenare intreaga sina
    for (int i = 0; i < 4; i++) {
        // setez culoarea din 2 in 2
		glm::vec3 color = glm::vec3(0, 0, 0);
        if (i % 2 == 0) {
            color = glm::vec3(0.9f, 0.9f, 0.3f);
        }
        else {
            color = glm::vec3(0.3f, 0.3f, 0.9f);
        }

        // flicker daca sina e avariata
        if (rail->isDamaged) {
            // va face flicker intre alb si rosu, setez intervalul intre 0 si 1
            float f = sin(rail->flicker) / 2.0f + 0.5f;
            color = glm::mix(glm::vec3(1, 0, 0), color, f);
        }

        // resetare matrice
        glm::mat4 model1 = model;

        // calculez offset pentru a alinia fiecare bucata in functie de centru
        float offset = (i - 1.5f) * bucataLen;

        // translatez si scalez in functie de ce am calculat deja
        model1 = glm::translate(model1, glm::vec3(0, 0, offset));
        model1 = glm::scale(model1, glm::vec3(width, 0.2f, bucataLen));

        RenderSimpleMesh(meshes["paralelipiped"], shaders["LabShader"], model1, color);
    }
}


bool Tema2::CheckAABBColiziune(AABB& a, AABB& b)
{
    // verific intersectia a 2 obiecte
    if ((a.min.x <= b.max.x && a.max.x >= b.min.x) &&
        (a.min.y <= b.max.y && a.max.y >= b.min.y) &&
        (a.min.z <= b.max.z && a.max.z >= b.min.z)) {
        return true;
    }

    return false;
}


Tema2::AABB Tema2::CoordonateAABB(glm::vec3 pos, glm::vec3 scale)
{
    // construiesc dreptunghiul AABB, aflu coordonatele minime si maxime
    AABB box;
    box.min = pos - scale / 2.0f;
    box.max = pos + scale / 2.0f;
    return box;
}


void Tema2::FrameEnd()
{
}

void Tema2::OnInputUpdate(float deltaTime, int mods)
{
    // move the camera only if MOUSE_RIGHT button is pressed
    if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT)) {
        float cameraSpeed = 10.0f;

        if (window->KeyHold(GLFW_KEY_W)) {
            // TODO(student): Translate the camera forward
            camera->TranslateForward(cameraSpeed * deltaTime);
        }

        if (window->KeyHold(GLFW_KEY_A)) {
            // TODO(student): Translate the camera to the left
            camera->TranslateRight(-cameraSpeed * deltaTime);
        }

        if (window->KeyHold(GLFW_KEY_S)) {
            // TODO(student): Translate the camera backward
            camera->TranslateForward(-cameraSpeed * deltaTime);
        }

        if (window->KeyHold(GLFW_KEY_D)) {
            // TODO(student): Translate the camera to the right
            camera->TranslateRight(cameraSpeed * deltaTime);
        }

        if (window->KeyHold(GLFW_KEY_Q)) {
            // TODO(student): Translate the camera downward
            camera->TranslateUpward(-cameraSpeed * deltaTime);
        }

        if (window->KeyHold(GLFW_KEY_E)) {
            // TODO(student): Translate the camera upward
            camera->TranslateUpward(cameraSpeed * deltaTime);
        }
    }

    // TODO(student): Change projection parameters. Declare any extra
    // variables you might need in the class header. Inspect this file
    // for any hardcoded projection arguments (can you find any?) and
    // replace them with those extra variables.
    float fovSpeed = RADIANS(30.0f);

    if (window->KeyHold(GLFW_KEY_1)) {
        fov -= fovSpeed * deltaTime;
        if (perspective)
            projectionMatrix = glm::perspective(fov, window->props.aspectRatio, zNear, zFar);
    }

    if (window->KeyHold(GLFW_KEY_2)) {
        fov += fovSpeed * deltaTime;
        if (perspective)
            projectionMatrix = glm::perspective(fov, window->props.aspectRatio, zNear, zFar);
    }

    if (!perspective) {
        if (window->KeyHold(GLFW_KEY_3)) {
            orthoLeft *= 0.95f;
            orthoRight *= 0.95f;
            orthoBottom *= 0.95f;
            orthoTop *= 0.95f;
            projectionMatrix = glm::ortho(orthoLeft, orthoRight, orthoBottom, orthoTop, zNear, zFar);
        }

        if (window->KeyHold(GLFW_KEY_4)) {
            orthoLeft *= 1.05f;
            orthoRight *= 1.05f;
            orthoBottom *= 1.05f;
            orthoTop *= 1.05f;
            projectionMatrix = glm::ortho(orthoLeft, orthoRight, orthoBottom, orthoTop, zNear, zFar);
        }
    }
}


void Tema2::OnKeyPress(int key, int mods)
{
    // Add key press event
    if (key == GLFW_KEY_T) {
        renderCameraTarget = !renderCameraTarget;
    }

    // TODO(student): Switch projections
    if (key == GLFW_KEY_O) {
        perspective = false;
        projectionMatrix = glm::ortho(orthoLeft, orthoRight, orthoBottom, orthoTop, zNear, zFar);
    }

    if (key == GLFW_KEY_P) {
        perspective = true;
        projectionMatrix = glm::perspective(fov, window->props.aspectRatio, zNear, zFar);
    }

    // restart game
    if (key == GLFW_KEY_R && gameOver) {
        RestartGame();
    }

    // end game
    if (key == GLFW_KEY_Q && gameOver) {
        window->Close();
    }

    // ca sa trec la camera third person
    if (key == GLFW_KEY_I || key == GLFW_KEY_J || key == GLFW_KEY_K || key == GLFW_KEY_L) {
        cameraPrincipala = true;
        return;
    }

    // ca ma reintorc la camera initiala
    if (key == GLFW_KEY_Y) {
        cameraPrincipala = false;
        return;
    }
}

void Tema2::RestartGame()
{
    // resetare variabile
    gameOver = false;
    trainStopped = false;
    damageTimer = 0.0f;
    stationStopTimer = 0.0f;
    stationCooldown = 0.0f;
    maxWaitTimer = 0.0f;
    gameTimer = 0.0f;

    // resetare tren
    train.rail = allRails[0];
    train.progress = 0.0f;
    train.speed = 5.0f;
    train.position = train.rail->startPosition;
    train.direction = glm::normalize(train.rail->endPosition - train.rail->startPosition);
    train.angle = atan2(train.direction.x, train.direction.z) - RADIANS(90);
    train.destination = &stations[rand() % stations.size()];
    train.stationWaitTimer = 0.0f;
    train.waitTimer = 0.0f;

    // resetare drezina
    player.rail = allRails[0];
    player.progress = 0.0f;
    player.position = player.rail->startPosition + glm::vec3(0, 0.4f, 0);
    player.speed = 8.0f;
    player.angle = 0.0f;

    // resetare sine
    for (Rail* r : allRails) {
        r->isDamaged = false;
        r->damageAmount = 1.0f;
        r->flicker = 0.0f;
    }

    // resetare stari sine
    railStates.clear();
    for (Rail* r : allRails) {
        railStates[r] = RailState{ 0.0f, 0.0f, 1.0f, false };
    }

    // revenire la camera initiala
    cameraPrincipala = false;
}


void Tema2::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Tema2::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event

    if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT)) {
        float sensivityOX = 0.001f;
        float sensivityOY = 0.001f;

        if (window->GetSpecialKeyState() == 0) {
            renderCameraTarget = false;
            // TODO(student): Rotate the camera in first-person mode around
            // OX and OY using `deltaX` and `deltaY`. Use the sensitivity
            // variables for setting up the rotation speed.
            camera->RotateFirstPerson_OX(-deltaY * sensivityOX);
            camera->RotateFirstPerson_OY(-deltaX * sensivityOY);
        }

        if (window->GetSpecialKeyState() & GLFW_MOD_CONTROL) {
            renderCameraTarget = true;
            // TODO(student): Rotate the camera in third-person mode around
            // OX and OY using `deltaX` and `deltaY`. Use the sensitivity
            // variables for setting up the rotation speed.
            camera->RotateThirdPerson_OX(-deltaY * sensivityOX);
            camera->RotateFirstPerson_OY(-deltaX * sensivityOY);
        }
    }
}


void Tema2::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
}


void Tema2::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}


void Tema2::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Tema2::OnWindowResize(int width, int height)
{
}
