
#include "raylib.h"
#include "raymath.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_ENEMIGOS 10

//funcion para transformar la caja de colision de un modelo a como esta dibujado despues de aplicar transformaciones de posicion, rotacion y escala
BoundingBox TransformarBoundingBox(BoundingBox caja,Vector3 posicion,Vector3 ejeRotacion,float angulo,Vector3 escala) {
    Matrix escalaM = MatrixScale(
        escala.x,
        escala.y,
        escala.z
    );

    Matrix rotacionM = MatrixRotate(
        ejeRotacion,
        angulo * DEG2RAD
    );

    Matrix traslacionM = MatrixTranslate(
        posicion.x,
        posicion.y,
        posicion.z
    );

    Matrix transformacion = MatrixMultiply(
        MatrixMultiply(escalaM, rotacionM),
        traslacionM
    );

    // Las 8 esquinas de la caja original
    Vector3 esquinas[8] = {
        {caja.min.x, caja.min.y, caja.min.z},
        {caja.max.x, caja.min.y, caja.min.z},
        {caja.min.x, caja.max.y, caja.min.z},
        {caja.max.x, caja.max.y, caja.min.z},
        {caja.min.x, caja.min.y, caja.max.z},
        {caja.max.x, caja.min.y, caja.max.z},
        {caja.min.x, caja.max.y, caja.max.z},
        {caja.max.x, caja.max.y, caja.max.z}
    };

    BoundingBox nuevaCaja;

    // Transformar la primera esquina
    Vector3 punto = Vector3Transform(esquinas[0], transformacion);

    nuevaCaja.min = punto;
    nuevaCaja.max = punto;

    // Transformar las demás esquinas
    for (int i = 1; i < 8; i++) {
        punto = Vector3Transform(esquinas[i], transformacion);

        nuevaCaja.min.x = fminf(nuevaCaja.min.x, punto.x);
        nuevaCaja.min.y = fminf(nuevaCaja.min.y, punto.y);
        nuevaCaja.min.z = fminf(nuevaCaja.min.z, punto.z);

        nuevaCaja.max.x = fmaxf(nuevaCaja.max.x, punto.x);
        nuevaCaja.max.y = fmaxf(nuevaCaja.max.y, punto.y);
        nuevaCaja.max.z = fmaxf(nuevaCaja.max.z, punto.z);
    }

    return nuevaCaja;
}

