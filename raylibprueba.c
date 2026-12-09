
#include "raylib.h"
#include "raymath.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include "rlgl.h"

#define TOTAL_PUNTOS 76
#define TOTAL_BALAS 8
float velocidadAnimacion = 30.0f;

const float carita[TOTAL_PUNTOS][4] = {
    // x         y          z          w
    // CONTORNO DEL ROSTRO
    { 0.1970f,  0.5403f, -0.04f, 0}, // 0  Frente superior derecha
    { 0.0407f,  0.5419f,  0.00f, 0}, // 1  Centro de la frente
    {-0.1308f,  0.5555f, -0.04f, 0}, // 2  Frente superior izquierda
    {-0.0453f,  1.0000f, -0.12f, 0}, // 3  Cráneo superior
    { 0.1897f,  0.9484f, -0.15f, 0}, // 4  Cráneo superior derecho
    {-0.2415f,  0.9561f, -0.15f, 0}, // 5  Cráneo superior izquierdo
    {-0.4193f,  0.7991f, -0.22f, 0}, // 6  Sien izquierda
    { 0.3750f,  0.8453f, -0.22f, 0}, // 7  Sien derecha
    { 0.5164f,  0.6077f, -0.20f, 0}, // 8  Sien derecha
    {-0.5394f,  0.6100f, -0.20f, 0}, // 9  Sien izquierda
    {-0.5602f,  0.2841f, -0.12f, 0}, // 10 Mejilla izquierda
    { 0.5621f,  0.2748f, -0.12f, 0}, // 11 Mejilla derecha
    {-0.4886f,  0.0531f, -0.16f, 0}, // 12 Mandíbula izquierda
    {-0.4586f, -0.0808f, -0.16f, 0}, // 13 Mandíbula izquierda
    {-0.3988f, -0.2702f, -0.15f, 0}, // 14 Mandíbula inferior izquierda
    {-0.3014f, -0.4598f, -0.10f, 0}, // 15 Ángulo mandibular izquierdo
    {-0.1897f, -0.5692f, -0.08f, 0}, // 16 Cuello izquierdo
    {-0.0845f, -0.6443f, -0.05f, 0}, // 17 Mentón izquierdo
    { 0.0748f, -0.6769f,  0.00f, 0}, // 18 Mentón central
    { 0.2180f, -0.6584f, -0.05f, 0}, // 19 Mentón derecho
    { 0.3358f, -0.5541f, -0.08f, 0}, // 20 Cuello derecho
    { 0.4373f, -0.4555f, -0.12f, 0}, // 21 Ángulo mandibular derecho
    { 0.5209f, -0.3092f, -0.15f, 0}, // 22 Mandíbula derecha
    { 0.5667f, -0.0960f, -0.16f, 0}, // 23 Mandíbula derecha
    { 0.5730f,  0.1340f, -0.12f, 0}, // 24 Mejilla derecha

    // PÓMULOS Y MEJILLAS
    {-0.3314f,  0.6260f, -0.02f, 0}, // 25 Pómulo izquierdo
    { 0.3405f,  0.6444f, -0.02f, 0}, // 26 Pómulo derecho
    { 0.3794f,  0.3794f,  0.02f, 0}, // 27 Pómulo derecho
    {-0.3570f,  0.3512f,  0.02f, 0}, // 28 Pómulo izquierdo

    // CENTRO FACIAL
    { 0.0402f,  0.3810f,  0.06f, 0}, // 29 Puente nasal
    { 0.0540f,  0.2194f,  0.10f, 0}, // 30 Dorso nasal
    {-0.0222f,  0.1501f,  0.08f, 0}, // 31 Lateral nasal izquierdo
    { 0.1256f,  0.1455f,  0.08f, 0}, // 32 Lateral nasal derecho
    {-0.2670f, -0.0993f,  0.00f, 0}, // 33 Mejilla inferior izquierda
    {-0.1353f, -0.2379f,  0.04f, 0}, // 34 Zona superior del labio
    {-0.2578f, -0.2633f,  0.00f, 0}, // 35 Mejilla inferior izquierda
    {-0.1399f, -0.3740f,  0.07f, 3}, // 36 Labio inferior izquierdo
    { 0.0771f, -0.2701f,  0.1f, 3}, // 37 Zona superior del mentón
    { 0.3150f, -0.1847f,  0.00f, 0}, // 38 Mejilla inferior derecha
    { 0.3217f, -0.3740f,  0.07f, 3}, // 39 Labio inferior derecho
    { 0.4443f, -0.2078f, -0.02f, 0}, // 40 Mejilla exterior derecha
    { 0.4166f, -0.0138f,  0.00f, 0}, // 41 Mejilla derecha
    { 0.2226f, -0.0161f,  0.04f, 0}, // 42 Lateral nasal derecho
    {-0.0691f, -0.0416f,  0.08f, 0}, // 43 Base nasal izquierda
    { 0.1118f, -0.4834f,  0.08f, 3}, // 44 Mentón frontal

    // FRENTE
    { 0.0088f,  0.8042f, -0.08f, 0}, // 45 Centro superior de la frente

    // OREJA IZQUIERDA
    {-0.6386f,  0.0531f, -0.30f, 0}, // 46 Oreja superior izquierda
    {-0.5886f, -0.0808f, -0.32f, 0}, // 47 Oreja media izquierda
    {-0.5088f, -0.2402f, -0.30f, 0}, // 48 Oreja inferior izquierda
    {-0.5686f,  0.0931f, -0.30f, 0}, // 49 Interior de oreja izquierda

    // OREJA DERECHA
    { 0.6921f,  0.2748f, -0.30f, 0}, // 50 Oreja media derecha
    { 0.6321f,  0.3548f, -0.30f, 0}, // 51 Oreja superior derecha
    { 0.6767f, -0.0460f, -0.32f, 0}, // 52 Oreja inferior derecha
    { 0.7230f,  0.1340f, -0.30f, 0}, // 53 Interior de oreja derecha

    // LABIOS
    { 0.0571f, -0.3601f,  0.12f, 3}, // 54 Labio superior
    { 0.0718f, -0.3934f,  0.13f, 3}, // 55 Labio inferior

    // OJO IZQUIERDO
    {-0.1300f,  0.1310f,  0.03f, 1}, // 56 Extremo interno
    {-0.3800f,  0.1200f, -0.02f, 1}, // 57 Extremo externo
    {-0.2000f,  0.2000f,  0.04f, 1}, // 58 Párpado superior
    {-0.2000f,  0.0531f,  0.04f, 1}, // 59 Párpado inferior
    {-0.2900f,  0.2000f,  0.04f, 1}, // 60 Zona superior
    {-0.2900f,  0.0531f,  0.04f, 1}, // 61 Zona inferior

    // OJO DERECHO
    { 0.4166f,  0.0700f,  0.03f, 2}, // 62 Extremo externo
    { 0.4900f,  0.1500f, -0.02f, 2}, // 63 Extremo exterior superior
    { 0.2000f,  0.1400f,  0.04f, 2}, // 64 Extremo interno
    { 0.4000f,  0.2000f,  0.04f, 2}, // 65 Párpado superior
    { 0.2900f,  0.2000f,  0.04f, 2}, // 66 Zona superior
    { 0.2900f,  0.0600f,  0.04f, 2}, // 67 Párpado inferior

    // NARIZ
    { 0.0540f,  0.0194f,  0.12f, 0}, // 68 Punta nasal
    { 0.0640f, -0.1594f,  0.22f, 0}, // 69 Punta frontal de la nariz
    { 0.1540f, -0.1094f,  0.16f, 0}, // 70 Ala nasal derecha
    { 0.2040f, -0.1594f,  0.12f, 0}, // 71 Base lateral derecha
    {-0.0040f, -0.1094f,  0.16f, 0}, // 72 Ala nasal izquierda
    {-0.0540f, -0.1594f,  0.12f, 0}, // 73 Base lateral izquierda

    // CURVATURA DE LABIOS
    { 0.1271f, -0.3601f,  0.13f, 3}, // 74 Labio superior derecho
    { 0.1418f, -0.3934f,  0.14f, 3}  // 75 Labio inferior derecho
};
const int triangulos[][3] = {
    {6, 25, 5},
    {9, 25, 6},
    {4, 26, 7},
    {7, 26, 8},
    {0, 27, 26},
    {26, 27, 8},
	{11, 27, 8},
    {25, 28, 2},
    {10, 28, 9},
    {9, 28, 25},
    {1, 29, 0},
    {0, 29, 27},
    {2, 29, 1},

    {31, 32, 30},
    {14, 33, 13},
    {15, 35, 14},
    {14, 35, 33},
    {33, 35, 34},
    {17, 36, 16},
    {16, 36, 15},
    {15, 36, 35},
    {35, 36, 34},

    {21, 39, 20},
    {22, 39, 21},
    {23, 40, 22},
    {22, 40, 39},
    {39, 40, 38},
    {24, 41, 23},
    {23, 41, 40},
    {40, 41, 38},
    {41, 42, 38},

    {18, 44, 17},
    {19, 44, 18},
    {20, 44, 19},

    {1, 45, 2},
    {0, 45, 1},
    {3, 45, 4},
    {5, 45, 3},
    {2, 45, 25},
    {25, 45, 5},
    {4, 45, 26},
    {26, 45, 0},

    {12, 47, 13},
    {13, 48, 14},
    {47, 48, 13},
    {12, 49, 47},
    {47, 49, 46},

    {24, 50, 11},
    {50, 51, 11},

    {23, 52, 24},
    {24, 53, 50},
    {52, 53, 24},

    {36, 54, 34},
    {34, 54, 37},
    {17, 55, 36},
    {44, 55, 17},

    {31, 56, 43},
    {10, 57, 28},
    {28, 58, 2},
    {2, 58, 29},
    {29, 58, 30},
    {30, 58, 31},
    {31, 58, 56},
	{12, 57, 10},
    {43, 59, 33},
    {56, 59, 43},
    {57, 60, 28},
    {28, 60, 58},
    {13, 61, 12},
    {12, 61, 57},
    {33, 61, 13},
    {59, 61, 33},

    {24, 62, 41},
    {11, 63, 24},
    {24, 63, 62},
    {32, 64, 30},
    {42, 64, 32},

    {27, 65, 11},
    {11, 65, 63},
    {29, 66, 27},
    {30, 66, 29},
    {64, 66, 30},
    {27, 66, 65},

    {41, 67, 42},
    {62, 67, 41},
    {42, 67, 64},

    {31, 68, 32},
    {43, 68, 31},
    {32, 68, 42},
    {68, 70, 42},

    {38, 71, 39},
    {37, 71, 69},
    {69, 71, 70},
    {42, 71, 38},
    {70, 71, 42},

    {43, 72, 68},
    {68, 72, 70},
    {70, 72, 69},

    {34, 73, 33},
    {33, 73, 43},
    {37, 73, 34},
    {69, 73, 37},
    {43, 73, 72},
    {72, 73, 69},

    {54, 74, 37},

    {37, 74, 71},
    {71, 74, 39},
    {39, 75, 20},
    {20, 75, 44},
    {44, 75, 55},
};

