
#include "raylib.h"
#include "raymath.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

typedef struct
{
    Model modelo;
    Vector3 posicion;
    Vector3 ejeRotacion;
    float rotacion;
    Vector3 escala;
    bool activo;

    BoundingBox caja;
    char* nombre;
} Objeto;

typedef struct ListaObjetos
{
    Objeto obj;
    struct ListaObjetos *sig;
} ListaObjetos;

void append(Objeto obj, ListaObjetos **head)
{
    ListaObjetos *nuevo = malloc(sizeof(ListaObjetos));
    if (nuevo == NULL) {
        return;
    }
    nuevo->obj = obj;
    nuevo->sig = NULL;

    // Si la lista está vacía
    if (*head == NULL) {
        *head = nuevo;
        return;
    }
    // Buscar el último nodo
    ListaObjetos *actual = *head;

    while (actual->sig != NULL) {
        actual = actual->sig;
    }

    actual->sig = nuevo;
}

int NumBalas = 0;
Objeto Balas[8];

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

void DibujarModelos(
    ListaObjetos *lista,
    Objeto seleccionado,
    Shader spotlight,
    int locSeleccion
)
{
    while (lista != NULL)
    {
        Objeto objeto = lista->obj;

        float colorSeleccion[4] = {1.0f, 0.85f, 0.0f, 0.0f};
        if (seleccionado.activo && strcmp(objeto.nombre, seleccionado.nombre) == 0) colorSeleccion[3] = 0.35f;

        SetShaderValue(
            spotlight,
            locSeleccion,
            colorSeleccion,
            SHADER_UNIFORM_VEC4
        );

        DrawModelEx(
            objeto.modelo,
            objeto.posicion,
            objeto.ejeRotacion,
            objeto.rotacion,
            objeto.escala,
            WHITE
        );

        lista = lista->sig;
    }
}

void InstanciarBala() {
    NumBalas = rand() % 6+1; // Generar un número aleatorio entre 1 y 8
    int tipoBala = rand() % 2; // 0 para bala roja, 1 para bala azul
    if (tipoBala == 0) {
            Balas[0].modelo = LoadModel("balaRoja.glb");
            Balas[0].posicion = (Vector3){ 0.3*0, 3.1f, 0.5f };
            Balas[0].ejeRotacion = (Vector3){ 0, 1, 0 };
            Balas[0].rotacion = 0.0f;
            Balas[0].nombre="bala roja";
            Balas[0].escala = (Vector3){ 1.0f, 1.0f, 1.0f };
            Balas[0].caja = TransformarBoundingBox(
                GetModelBoundingBox(Balas[0].modelo),
                Balas[0].posicion,
                Balas[0].ejeRotacion,
                Balas[0].rotacion,
                Balas[0].escala
            );
            Balas[1].modelo = LoadModel("balaAzul.glb");
            Balas[1].posicion = (Vector3){  0.3*1, 3.1f, 0.5f };
            Balas[1].ejeRotacion = (Vector3){ 0, 1, 0 };
            Balas[1].rotacion = 0.0f;
            Balas[1].nombre="bala azul";
            Balas[1].escala = (Vector3){ 1.0f, 1.0f, 1.0f };
            Balas[1].caja = TransformarBoundingBox(
                GetModelBoundingBox(Balas[1].modelo),
                Balas[1].posicion,
                Balas[1].ejeRotacion,
                Balas[1].rotacion,
                Balas[1].escala
            );
        } else {
           Balas[0].modelo = LoadModel("balaAzul.glb");
            Balas[0].posicion = (Vector3){ 0.3*0, 3.1f, 0.5f };
            Balas[0].ejeRotacion = (Vector3){ 0, 1, 0 };
            Balas[0].rotacion = 0.0f;
            Balas[0].nombre="bala azul";
            Balas[0].escala = (Vector3){ 1.0f, 1.0f, 1.0f };
            Balas[0].caja = TransformarBoundingBox(
                GetModelBoundingBox(Balas[0].modelo),
                Balas[0].posicion,
                Balas[0].ejeRotacion,
                Balas[0].rotacion,
                Balas[0].escala
            );
            Balas[1].modelo = LoadModel("balaRoja.glb");
            Balas[1].posicion = (Vector3){  0.3*1, 3.1f, 0.5f };
            Balas[1].ejeRotacion = (Vector3){ 0, 1, 0 };
            Balas[1].rotacion = 0.0f;
            Balas[1].nombre="bala roja";
            Balas[1].escala = (Vector3){ 1.0f, 1.0f, 1.0f };
            Balas[1].caja = TransformarBoundingBox(
                GetModelBoundingBox(Balas[1].modelo),
                Balas[1].posicion,
                Balas[1].ejeRotacion,
                Balas[1].rotacion,
                Balas[1].escala
            );  
        }
    for (int i = 2; i < NumBalas; i++) {
        tipoBala = rand() % 2; // 0 para bala roja, 1 para bala azul
        if (tipoBala == 0) {
            Balas[i].modelo = LoadModel("balaRoja.glb");
            Balas[i].posicion = (Vector3){ 0.3*i, 3.1f, 0.5f };
            Balas[i].ejeRotacion = (Vector3){ 0, 1, 0 };
            Balas[i].rotacion = 0.0f;
            Balas[i].nombre="bala roja";
            Balas[i].escala = (Vector3){ 1.0f, 1.0f, 1.0f };
            Balas[i].caja = TransformarBoundingBox(
                GetModelBoundingBox(Balas[i].modelo),
                Balas[i].posicion,
                Balas[i].ejeRotacion,
                Balas[i].rotacion,
                Balas[i].escala
            );
        } else {
            // Instanciar bala azul
            Balas[i].modelo = LoadModel("balaAzul.glb");
            Balas[i].posicion = (Vector3){  0.3*i, 3.1f, 0.5f };
            Balas[i].ejeRotacion = (Vector3){ 0, 1, 0 };
            Balas[i].rotacion = 0.0f;
            Balas[i].escala = (Vector3){ 1.0f, 1.0f, 1.0f };
            Balas[i].nombre="bala azul";
            Balas[i].caja = TransformarBoundingBox(
                GetModelBoundingBox(Balas[i].modelo),
                Balas[i].posicion,
                Balas[i].ejeRotacion,
                Balas[i].rotacion,
                Balas[i].escala
            );
        }
    }
}

