
#include "raylib.h"
#include "raymath.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_ENEMIGOS 10

int main(void)
{
    
    InitWindow(1280, 720, "buckshot roulete");
    SetTargetFPS(60);

    srand((unsigned int)time(NULL));
    //Modelos
    Model escopeta = LoadModel("escopeta.glb");
    Model balaR = LoadModel("balaRoja.glb");
    Model mesa = LoadModel("mesa.glb");
    Model balaA = LoadModel("balaAzul.glb");

    //posiciones de los modelos
    Vector3 posicionArma = { 0.0f, 1.03f, 0.5f };
    Vector3 posicionbalaA = { 0.0f, 0.0f, 0.0f };
    Vector3 posicionbalaR = { 0.0f, 0.0f, 0.0f };
    Vector3 posicionMesa = { 0.0f, 0.0f, 0.0f };

    ////camara

    Vector3 objetivo = { 0.0f, 0.0f, 0.0f };
    float distancia = 12.0f;
    float yaw = 45.0f;
    float pitch = 35.0f;

    Camera3D camara = { 0 };

    camara.position = (Vector3){ 10.0f, 8.0f, 10.0f };
    camara.target = objetivo;
    camara.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camara.fovy = 60.0f;
    camara.projection = CAMERA_PERSPECTIVE;

    // CONTROL DEL MOUSE
    DisableCursor();

    //cargar shader
    Shader spotlight = LoadShader(
        "spotlight.vs",
        "spotlight.fs"
    );

    int locLightPower = GetShaderLocation(spotlight, "lightPower");
    float lightPower=1.0f;

    while (!WindowShouldClose())
    {
        float delta = GetFrameTime();

        //rotar lacamara
        Vector2 mouse = GetMouseDelta();

        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
        {
            yaw -= mouse.x * 0.3f;
            pitch += mouse.y * 0.3f;
        }

        //para que no se vaya mucho
        if (pitch > 85.0f) pitch = 85.0f;
        if (pitch < 5.0f) pitch = 5.0f;

        //zoom con la ruedita del mouse
        distancia -= GetMouseWheelMove() * 1.5f;

        if (distancia < 2.0f) distancia = 2.0f;
        if (distancia > 40.0f) distancia = 40.0f;

        //restart
        if (IsKeyPressed(KEY_R))
        {
            objetivo = (Vector3){ 0.0f, 0.0f, 0.0f };
            distancia = 12.0f;
            yaw = 45.0f;
            pitch = 35.0f;
        }

        //direccion de la camara inicial
        float radYaw = yaw * DEG2RAD;
        float radPitch = pitch * DEG2RAD;

        Vector3 direccion = {
            cosf(radPitch) * sinf(radYaw),
            sinf(radPitch),
            cosf(radPitch) * cosf(radYaw)
        };

        camara.position = Vector3Add(
            objetivo,
            Vector3Scale(direccion, distancia)
        );

        camara.target = objetivo;

        // MOVIMIENTO WASD
        Vector3 frente = Vector3Normalize(
            (Vector3){ direccion.x, 0.0f, direccion.z }
        );

        Vector3 derecha = Vector3Normalize(
            Vector3CrossProduct(frente, (Vector3){ 0, 1, 0 })
        );

        float velocidad = 8.0f * delta;

        if (IsKeyDown(KEY_W)) objetivo = Vector3Add(objetivo, Vector3Scale(frente, velocidad));

        if (IsKeyDown(KEY_S)) objetivo = Vector3Subtract(objetivo, Vector3Scale(frente, velocidad));

        if (IsKeyDown(KEY_D)) objetivo = Vector3Add(objetivo, Vector3Scale(derecha, velocidad));

        if (IsKeyDown(KEY_A)) objetivo = Vector3Subtract(objetivo, Vector3Scale(derecha, velocidad));

        if (IsKeyDown(KEY_SPACE)) objetivo.y += velocidad;

        if (IsKeyDown(KEY_LEFT_SHIFT)) objetivo.y -= velocidad;

        //actualizar camara
        camara.target = objetivo;

        camara.position = Vector3Add(
            objetivo,
            Vector3Scale(direccion, distancia)
        );

        //dibujar escena
        BeginDrawing();

            ClearBackground(RAYWHITE);

            BeginMode3D(camara);
                //0 0 
                DrawSphere((Vector3){ 0, 0.1f, 0 }, 0.15f, BLUE);

                //x
                DrawLine3D(
                    (Vector3){ -20, 0, 0 },
                    (Vector3){ 20, 0, 0 },
                    RED
                );
                //y
                DrawLine3D(
                    (Vector3){ 0, 0, -20 },
                    (Vector3){ 0, 0, 20 },
                    BLUE
                );

                // escopeta
                DrawModelEx(
                    escopeta,
                    posicionArma,
                    (Vector3){ 1, 0, 0 },
                    -90.0f,
                    (Vector3){ 0.25f, 0.25f, 0.25f },
                    WHITE
                );

                // bala roja
                DrawModelEx(
                    balaR,
                    posicionbalaR,
                    (Vector3){ 0, 1, 0 },
                    0.0f,
                    (Vector3){ 0.25f, 0.25f, 0.25f },
                    WHITE
                );

                // bala azul
                DrawModelEx(
                    balaA,
                    posicionbalaA,
                    (Vector3){ 0, 1, 0 },
                    0.0f,
                    (Vector3){ 0.25f, 0.25f, 0.25f },
                    WHITE
                );

                // mesa
                DrawModelEx(
                    mesa,
                    posicionMesa,
                    (Vector3){ 0, 1, 0 },
                    0.0f,
                    (Vector3){ 0.25f, 0.25f, 0.25f },
                    WHITE
                );

                if (IsKeyDown(KEY_UP))
                {
                    lightPower += 2.0f * delta;
                }

                if (IsKeyDown(KEY_DOWN))
                {
                    printf("lightPower: %f\n", lightPower);
                    lightPower -= 2.0f * delta;
                }

                if (lightPower < 0.0f)
                {
                    lightPower = 0.0f;
                }

                SetShaderValue(
                    spotlight,
                    locLightPower,
                    &lightPower,
                    SHADER_UNIFORM_FLOAT
                );

                // Ubicaciones de las variables
                int locLightPos = GetShaderLocation(spotlight, "lightPos");
                int locLightDir = GetShaderLocation(spotlight, "lightDir");
                int locInner = GetShaderLocation(spotlight, "innerCutoff");
                int locOuter = GetShaderLocation(spotlight, "outerCutoff");

                // Propiedades de la luz
                Vector3 lightPos = { 0.0f, 2.0f, 0.0f };// Posicio de la luz
                Vector3 lightDir = { 0.0f, -1.0f, 0.0f };//pa donde

                float innerCutoff = cosf(30.5f * DEG2RAD);//angulo de apertura
                float outerCutoff = cosf(30.5f * DEG2RAD);//angulo de apertura

                // Enviar información al shader
                SetShaderValue(spotlight, locLightPos, &lightPos, SHADER_UNIFORM_VEC3);
                SetShaderValue(spotlight, locLightDir, &lightDir, SHADER_UNIFORM_VEC3);

                SetShaderValue(spotlight, locInner, &innerCutoff, SHADER_UNIFORM_FLOAT);
                SetShaderValue(spotlight, locOuter, &outerCutoff, SHADER_UNIFORM_FLOAT);
               
                // Escopeta
                for (int i = 0; i < escopeta.materialCount; i++)
                {
                    escopeta.materials[i].shader = spotlight;
                }
                for (int i = 0; i < mesa.materialCount; i++)
                {
                    mesa.materials[i].shader = spotlight;
                }
                for (int i = 0; i < balaR.materialCount; i++)
                {
                    balaR.materials[i].shader = spotlight;
                }
                for (int i = 0; i < balaA.materialCount; i++)
                {
                    balaA.materials[i].shader = spotlight;
                }//asignar shader a todos los modelos

               DrawSphere(lightPos, 0.15f, YELLOW);//luz

            EndMode3D();

            
            DrawFPS(10, 10);

        EndDrawing();
    }
    
    UnloadModel(escopeta);
    CloseWindow();

    return 0;
}