//Definir el registro pa' los vÃ©rtices (puntos)
typedef struct Vecino
{
	int destino; //Ã­ndice del nodo al que me voy a conectar
	struct Vecino *sig; //Siguiente vecino
}Vecino;

//VÃ©rtice, nodo, punto
typedef struct 
{
	float x, y, z;//eje horizontal y vertical
	float h, v; //de textura horizontal y vertical
    int tipo;
	Vecino *adyacente;
}Punto;

Punto grafo[TOTAL_PUNTOS];

Punto *ojoizq[6];
Punto *ojoder[6];
Punto *boca[8];

Punto bocarep[8];
Punto ojoizqrep[6];
Punto ojoderrep[6];

int total_boca = 8;
int total_ojoder = 6;

Model modeloCara = {0};

void InicializarGrafo(void)
{
    for (int i = 0; i < TOTAL_PUNTOS; i++)
    {
        grafo[i].x = carita[i][0];
        grafo[i].y = carita[i][1];
        grafo[i].z = carita[i][2];
        grafo[i].tipo = (int)carita[i][3];
        grafo[i].adyacente = NULL;
    }
}

void InicializarSegmentos(void)
{
    // OJO IZQUIERDO
    int indicesOjoIzq[6] = {
        56, 57, 58, 59, 60, 61
    };

    // OJO DERECHO
    int indicesOjoDer[6] = {
        64, 62, 65, 67, 66, 63
    };

    // BOCA
    int indicesBoca[8] = {
        36, 37, 39, 44, 54, 55, 74, 75
    };

    for (int i = 0; i < 6; i++)
    {
        ojoizq[i] = &grafo[indicesOjoIzq[i]];
        ojoder[i] = &grafo[indicesOjoDer[i]];

        ojoizqrep[i] = grafo[indicesOjoIzq[i]];
        ojoderrep[i] = grafo[indicesOjoDer[i]];
    }

    for (int i = 0; i < 8; i++)
    {
        boca[i] = &grafo[indicesBoca[i]];
        bocarep[i] = grafo[indicesBoca[i]];
    }
}