Objeto DetectarColision(Camera3D *camara,ListaObjetos *ListaObj) {
    Ray rayo = {
                .position = camara->position,
                .direction = Vector3Normalize(
                    Vector3Subtract(camara->target, camara->position)
                )
            };
    ListaObjetos *actu =ListaObj;
    float distancia=INFINITY;
    Objeto obj = { 0 };
    while (actu!=NULL)
    {
        BoundingBox caja=actu->obj.caja;
        RayCollision colision = GetRayCollisionBox(rayo,caja);
        if (colision.hit && colision.distance < distancia)
        {
            distancia = colision.distance;
            obj = actu->obj;
        }
        actu = actu->sig;
    
    }
    
    return obj; // Retorna el objeto con el que colisionó
    
}

void inicializarObjetos(ListaObjetos** lista) {  
    //Modelos
    Model escopeta = LoadModel("escopeta.glb");
    Model mesa = LoadModel("mesa.glb");
    Model lupa = LoadModel("lupa.glb");
    Objeto objEscopeta;
    objEscopeta.modelo = escopeta;
    objEscopeta.posicion = (Vector3){ 0.0f, 4.1f, 0.0f };
    objEscopeta.ejeRotacion = (Vector3){ 1, 0, 0 };
    objEscopeta.rotacion = -90.0f;
    objEscopeta.activo = true;
    objEscopeta.nombre="escopeta";
    objEscopeta.escala = (Vector3){ 1, 1, 1 };
    objEscopeta.caja = TransformarBoundingBox(
        GetModelBoundingBox(escopeta),
        objEscopeta.posicion,
        objEscopeta.ejeRotacion,
        objEscopeta.rotacion,
        objEscopeta.escala
    );
    append(objEscopeta,lista);
    
    Objeto objMesa;
    objMesa.modelo = mesa;
    objMesa.posicion = (Vector3){ 0.0f, 0.0f, 0.0f };
    objMesa.ejeRotacion = (Vector3){ 0, 1, 0 },
    objMesa.rotacion = 0.0f,
    objMesa.activo = false;
    objMesa.nombre="mesa";
    objMesa.escala = (Vector3){ 1.0f, 1.0f, 1.0f },
    objMesa.caja = TransformarBoundingBox(
        GetModelBoundingBox(mesa),
        objMesa.posicion,
        objMesa.ejeRotacion,
        objMesa.rotacion,
        objMesa.escala
    );
    append(objMesa,lista);
    Objeto objlupa;
    objlupa.modelo = lupa;
    objlupa.nombre="lupa";
    objlupa.posicion = (Vector3){ 2.0f, 4.1f, 2.0f };
    objlupa.ejeRotacion = (Vector3){ 0, 1, 0 },
    objlupa.rotacion = 0.0f,
    objlupa.activo = true;
    objlupa.escala = (Vector3){ 0.5f, 0.5f, 0.5f },
    
    objlupa.caja = TransformarBoundingBox(
        GetModelBoundingBox(lupa),
        objlupa.posicion,
        objlupa.ejeRotacion,
        objlupa.rotacion,
        objlupa.escala
    );
    append(objlupa,lista);
    return;
}