/*void seleccionarobj(Model *modelo, Vector3 *posicion, Vector3 *ejeRotacion, float *rotacion, Vector3 *escala) {

}*/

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
    Vector3 posicionArma = { 0.0f, 4.1f, 0.0f };
    Vector3 ejeArma = {1, 0, 0};
    float rotacionArma = -90.0f;
    Vector3 escalaArma = {1, 1, 1};
    
    Vector3 posicionbalaA = { 0.0f, 3.0f, 0.0f };
    Vector3 posicionbalaR = { 0.0f, 4.0f, 0.0f };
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

    //control de la camara en primera persona
    bool fp = false;

    Vector3 posicionFPS = { 0.0f, 5.5f, 4.5f };

    // Variables para controlar la rotación de la cámara en primera persona
    float yawFPS = 180.0f;// Inicialmente mirando hacia el eje Z negativo
    float pitchFPS = 0.0f;// Inicialmente sin inclinación vertical
    float sensibilidadFPS = 0.15f;

    // CONTROL DEL MOUSE
    DisableCursor();

    //cargar shader
    Shader spotlight = LoadShader(
        "spotlight.vs",
        "spotlight.fs"
    );

    int locLightPower = GetShaderLocation(spotlight, "lightPower");
    float lightPower=1.0f;//potencia de la luz, pa luiego modificarlo

    while (!WindowShouldClose())
    {
        float delta = GetFrameTime();

        if (IsKeyPressed(KEY_F))
        {
            fp = !fp;// Cambiar entre cámara en primera persona y orbital

            if (fp)
            {
                // Entrar a primera persona
                DisableCursor();
                yawFPS = yaw;
                pitchFPS = 0.0f;
            }
            else
            {
                EnableCursor();
            }
        }

        //rotar lacamara
        Vector2 mouse = GetMouseDelta();
        
        if (fp)//primera persona
        {

            yawFPS -= mouse.x * sensibilidadFPS;
            pitchFPS -= mouse.y * sensibilidadFPS;

            if (pitchFPS > 85.0f) pitchFPS = 85.0f;
            if (pitchFPS < -85.0f) pitchFPS = -85.0f;
        }
        else//camara orbital, para pruebas
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
            {
                yaw -= mouse.x * 0.3f;
                pitch += mouse.y * 0.3f;
            }

            if (pitch > 85.0f) pitch = 85.0f;
            if (pitch < 5.0f) pitch = 5.0f;
        }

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
        if (fp)
        {
            // PRIMERA PERSONA

            float radYawFPS = yawFPS * DEG2RAD;
            float radPitchFPS = pitchFPS * DEG2RAD;

            // Direccion hacia donde mira la camara
            Vector3 direccionFPS = {
                cosf(radPitchFPS) * sinf(radYawFPS),
                sinf(radPitchFPS),
                cosf(radPitchFPS) * cosf(radYawFPS)
            };

            // Direccion horizontal
            Vector3 frenteFPS = Vector3Normalize(
                (Vector3){ direccionFPS.x, 0.0f, direccionFPS.z }
            );

            // Direccion lateral
            Vector3 derechaFPS = Vector3Normalize(
                Vector3CrossProduct(frenteFPS, (Vector3){ 0, 1, 0 })
            );

            float velocidadFPS = 8.0f * delta;
            
            // Actualizar camara
            camara.position = posicionFPS;

            camara.target = Vector3Add(
                posicionFPS,
                direccionFPS
            );

            Ray rayo = {
                .position = camara.position,
                .direction = Vector3Normalize(
                    Vector3Subtract(camara.target, camara.position)
                )
            };

            BoundingBox caja = TransformarBoundingBox(
                                    GetModelBoundingBox(escopeta),
                                    posicionArma,
                                    ejeArma,
                                    rotacionArma,
                                    escalaArma
                                );//aplicar transformaciones a la caja de colision de la escopeta para que coincida con su posicion y rotacion en el mundo
            //solo para proobar la logica de colision, no la dejare en la version final
            RayCollision colision = GetRayCollisionBox(rayo, caja);

            if (colision.hit) {
                printf("Estas mirando la escopeta\n");
            }
        }
        else
        {
            //camara tercera para pruebas, no la dejare en la version final
            float radYaw = yaw * DEG2RAD;
            float radPitch = pitch * DEG2RAD;

            Vector3 direccion = {
                cosf(radPitch) * sinf(radYaw),
                sinf(radPitch),
                cosf(radPitch) * cosf(radYaw)
            };

            // Direccion horizontal
            Vector3 frente = Vector3Normalize(
                (Vector3){ direccion.x, 0.0f, direccion.z }
            );

            // Direccion lateral
            Vector3 derecha = Vector3Normalize(
                Vector3CrossProduct(frente, (Vector3){ 0, 1, 0 })
            );

            float velocidad = 8.0f * delta;

            // Movimiento WASD
            if (IsKeyDown(KEY_W))
                objetivo = Vector3Add(
                    objetivo,
                    Vector3Scale(frente, velocidad)
                );

            if (IsKeyDown(KEY_S))
                objetivo = Vector3Subtract(
                    objetivo,
                    Vector3Scale(frente, velocidad)
                );

            if (IsKeyDown(KEY_D))
                objetivo = Vector3Add(
                    objetivo,
                    Vector3Scale(derecha, velocidad)
                );

            if (IsKeyDown(KEY_A))
                objetivo = Vector3Subtract(
                    objetivo,
                    Vector3Scale(derecha, velocidad)
                );

            // Movimiento vertical
            if (IsKeyDown(KEY_SPACE))
                objetivo.y += velocidad;

            if (IsKeyDown(KEY_LEFT_SHIFT))
                objetivo.y -= velocidad;

            // Actualizar camara
            camara.target = objetivo;

            camara.position = Vector3Add(
                objetivo,
                Vector3Scale(direccion, distancia)
            );
        }

        //dibujar escena
        BeginDrawing();
            ClearBackground(BLACK);

            BeginMode3D(camara);
            
                BoundingBox caja = TransformarBoundingBox(
                                    GetModelBoundingBox(escopeta),
                                    posicionArma,
                                    ejeArma,
                                    rotacionArma,
                                    escalaArma
                                );
                
                DrawBoundingBox(caja, GREEN);

                // escopeta
                DrawModelEx(
                    escopeta,
                    posicionArma,
                    ejeArma,
                    rotacionArma,
                    escalaArma,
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
                    (Vector3){ 1.0f, 1.0f, 1.0f },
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
                Vector3 lightPos = { 0.0f, 6.5f, 0.0f };// Posicio de la luz
                Vector3 lightDir = { 0.0f, -1.0f, 0.0f };//pa donde

                float innerCutoff = cosf(40.5f * DEG2RAD);//angulo de apertura
                float outerCutoff = cosf(50.5f * DEG2RAD);//angulo de apertura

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
            
            if (fp)//mira
                {
                    int centroX = GetScreenWidth() / 2;
                    int centroY = GetScreenHeight() / 2;

                    // Circulo exterior
                    DrawCircleLines(centroX, centroY, 3, WHITE);

                    // Punto central
                    //DrawCircle(centroX, centroY, 2, RED);
                }
            
            DrawFPS(10, 10);

        EndDrawing();

                
        
    }
    
    UnloadModel(escopeta);
    CloseWindow();

    return 0;
}