void conexion(int origen, int destino)
{
	Vecino *nuevo = (Vecino*)malloc(sizeof(Vecino)); 

    if (nuevo == NULL) return;

	nuevo->destino = destino;
	nuevo->sig = grafo[origen].adyacente;
	grafo[origen].adyacente = nuevo;
}

void ConstruirConexiones(void)
{
    int totalTriangulos = sizeof(triangulos) / sizeof(triangulos[0]);

    for (int i = 0; i < totalTriangulos; i++)
    {
        int a = triangulos[i][0];
        int b = triangulos[i][1];
        int c = triangulos[i][2];

        conexion(a, b);
        conexion(b, a);

        conexion(b, c);
        conexion(c, b);

        conexion(c, a);
        conexion(a, c);
    }
}

void CaraSeria(void)
{
    for (int i = 0; i < total_boca; i++)
    {
        boca[i]->x = bocarep[i].x;
        boca[i]->y = bocarep[i].y;
    }

    for (int i = 0; i < total_ojoder; i++)
    {
        ojoder[i]->x = ojoderrep[i].x;
        ojoder[i]->y = ojoderrep[i].y;

        ojoizq[i]->x = ojoizqrep[i].x;
        ojoizq[i]->y = ojoizqrep[i].y;
    }
}

void CaraTriste(void)
{
    CaraSeria();

    ojoder[0]->y += 0.06f;
    ojoder[5]->y += 0.06f;

    ojoizq[3]->y += 0.06f;
    ojoizq[5]->y += 0.06f;

    boca[0]->x += 0.04f;
    boca[0]->y -= 0.05f;

    boca[1]->y -= 0.05f;

    boca[2]->x -= 0.04f;
    boca[2]->y -= 0.05f;

    boca[3]->y += 0.02f;

    boca[4]->y -= 0.02f;
    boca[5]->y -= 0.02f;
    boca[6]->y -= 0.02f;
    boca[7]->y -= 0.02f;
}

void CaraFeliz(){
	CaraSeria();
	ojoder[1]->x-=.02;//56
	ojoizq[1]->x+=.02;//57

	ojoder[2]->x+=.02;//56
	ojoizq[0]->x-=.02;//57

	boca[0]->x;//36
	boca[0]->y+=0.02;//36
	boca[1]->x;//37
	boca[1]->y-=0.05;//37
	boca[2]->x;//39
	boca[2]->y+=0.02;//39
	boca[3]->x;//44
	boca[3]->y-=0.05;//44
	boca[4]->x;//54
	boca[4]->y+=.02;//54
	boca[5]->x;//55
	boca[5]->y-=.02;//55
	boca[6]->x;//74
	boca[6]->y+=.02;//74
	boca[7]->x;//75
	boca[7]->y-=.02;//75
}