void AplicarShader(ListaObjetos* lista, Shader spotlight)
{
    while (lista != NULL)
    {
        for (int i = 0; i < lista->obj.modelo.materialCount; i++)
        {
            lista->obj.modelo.materials[i].shader = spotlight;
        }
        lista = lista->sig;
    }
}

void limpiarModelos(ListaObjetos **lista)
{
    while (*lista != NULL)
    {
        ListaObjetos *aux = *lista;
        UnloadModel(aux->obj.modelo);
        *lista = aux->sig;
        free(aux);
    }
}
int main(void)
{
    InitWindow(1280, 720, "buckshot roulete");
    SetTargetFPS(60);
    ListaObjetos *lista = NULL;
    inicializarObjetos(&lista);
    srand((unsigned int)time(NULL));
    

    Vector3 posicionMesa = { 0.0f, 0.0f, 0.0f };
    InstanciarBala();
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
    int locLightPos = GetShaderLocation(spotlight, "lightPos");
    int locLightDir = GetShaderLocation(spotlight, "lightDir");
    int locInner = GetShaderLocation(spotlight, "innerCutoff");
    int locOuter = GetShaderLocation(spotlight, "outerCutoff");
    int locSeleccion = GetShaderLocation(spotlight, "colSeleccion");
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
            // PRIMERA PER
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

// Actualizar potencia de luz
if (IsKeyDown(KEY_UP))
    lightPower += 2.0f * delta;

if (IsKeyDown(KEY_DOWN))
    lightPower -= 2.0f * delta;

if (lightPower < 0.0f)
    lightPower = 0.0f;

// Propiedades de iluminación
Vector3 lightPos = { 0.0f, 6.5f, 0.0f };
Vector3 lightDir = { 0.0f, -1.0f, 0.0f };

float innerCutoff = cosf(40.5f * DEG2RAD);
float outerCutoff = cosf(50.5f * DEG2RAD);

// Enviar datos al shader
SetShaderValue(spotlight, locLightPower, &lightPower, SHADER_UNIFORM_FLOAT);
SetShaderValue(spotlight, locLightPos, &lightPos, SHADER_UNIFORM_VEC3);
SetShaderValue(spotlight, locLightDir, &lightDir, SHADER_UNIFORM_VEC3);
SetShaderValue(spotlight, locInner, &innerCutoff, SHADER_UNIFORM_FLOAT);
SetShaderValue(spotlight, locOuter, &outerCutoff, SHADER_UNIFORM_FLOAT);

// Asignar shader a los modelos
AplicarShader(lista, spotlight);

for (int i = 0; i < NumBalas; i++)
{
    for (int j = 0; j < Balas[i].modelo.materialCount; j++)
    {
        Balas[i].modelo.materials[j].shader = spotlight;
    }
}

// Detectar objeto seleccionado
Objeto seleccionado = DetectarColision(&camara, lista);
if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
{
    if (seleccionado.activo && seleccionado.nombre=="lupa")
    {
        printf("Has seleccionado: %s\n", seleccionado.nombre);
        printf("la bala es%s ",Balas[0].nombre);
    }
}

DibujarModelos(lista, seleccionado, spotlight, locSeleccion);


float sinSeleccion[4] = {1.0f, 0.85f, 0.0f, 0.0f};

SetShaderValue(
    spotlight,
    locSeleccion,
    sinSeleccion,
    SHADER_UNIFORM_VEC4
);
// Dibujar balas
for (int i = 0; i < NumBalas; i++)
{
    DrawBoundingBox(Balas[i].caja, RED);

    DrawModelEx(
        Balas[i].modelo,
        Balas[i].posicion,
        Balas[i].ejeRotacion,
        Balas[i].rotacion,
        Balas[i].escala,
        WHITE
    );
}

DrawSphere(lightPos, 0.15f, YELLOW);

EndMode3D();
            
if (seleccionado.activo)
{
    DrawText(
        TextFormat("Objeto: %s", seleccionado.nombre),
        20, 50,
        25,
        YELLOW
    );
}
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
    for (int i = 0; i < NumBalas; i++)
    {
        UnloadModel(Balas[i].modelo);
    }

    limpiarModelos(&lista);
    
    UnloadShader(spotlight);
    CloseWindow();

    return 0;
}