void CaraEnojada(){
	CaraSeria();
	ojoder[0]->x+=.05;
	ojoder[1]->y+=.12;
	ojoder[2]->y-=.03;
	ojoder[3]->y+=.03;

	ojoizq[0]->y-=.05;//56
	ojoizq[1]->y+=.12;//57
	ojoizq[2]->y-=.01;//58
	ojoizq[3]->x-=.03;//59
	ojoizq[4]->y+=.03;//60
	ojoizq[5]->y+=.03;//61
	ojoizq[5]->x-=.09;//61

	boca[0]->x;//36
	boca[0]->y-=0.05;//36
	boca[1]->x;//37
	boca[1]->y-=0.05;//37
	boca[2]->x;//39
	boca[2]->y-=0.05;//39
	boca[3]->x;//44
	boca[3]->y-=0.05;//44
	boca[4]->x;//54
	boca[4]->y+=.02;//54
	boca[5]->x;//55
	boca[5]->y-=.02;//55
	boca[6]->x;//74
	boca[6]->y+=.02;//74
	boca[7]->x;//75
	boca[7]->y-=.02;//75
}

Model CrearModeloCara(void)
{
    int totalTriangulos = sizeof(triangulos) / sizeof(triangulos[0]);

    Mesh mesh = {0};

    // Cada triángulo aporta 3 vértices
    mesh.vertexCount = totalTriangulos * 3;
    mesh.triangleCount = totalTriangulos;

    // Reservar memoria para los vértices y normales
    mesh.vertices = MemAlloc(mesh.vertexCount * 3 * sizeof(float));
    mesh.normals = MemAlloc(mesh.vertexCount * 3 * sizeof(float));

    if (mesh.vertices == NULL || mesh.normals == NULL)
    {
        TraceLog(LOG_ERROR, "No se pudo reservar memoria para el Mesh");
        return (Model){0};
    }

    int indice = 0;

    for (int i = 0; i < totalTriangulos; i++)
    {
        int v0 = triangulos[i][0];
        int v1 = triangulos[i][1];
        int v2 = triangulos[i][2];

        Vector3 a = {grafo[v0].x, grafo[v0].y, grafo[v0].z};
        Vector3 b = {grafo[v1].x, grafo[v1].y, grafo[v1].z};
        Vector3 c = {grafo[v2].x, grafo[v2].y, grafo[v2].z};

        // Calcular normal del triángulo
        Vector3 normal = Vector3Normalize(
            Vector3CrossProduct(
                Vector3Subtract(b, a),
                Vector3Subtract(c, a)
            )
        );

        Vector3 vertices[3] = {a, b, c};

        for (int j = 0; j < 3; j++)
        {
            mesh.vertices[indice * 3 + 0] = vertices[j].x;
            mesh.vertices[indice * 3 + 1] = vertices[j].y;
            mesh.vertices[indice * 3 + 2] = vertices[j].z;

            mesh.normals[indice * 3 + 0] = normal.x;
            mesh.normals[indice * 3 + 1] = normal.y;
            mesh.normals[indice * 3 + 2] = normal.z;

            indice++;
        }
    }

    // Enviar el Mesh a la GPU
    UploadMesh(&mesh, false);

    // Convertir Mesh en Model
    Model modelo = LoadModelFromMesh(mesh);

    // Color base
    modelo.materials[0].maps[MATERIAL_MAP_DIFFUSE].color =
        (Color){240, 240, 240, 255};

    return modelo;
}

typedef struct
{
    Model modelo;

    Vector3 posicionInicial;
    Vector3 posicion;

    float rotacionInicial;
    float rotacion;

    Vector3 ejeRotacion;
    Vector3 escala;

} Pieza;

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
    char* modeloruta;
    Pieza pieza;
} Objeto;

typedef struct
{
    Rectangle caja;
    char *texto;
    bool activo;
    bool presionado;
} Boton;


Objeto seleccionado={0};
Objeto sele={0};
Objeto *ObjActual=NULL;
typedef struct ListaObjetos
{
    Objeto obj;
    struct ListaObjetos *sig;
} ListaObjetos;

typedef struct NodoBala
{
    Objeto bala;
    struct NodoBala *sig;
} Bala;

typedef struct PilaBalas
{
    Bala *head;
    int cantidad;
} PilaBalas;

void InicializarPila(PilaBalas *pila)
{
    pila->head = NULL;
    pila->cantidad = 0;
}

int push(PilaBalas *pila, Objeto bala)
{
    Bala *nuevo = malloc(sizeof(Bala));

    if (nuevo == NULL)
        return 0;

    nuevo->bala = bala;
    nuevo->sig = pila->head;

    pila->head = nuevo;
    pila->cantidad++;

    return 1;
}

Bala* pop(PilaBalas *pila)
{
    if (pila->head == NULL)
        return NULL;

    Bala *aux = pila->head;

    pila->head = aux->sig;
    pila->cantidad--;
    aux->sig = NULL;

    return aux;
}

Bala* ObtenerBala(PilaBalas *pila, int posicion)
{
    if (pila->head == NULL || posicion < 0 || posicion >= pila->cantidad)
        return NULL;

    Bala *actual = pila->head;

    for (int i = 0; i < posicion; i++)
    {
        actual = actual->sig;
    }

    return actual;
}

bool PilaVacia(PilaBalas *pila)
{
    return pila->head == NULL;
}

int CantidadBalas(PilaBalas *pila)
{
    return pila->cantidad;
}

void LiberarPila(PilaBalas *pila)
{
    Bala *actual;

    while ((actual = pop(pila)) != NULL)
    {
        UnloadModel(actual->bala.modelo);
        free(actual);
    }
}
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
float tiempoanimacion = 0.0f;

//animacion escopeta
bool escopetaEnMano = false;
bool agarrandoEscopeta = false;
bool apuntandoescopeta = false;
bool apuntandopropio = false;
bool apuntandocara = false;
bool apuntandopropio1 = false;
bool DisparoEscena= false;

float duracionAgarrar = 1.0f;//duracion de la funcion
float duracionApuntarPropio = 1.0f;
float duracionApuntarcara = 1.0f;
bool animando=false;
Vector3 posicionNormalEscopeta = {-0.4f, 5.2f, 3.8f};
Vector3 posicionActual={-0.4f, 5.2f, 3.8f};

// Posición de la escopeta cuando se apunta hacia uno mismo
Vector3 posicionApuntarPropio = {0.3f, 3.8f, 3.8f};
Vector3 posicionApuntarCara = {0.0f, 5.2f, 3.3f};

// Posición y rotación de la escopeta en la mesa
Vector3 posicionInicialEscopeta = {0.0f, 4.1f, 0.0f};
float rotacionInicialEscopeta = -90.0f;

// Escala de la escopeta en primera persona
Vector3 escalaEscopetaMano = {0.7f, 0.7f, 0.7f};

float SmoothStep(float t)
{
    return t * t * (3.0f - 2.0f * t);
}

void DibujarModelos(ListaObjetos *lista,Objeto seleccionado,Shader spotlight,int locSeleccion
)
{
    float colorSeleccion[4];
    while (lista != NULL)
    {   
        Objeto objeto = lista->obj;
        if (ObjActual && strcmp(objeto.nombre, ObjActual->nombre) == 0)
        {
            lista = lista->sig;
            continue;
        }
        // Color de selección inicialmente desactivado
        float colorSeleccion[4] = {1.0f, 0.85f, 0.0f, 0.0f};

        // Activar iluminación únicamente para el objeto seleccionado
        if (seleccionado.activo &&
            strcmp(objeto.nombre, seleccionado.nombre) == 0)
        {
            colorSeleccion[3] = 0.35f;
        }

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

Boton inicializarBoton(float x, float y, float ancho, float alto, char *texto)
{
    Boton boton = {0};

    boton.caja = (Rectangle){ x, y, ancho, alto };
    boton.texto = texto;
    boton.activo = true;
    boton.presionado = false;

    return boton;
}

bool ActualizarBoton(Boton *boton)
{
    if (!boton->activo)
        return false;

    Vector2 mouse = GetMousePosition();

    bool encima = CheckCollisionPointRec(mouse, boton->caja);

    boton->presionado = encima && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    Color color = DARKGRAY;

    if (encima)
        color = GRAY;

    if (boton->presionado)
        color = LIGHTGRAY;

    DrawRectangleRec(boton->caja, color);
    DrawRectangleLinesEx(boton->caja, 2, WHITE);

    int anchoTexto = MeasureText(boton->texto, 20);

    DrawText(
        boton->texto,
        boton->caja.x + (boton->caja.width - anchoTexto) / 2,
        boton->caja.y + (boton->caja.height - 20) / 2,
        20,
        WHITE
    );

    return boton->presionado;
}


float rot_x = 0.0f;
float rot_y = 0.0f;
float rot_z = 0.0f;

float scale = 1.0f;


void DibujarCara(void)
{
    rlPushMatrix();

        rlTranslatef(0.0f, 5.5f, 0.0f);

        rlRotatef(rot_x, 1.0f, 0.0f, 0.0f);
        rlRotatef(rot_y, 0.0f, 1.0f, 0.0f);
        rlRotatef(rot_z, 0.0f, 0.0f, 1.0f);

        rlScalef(scale, scale, scale);

        DrawModel(
            modeloCara,
            (Vector3){0, 0, 0},
            1.0f,
            WHITE
        );

    rlPopMatrix();
}

//void dibujarBotones (
void InstanciarBala(PilaBalas *pila) {
    int NumBalas = 1 + rand() % TOTAL_BALAS;; // Generar un número aleatorio entre 1 y 8
    int tipoBala = rand() % 2; // 0 para bala roja, 1 para bala azul
    if (tipoBala == 0) {
            Objeto Balaobj;
            Balaobj.modelo = LoadModel("balaRoja.glb");
            Balaobj.posicion = (Vector3){ 0.3*0, 3.1f, 0.5f };
            Balaobj.ejeRotacion = (Vector3){ 0, 1, 0 };
            Balaobj.rotacion = 0.0f;
            Balaobj.nombre="bala roja";
            Balaobj.escala = (Vector3){ 1.0f, 1.0f, 1.0f };
            Balaobj.caja = TransformarBoundingBox(GetModelBoundingBox(Balaobj.modelo), Balaobj.posicion,Balaobj.ejeRotacion,Balaobj.rotacion,Balaobj.escala);
            push(pila,Balaobj);
            Objeto Balaobj1;
            Balaobj1.modelo = LoadModel("balaAzul.glb");
            Balaobj1.posicion = (Vector3){  0.3*1, 3.1f, 0.5f };
            Balaobj1.ejeRotacion = (Vector3){ 0, 1, 0 };
            Balaobj1.rotacion = 0.0f;
            Balaobj1.nombre="bala azul";
            Balaobj1.escala = (Vector3){ 1.0f, 1.0f, 1.0f };
            Balaobj1.caja = TransformarBoundingBox(
                GetModelBoundingBox(Balaobj1.modelo),
                Balaobj1.posicion,
                Balaobj1.ejeRotacion,
                Balaobj1.rotacion,
                Balaobj1.escala
            );
            push(pila,Balaobj1);
        } else {
            Objeto Balaobj;
            Balaobj.modelo = LoadModel("balaAzul.glb");
            Balaobj.posicion = (Vector3){ 0.3*0, 3.1f, 0.5f };
            Balaobj.ejeRotacion = (Vector3){ 0, 1, 0 };
            Balaobj.rotacion = 0.0f;
            Balaobj.nombre="bala azul";
            Balaobj.escala = (Vector3){ 1.0f, 1.0f, 1.0f };
            Balaobj.caja = TransformarBoundingBox(
                GetModelBoundingBox(Balaobj.modelo),
                Balaobj.posicion,
                Balaobj.ejeRotacion,
                Balaobj.rotacion,
                Balaobj.escala
            );
            push(pila,Balaobj);
            Objeto Balaobj1;
            Balaobj1.modelo = LoadModel("balaRoja.glb");
            Balaobj1.posicion = (Vector3){  0.3*1, 3.1f, 0.5f };
            Balaobj1.ejeRotacion = (Vector3){ 0, 1, 0 };
            Balaobj1.rotacion = 0.0f;
            Balaobj1.nombre="bala roja";
            Balaobj1.escala = (Vector3){ 1.0f, 1.0f, 1.0f };
            Balaobj1.caja = TransformarBoundingBox(
                GetModelBoundingBox(Balaobj1.modelo),
                Balaobj1.posicion,
                Balaobj1.ejeRotacion,
                Balaobj1.rotacion,
                Balaobj1.escala
            );  
            push(pila,Balaobj1);

        }
    for (int i = 2; i < NumBalas; i++) {
        tipoBala = rand() % 2; // 0 para bala roja, 1 para bala azul
        if (tipoBala == 0) {
            Objeto Balaobj;
            Balaobj.modelo = LoadModel("balaRoja.glb");
            Balaobj.posicion = (Vector3){ 0.3*i, 3.1f, 0.5f };
            Balaobj.ejeRotacion = (Vector3){ 0, 1, 0 };
            Balaobj.rotacion = 0.0f;
            Balaobj.nombre="bala roja";
            Balaobj.escala = (Vector3){ 1.0f, 1.0f, 1.0f };
            Balaobj.caja = TransformarBoundingBox(
                GetModelBoundingBox(Balaobj.modelo),
                Balaobj.posicion,
                Balaobj.ejeRotacion,
                Balaobj.rotacion,
                Balaobj.escala
            );
            push(pila,Balaobj);
        } else {
            // Instanciar bala azul
            Objeto Balaobj;
            Balaobj.modelo = LoadModel("balaAzul.glb");
            Balaobj.posicion = (Vector3){  0.3*i, 3.1f, 0.5f };
            Balaobj.ejeRotacion = (Vector3){ 0, 1, 0 };
            Balaobj.rotacion = 0.0f;
            Balaobj.escala = (Vector3){ 1.0f, 1.0f, 1.0f };
            Balaobj.nombre="bala azul";
            Balaobj.caja = TransformarBoundingBox(
                GetModelBoundingBox(Balaobj.modelo),
                Balaobj.posicion,
                Balaobj.ejeRotacion,
                Balaobj.rotacion,
                Balaobj.escala
            );
            push(pila,Balaobj);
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
    Model boton = LoadModel("boton.glb");
    Model botonbase = LoadModel("botonbase.glb");
    Objeto objEscopeta;
    objEscopeta.modelo = escopeta;
    objEscopeta.posicion = (Vector3){ 0.0f, 4.1f, 0.0f };
    objEscopeta.ejeRotacion = (Vector3){ 1, 0, 0 };
    objEscopeta.rotacion = -90.0f;
    objEscopeta.activo = true;
    objEscopeta.nombre="escopeta";
    objEscopeta.modeloruta="escopeta.glb";
    objEscopeta.escala = (Vector3){ 1, 1, 1 };
    objEscopeta.caja = TransformarBoundingBox(
        GetModelBoundingBox(escopeta),
        objEscopeta.posicion,
        objEscopeta.ejeRotacion,
        objEscopeta.rotacion,
        objEscopeta.escala
    );
    Pieza corredera;
    corredera.modelo = LoadModel("Corredera.glb");
    objEscopeta.pieza=corredera;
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
    Pieza pbotonbase;
    pbotonbase.modelo=botonbase;
    Objeto objboton;
    objboton.modelo = boton;
    objboton.posicion = (Vector3){ 0.0f, 4.1f, 3.0f };
    objboton.ejeRotacion = (Vector3){ 1, 0, 0 };
    objboton.rotacion = 360.0f;
    objboton.activo = true;
    objboton.nombre="botondisparo";
    objboton.modeloruta="boton.glb";
    objboton.escala = (Vector3){ .4f, .4f, .4f };
    objboton.caja = TransformarBoundingBox(
        GetModelBoundingBox(botonbase),
        objboton.posicion,
        objboton.ejeRotacion,
        objboton.rotacion,
        objboton.escala
    );
    objboton.pieza=pbotonbase;

    append(objboton,lista);
    BoundingBox cajacara;
    cajacara.max= (Vector3){ 1.0f, 6.5f,  1.0f};
    cajacara.min= (Vector3){-1.0f, 4.5f, -1.0f};

    Objeto cara;
    cara.nombre="cara";
    modeloCara = CrearModeloCara();
    cara.caja=cajacara;
    cara.activo=true;
    cara.modelo=modeloCara;
    append(cara,lista);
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
void AgarrarEscopeta(Objeto obj){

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
float yawFPS = 180.0f;// Inicialmente mirando hacia el eje Z negativo
float pitchFPS = 0.0f;// Inicialmente sin inclinación vertical
float sensibilidadFPS = 0.15f;
float velocidadRegreso = 1.0f;
float limiteVertical = 50.0f;
Vector3 posicionFPS = { 0.0f, 5.5f, 4.5f };

void MouseControl(Camera3D *camara,float delta, Vector2 mouse){
     if (!ObjActual)
        {
            // Movimiento normal de cámara
            yawFPS -= mouse.x * sensibilidadFPS;
            pitchFPS -= mouse.y * sensibilidadFPS;

            if (pitchFPS > 40.0f)
                pitchFPS = 40.0f;

            if (pitchFPS < -55.0f)
                pitchFPS = -55.0f;
        }
        else
        {
            // Con la escopeta no permitimos rotación horizontal
            // Solamente movimiento vertical
            pitchFPS -= mouse.y * sensibilidadFPS;

            if (pitchFPS > limiteVertical)
                pitchFPS = limiteVertical;

            if (pitchFPS < -limiteVertical)
                pitchFPS = -limiteVertical;

            // Regresar suavemente la cámara hacia el frente
            pitchFPS = Lerp(
                pitchFPS,
                -10.0f,
                velocidadRegreso * delta
            );
            yawFPS = Lerp(
                yawFPS,
                180.0f,
                velocidadRegreso * delta
            );
        }
        float radYawFPS = yawFPS * DEG2RAD;
        float radPitchFPS = pitchFPS * DEG2RAD;
        
        Vector3 direccionFPS = {
            cosf(radPitchFPS) * sinf(radYawFPS),
            sinf(radPitchFPS),
            cosf(radPitchFPS) * cosf(radYawFPS)
        };

        camara->position = posicionFPS;
        camara->target = Vector3Add(
            posicionFPS,
            direccionFPS
        );

}

int main(void)
{
    float timer = 0.0f;

    InitAudioDevice();
    Sound disparo = LoadSound("disparo.wav");
    InitWindow(1280, 720, "buckshot roulete");
    SetTargetFPS(60);
    InicializarGrafo();
    ConstruirConexiones();
    InicializarSegmentos();
    CaraSeria();

    ListaObjetos *lista = NULL;
    inicializarObjetos(&lista);
    srand((unsigned int)time(NULL));
    
    PilaBalas pila;
    InicializarPila(&pila);
    InstanciarBala(&pila);

    Vector3 objetivo = { 0.0f, 0.0f, 0.0f };
    Camera3D camara = { 0 };

    camara.target = objetivo;
    camara.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camara.fovy = 60.0f;
    camara.projection = CAMERA_PERSPECTIVE;

    

    // Variables para controlar la rotación de la cámara en primera persona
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
    Boton botonDisparar = inicializarBoton(
    550, 600,
    140, 60,
    "DISPARAR"
    );
    while (!WindowShouldClose())
    {
        float delta = GetFrameTime();

        Vector2 mouse = GetMouseDelta();
        MouseControl(&camara,delta,mouse);
       
        //dibujar escena
        BeginDrawing();
            ClearBackground(BLACK);

    BeginMode3D(camara);
    DibujarCara();   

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

    int i = 0;

    while (i < pila.cantidad)
    {
        Bala *bala = ObtenerBala(&pila, i);

        if (bala != NULL)
        {
            for (int j = 0; j < bala->bala.modelo.materialCount; j++)
            {
                 bala->bala.modelo.materials[j].shader = spotlight;
            }
        }

        i++;
    }
    // Detectar objeto seleccionado
    
    sele= DetectarColision(&camara, lista);
    if (!ObjActual)
    {
        seleccionado = sele;
    }
    else
    {
        // Con un objeto en la mano, solo permitimos iluminar el botón
        if (sele.activo &&
            strcmp(sele.nombre, "botondisparo") == 0)
        {
            seleccionado = sele;
        }
        else
        {
            seleccionado = (Objeto){0};
        }
    }
    
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (ObjActual == NULL)
        {
            if (seleccionado.activo && seleccionado.nombre != NULL && strcmp(seleccionado.nombre, "escopeta") == 0 && !animando && !escopetaEnMano)
            {
                ObjActual = malloc(sizeof(Objeto));

                if (ObjActual != NULL)
                {
                    *ObjActual = seleccionado;

                    escopetaEnMano = true;
                    agarrandoEscopeta = true;
                    animando = true;
                    tiempoanimacion = 0.0f;
                }
            }
        }

        if (sele.activo && sele.nombre != NULL && strcmp(sele.nombre, "botondisparo") == 0 && escopetaEnMano && !agarrandoEscopeta)
        {
            apuntandopropio = true;
            animando = true;
            tiempoanimacion = 0.0f;
        }
        if (sele.activo && sele.nombre != NULL && strcmp(sele.nombre, "cara") == 0 && escopetaEnMano && !agarrandoEscopeta)
        {
            agarrandoEscopeta = false;
            apuntandocara = true;
            animando = true;
            tiempoanimacion = 0.0f;
        }
    }
printf("Agarrando: %d | Cara: %d | Propio: %d\n",
    agarrandoEscopeta,
    apuntandocara,
    apuntandopropio
);

// ANIMACIÓN DE RECOGER ESCOPETA
if (agarrandoEscopeta)
{
    tiempoanimacion += delta;

    float t = tiempoanimacion / duracionAgarrar;

    if (t > 1.0f)
        t = 1.0f;

    t = SmoothStep(t);

    ObjActual->rotacion = Lerp(0.0f, 90.0f, t);

    posicionActual = Vector3Lerp(
        posicionInicialEscopeta,
        posicionNormalEscopeta,
        t
    );

    if (tiempoanimacion >= duracionAgarrar)
    {
        animando=false;
        tiempoanimacion = duracionAgarrar;
        agarrandoEscopeta = false;
        seleccionado.rotacion = 90.0f;
    }
}

else if (apuntandocara)
{
    escopetaEnMano=false;
    tiempoanimacion += delta;

    float t = tiempoanimacion / duracionApuntarcara;

    if (t > 1.0f)
        t = 1.0f;

    t = SmoothStep(t);

    posicionActual = Vector3Lerp(
        posicionNormalEscopeta,
        posicionApuntarCara,
        t
    );

    ObjActual->rotacion = Lerp(90.0f, 90.0f, t);

    if (tiempoanimacion >= duracionApuntarcara)
    {
        animando=false;
        tiempoanimacion = duracionApuntarcara;
        apuntandocara = false;
    }


}

// ANIMACIÓN DE APUNTARSE A SÍ MISMO
else if (apuntandopropio)
{
    escopetaEnMano=false;
    tiempoanimacion+= delta;

    float t = tiempoanimacion / duracionApuntarPropio;

    if (t > 1.0f)
        t = 1.0f;

    t = SmoothStep(t);

    posicionActual = Vector3Lerp(
        posicionNormalEscopeta,
        posicionApuntarPropio,
        t
    );

    ObjActual->rotacion = Lerp(
        90.0f,
        190.0f,
        t
    );

    if (tiempoanimacion > duracionApuntarPropio)
    {   
        animando=false;
        DisparoEscena=true;
        escopetaEnMano  = false;
        apuntandopropio = false;
        tiempoanimacion = duracionApuntarPropio;
    }
  
}

DibujarModelos(lista, seleccionado, spotlight, locSeleccion);

if (escopetaEnMano)
{   
    DrawModelEx(
        ObjActual->modelo,
        posicionActual, 
        (Vector3){0, 1, 0},
       ObjActual->rotacion,
        escalaEscopetaMano,
        WHITE
    );
}

if (apuntandopropio)
{
    DrawModelEx(
        ObjActual->modelo,
        posicionActual,
        (Vector3){1, 1, 0},
       ObjActual->rotacion,
        escalaEscopetaMano,
        WHITE
    );
}
if (apuntandocara)
{
    DrawModelEx(
        ObjActual->modelo,
        posicionActual,
        (Vector3){0, 1, 0},
        ObjActual->rotacion,
        escalaEscopetaMano,
        WHITE
    );
}


if (DisparoEscena)
{
    timer += GetFrameTime();
    DrawModelEx(
        ObjActual->modelo,
        posicionActual,
        (Vector3){1, 1, 0},
        ObjActual->rotacion,
        escalaEscopetaMano,
        WHITE
    );
    if (timer >= 1.0f)
    {
        Bala *bala = pop(&pila);

        if (bala != NULL)
        {
            if (strcmp(bala->bala.nombre, "bala roja") == 0)
            {
                PlaySound(disparo);
            }
            else
            {
                printf("tas bn");
            }

            UnloadModel(bala->bala.modelo);
            free(bala);

            
            timer = 0.0f;
        }
        DisparoEscena = false;
        ObjActual=NULL;
    }
    
}


    float sinSeleccion[4] = {1.0f, 0.85f, 0.0f, 0.0f};

    SetShaderValue(
        spotlight,
        locSeleccion,
        sinSeleccion,
        SHADER_UNIFORM_VEC4
    );
    // Dibujar balas
    i=0;
    while (i < pila.cantidad)
    {
        Bala *bala = ObtenerBala(&pila, i);

        if (bala != NULL)
        {
            DrawBoundingBox(bala->bala.caja, RED);

            DrawModelEx(
                bala->bala.modelo,
                bala->bala.posicion,
                bala->bala.ejeRotacion,
                bala->bala.rotacion,
                bala->bala.escala,
                WHITE
            );
        }

        i++;
    }

    DrawSphere(lightPos, 0.15f, YELLOW);
    
    EndMode3D();
    if (ActualizarBoton(&botonDisparar))
    {
        printf("BOTON PRESIONADO\n");
    }            
    if (seleccionado.activo)
    {
        DrawText(
         
            TextFormat("Objeto: %s", seleccionado.nombre),
            20, 50,
            25,
            YELLOW
        );
    }
    
        
    int centroX = GetScreenWidth() / 2;
    int centroY = GetScreenHeight() / 2;

    // Circulo exterior
    DrawCircleLines(centroX, centroY, 3, WHITE);


    DrawFPS(10, 10);

    EndDrawing();
    }
                
        
    
    int i = 0;

    while (i < pila.cantidad)
    {
        Bala *bala = ObtenerBala(&pila, i);

        if (bala != NULL)
        {
            UnloadModel(bala->bala.modelo);
        }

        i++;
    }

    limpiarModelos(&lista);
    
    UnloadShader(spotlight);
    CloseWindow();

    return 0;

}

