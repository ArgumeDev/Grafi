
#include "raylib.h"
#include "raymath.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include "rlgl.h"

#define TOTAL_PUNTOS 108
#define TOTAL_BALAS 8
#define MAX_VIDA 3

float velocidadAnimacion = 30.0f;


typedef enum {
    jugador,
    pc,
    terminado
} EstadoTurno;

EstadoTurno turnoActual = jugador;

void CambiarTurno(void)
{
    if (turnoActual == jugador)
        turnoActual = pc;
    else if (turnoActual == pc)
        turnoActual = jugador;
}

bool jugadorDisparoPropio = false;
bool disparoProcesado = false;
//Todo lo de la IA, me apoye usando IA principalmente
typedef enum {
    IA_ESPERANDO,
    IA_RECOGIENDO,
    IA_DECIDIENDO,
    IA_APUNTANDO,
    IA_DISPARANDO
} EstadoIA;

EstadoIA estadoIA = IA_ESPERANDO;

Model modeloEscopetaIA = {0};

Vector3 posicionNormalIA;
Vector3 posicionActualIA;
Vector3 posicionApuntarJugadorIA;
Vector3 posicionApuntarPropioIA;

float rotacionIA = 90.0f;
float tiempoIA = 0.0f;

bool iaDisparoPropio = false;
bool iaDisparoProcesado = false;

float centroMesaZ = 0.0f;


const float carita[TOTAL_PUNTOS][4] = {
    // x         y          z          w (0: piel, 1: ojo izq, 2: ojo der, 3: boca, 4: cejas)
    // ================= CONTORNO DEL ROSTRO (0 - 24) =================
    { 0.1970f,  0.5403f, -0.04f, 0}, // 0  Frente superior derecha
    { 0.0407f,  0.5419f,  0.00f, 0}, // 1  Centro de la frente
    {-0.1308f,  0.5555f, -0.04f, 0}, // 2  Frente superior izquierda
    {-0.0453f,  1.0000f, -0.12f, 0}, // 3  Cráneo superior
    { 0.1897f,  0.9484f, -0.15f, 0}, // 4  Cráneo superior derecho
    {-0.2415f,  0.9561f, -0.15f, 0}, // 5  Cráneo superior izquierdo
    {-0.4193f,  0.7991f, -0.22f, 0}, // 6  Sien izquierda superior
    { 0.3750f,  0.8453f, -0.22f, 0}, // 7  Sien derecha superior
    { 0.5164f,  0.6077f, -0.20f, 0}, // 8  Sien derecha
    {-0.5394f,  0.6100f, -0.20f, 0}, // 9  Sien izquierda
    {-0.5602f,  0.2841f, -0.12f, 0}, // 10 Mejilla izquierda
    { 0.5621f,  0.2748f, -0.12f, 0}, // 11 Mejilla derecha
    {-0.4886f,  0.0531f, -0.16f, 0}, // 12 Mandíbula izquierda alta
    {-0.4586f, -0.0808f, -0.16f, 0}, // 13 Mandíbula izquierda media
    {-0.3988f, -0.2702f, -0.15f, 0}, // 14 Mandíbula inferior izquierda
    {-0.3014f, -0.4598f, -0.10f, 0}, // 15 Ángulo mandibular izquierdo
    {-0.1897f, -0.5692f, -0.08f, 0}, // 16 Cuello/Submentón izquierdo
    {-0.0845f, -0.6443f, -0.05f, 0}, // 17 Mentón izquierdo
    { 0.0748f, -0.6769f,  0.00f, 0}, // 18 Mentón central
    { 0.2180f, -0.6584f, -0.05f, 0}, // 19 Mentón derecho
    { 0.3358f, -0.5541f, -0.08f, 0}, // 20 Cuello/Submentón derecho
    { 0.4373f, -0.4555f, -0.12f, 0}, // 21 Ángulo mandibular derecho
    { 0.5209f, -0.3092f, -0.15f, 0}, // 22 Mandíbula derecha inferior
    { 0.5667f, -0.0960f, -0.16f, 0}, // 23 Mandíbula derecha media
    { 0.5730f,  0.1340f, -0.12f, 0}, // 24 Mejilla derecha baja

    // ================= PÓMULOS Y MEJILLAS (25 - 28) =================
    {-0.3314f,  0.6260f, -0.02f, 0}, // 25 Pómulo superior izquierdo
    { 0.3405f,  0.6444f, -0.02f, 0}, // 26 Pómulo superior derecho
    { 0.3794f,  0.3794f,  0.02f, 0}, // 27 Pómulo derecho
    {-0.3570f,  0.3512f,  0.02f, 0}, // 28 Pómulo izquierdo

    // ================= CENTRO FACIAL (29 - 44) =================
    { 0.0402f,  0.3810f,  0.06f, 0}, // 29 Puente nasal
    { 0.0540f,  0.2194f,  0.10f, 0}, // 30 Dorso nasal
    {-0.0222f,  0.1501f,  0.08f, 0}, // 31 Lateral nasal izquierdo
    { 0.1256f,  0.1455f,  0.08f, 0}, // 32 Lateral nasal derecho
    {-0.2670f, -0.0993f,  0.00f, 0}, // 33 Mejilla inferior izquierda
    {-0.1353f, -0.2379f,  0.04f, 0}, // 34 Surco nasolabial izquierdo
    {-0.2578f, -0.2633f,  0.00f, 0}, // 35 Mejilla baja izquierda
    {-0.1399f, -0.3740f,  0.07f, 3}, // 36 Comisura/Labio izquierdo
    { 0.0771f, -0.2701f,  0.10f, 3}, // 37 Filtrum (arriba del labio superior)
    { 0.3150f, -0.1847f,  0.00f, 0}, // 38 Mejilla inferior derecha
    { 0.3217f, -0.3740f,  0.07f, 3}, // 39 Comisura/Labio derecho
    { 0.4443f, -0.2078f, -0.02f, 0}, // 40 Mejilla exterior derecha
    { 0.4166f, -0.0138f,  0.00f, 0}, // 41 Mejilla derecha
    { 0.2226f, -0.0161f,  0.04f, 0}, // 42 Lateral nasal derecho bajo
    {-0.0691f, -0.0416f,  0.08f, 0}, // 43 Base nasal izquierda
    { 0.1118f, -0.4834f,  0.08f, 3}, // 44 Mentón frontal

    // ================= FRENTE (45) =================
    { 0.0088f,  0.8042f, -0.08f, 0}, // 45 Centro superior de la frente

    // ================= OREJA IZQUIERDA (46 - 49) =================
    {-0.6386f,  0.0531f, -0.30f, 0}, // 46 Oreja superior izquierda
    {-0.5886f, -0.0808f, -0.32f, 0}, // 47 Oreja media izquierda
    {-0.5088f, -0.2402f, -0.30f, 0}, // 48 Oreja inferior izquierda
    {-0.5686f,  0.0931f, -0.30f, 0}, // 49 Interior de oreja izquierda

    // ================= OREJA DERECHA (50 - 53) =================
    { 0.6921f,  0.2748f, -0.30f, 0}, // 50 Oreja media derecha
    { 0.6321f,  0.3548f, -0.30f, 0}, // 51 Oreja superior derecha
    { 0.6767f, -0.0460f, -0.32f, 0}, // 52 Oreja inferior derecha
    { 0.7230f,  0.1340f, -0.30f, 0}, // 53 Interior de oreja derecha

    // ================= LABIOS CENTRALES (54 - 55) =================
    { 0.0571f, -0.3601f,  0.12f, 3}, // 54 Labio superior
    { 0.0718f, -0.3934f,  0.13f, 3}, // 55 Labio inferior

    // ================= OJO IZQUIERDO - CUENCA (56 - 61) =================
    {-0.1300f,  0.1310f,  0.03f, 1}, // 56 Extremo interno
    {-0.3800f,  0.1200f, -0.02f, 1}, // 57 Extremo externo
    {-0.2000f,  0.1950f,  0.04f, 1}, // 58 Párpado superior interno
    {-0.2000f,  0.0600f,  0.04f, 1}, // 59 Párpado inferior interno
    {-0.2900f,  0.1950f,  0.04f, 1}, // 60 Párpado superior externo
    {-0.2900f,  0.0600f,  0.04f, 1}, // 61 Párpado inferior externo

    // ================= OJO DERECHO - CUENCA (62 - 67) =================
    { 0.4166f,  0.0700f,  0.03f, 2}, // 62 Extremo externo
    { 0.4900f,  0.1500f, -0.02f, 2}, // 63 Extremo exterior superior
    { 0.2000f,  0.1400f,  0.04f, 2}, // 64 Extremo interno
    { 0.4000f,  0.1950f,  0.04f, 2}, // 65 Párpado superior externo
    { 0.2900f,  0.1950f,  0.04f, 2}, // 66 Párpado superior interno
    { 0.2900f,  0.0650f,  0.04f, 2}, // 67 Párpado inferior

    // ================= NARIZ DETALLADA (68 - 73) =================
    { 0.0540f,  0.0194f,  0.12f, 0}, // 68 Punta nasal alta
    { 0.0640f, -0.1594f,  0.22f, 0}, // 69 Punta frontal de la nariz
    { 0.1540f, -0.1094f,  0.16f, 0}, // 70 Ala nasal derecha
    { 0.2040f, -0.1594f,  0.12f, 0}, // 71 Base lateral derecha
    {-0.0040f, -0.1094f,  0.16f, 0}, // 72 Ala nasal izquierda
    {-0.0540f, -0.1594f,  0.12f, 0}, // 73 Base lateral izquierda

    // ================= CURVATURA DE LABIOS (74 - 75) =================
    { 0.1271f, -0.3601f,  0.13f, 3}, // 74 Labio superior derecho
    { 0.1418f, -0.3934f,  0.14f, 3}, // 75 Labio inferior derecho

    // ================= DETALLES FACIALES Y EXPRESIÓN (76 - 87) =================
    // Ceja Izquierda
    {-0.1100f,  0.2750f,  0.06f, 4}, // 76 Ceja izq interna
    {-0.2450f,  0.3050f,  0.05f, 4}, // 77 Ceja izq arco medio
    {-0.3900f,  0.2550f,  0.01f, 4}, // 78 Ceja izq cola externa
    // Ceja Derecha
    { 0.1850f,  0.2750f,  0.06f, 4}, // 79 Ceja der interna
    { 0.3200f,  0.3050f,  0.05f, 4}, // 80 Ceja der arco medio
    { 0.4600f,  0.2550f,  0.01f, 4}, // 81 Ceja der cola externa
    // Fondo de las cuencas oculares (hundidos en Z para alojar los globos oculares 3D)
    {-0.2450f,  0.1300f, -0.03f, 1}, // 82 Fondo cuenca izquierda
    { 0.3400f,  0.1350f, -0.03f, 2}, // 83 Fondo cuenca derecha
    // Detalle labial extra
    {-0.0250f, -0.3601f,  0.12f, 3}, // 84 Labio superior izquierdo
    {-0.0150f, -0.3934f,  0.13f, 3}, // 85 Labio inferior izquierdo
    {-0.1950f, -0.3780f,  0.05f, 3}, // 86 Comisura extrema izquierda
    { 0.2550f, -0.3780f,  0.05f, 3}, // 87 Comisura extrema derecha

    // ================= CRÁNEO POSTERIOR Y CIERRE DE CABEZA (88 - 107) =================
    { 0.0000f,  1.0200f, -0.45f, 0}, // 88 Coronilla superior central
    {-0.3200f,  0.9000f, -0.48f, 0}, // 89 Parietal superior izquierdo
    { 0.3200f,  0.9000f, -0.48f, 0}, // 90 Parietal superior derecho
    {-0.5200f,  0.6200f, -0.52f, 0}, // 91 Parietal medio izquierdo
    { 0.5200f,  0.6200f, -0.52f, 0}, // 92 Parietal medio derecho

    { 0.0000f,  0.7200f, -0.75f, 0}, // 93 Occipital superior central
    {-0.3800f,  0.4200f, -0.72f, 0}, // 94 Occipital medio izquierdo
    { 0.3800f,  0.4200f, -0.72f, 0}, // 95 Occipital medio derecho
    { 0.0000f,  0.3000f, -0.78f, 0}, // 96 Protuberancia occipital

    {-0.5500f,  0.2200f, -0.52f, 0}, // 97 Detrás oreja izquierda superior
    { 0.5500f,  0.2200f, -0.52f, 0}, // 98 Detrás oreja derecha superior
    {-0.4600f, -0.1500f, -0.55f, 0}, // 99 Nuca lateral izquierda
    { 0.4600f, -0.1500f, -0.55f, 0}, // 100 Nuca lateral derecha
    { 0.0000f, -0.1200f, -0.70f, 0}, // 101 Nuca central

    {-0.3400f, -0.5200f, -0.48f, 0}, // 102 Base cuello lateral izquierdo
    { 0.3400f, -0.5200f, -0.48f, 0}, // 103 Base cuello lateral derecho
    { 0.0000f, -0.5200f, -0.60f, 0}, // 104 Base cuello posterior
    {-0.2200f, -0.7800f, -0.25f, 0}, // 105 Base cuello frontal izquierda
    { 0.2200f, -0.7800f, -0.25f, 0}, // 106 Base cuello frontal derecha
    { 0.0000f, -0.7800f, -0.35f, 0}  // 107 Centro base inferior
};

const int triangulos[][3] = {
    // --- TRIÁNGULOS ORIGINALES DEL ROSTRO ---
    {6, 25, 5}, {9, 25, 6}, {4, 26, 7}, {7, 26, 8},
    {0, 27, 26}, {26, 27, 8}, {11, 27, 8}, {25, 28, 2},
    {10, 28, 9}, {9, 28, 25}, {1, 29, 0}, {0, 29, 27},
    {2, 29, 1}, {31, 32, 30}, {14, 33, 13}, {15, 35, 14},
    {14, 35, 33}, {33, 35, 34}, {17, 36, 16}, {16, 36, 15},
    {15, 36, 35}, {35, 36, 34}, {21, 39, 20}, {22, 39, 21},
    {23, 40, 22}, {22, 40, 39}, {39, 40, 38}, {24, 41, 23},
    {23, 41, 40}, {40, 41, 38}, {41, 42, 38}, {18, 44, 17},
    {19, 44, 18}, {20, 44, 19}, {1, 45, 2}, {0, 45, 1},
    {3, 45, 4}, {5, 45, 3}, {2, 45, 25}, {25, 45, 5},
    {4, 45, 26}, {26, 45, 0}, {12, 47, 13}, {13, 48, 14},
    {47, 48, 13}, {12, 49, 47}, {47, 49, 46}, {24, 50, 11},
    {50, 51, 11}, {23, 52, 24}, {24, 53, 50}, {52, 53, 24},

    // Boca original (sin cortes ni cavidad interna)
    {36, 54, 34}, {34, 54, 37}, {17, 55, 36}, {44, 55, 17},

    {31, 56, 43}, {10, 57, 28}, {28, 58, 2}, {2, 58, 29},
    {29, 58, 30}, {30, 58, 31}, {31, 58, 56}, {12, 57, 10},
    {43, 59, 33}, {56, 59, 43}, {57, 60, 28}, {28, 60, 58},
    {13, 61, 12}, {12, 61, 57}, {33, 61, 13}, {59, 61, 33},
    {24, 62, 41}, {11, 63, 24}, {24, 63, 62}, {32, 64, 30},
    {42, 64, 32}, {27, 65, 11}, {11, 65, 63}, {29, 66, 27},
    {30, 66, 29}, {64, 66, 30}, {27, 66, 65}, {41, 67, 42},
    {62, 67, 41}, {42, 67, 64}, {31, 68, 32}, {43, 68, 31},
    {32, 68, 42}, {68, 70, 42}, {38, 71, 39}, {37, 71, 69},
    {69, 71, 70}, {42, 71, 38}, {70, 71, 42}, {43, 72, 68},
    {68, 72, 70}, {70, 72, 69}, {34, 73, 33}, {33, 73, 43},
    {37, 73, 34}, {69, 73, 37}, {43, 73, 72}, {72, 73, 69},

    // Curvatura original de labios (74 y 75)
    {54, 74, 37}, {37, 74, 71}, {71, 74, 39}, {39, 75, 20},
    {20, 75, 44}, {44, 75, 55},

    // --- DETALLES FACIALES (CEJAS Y CUENCAS OCULARES) ---
    {2, 76, 29}, {2, 77, 76}, {25, 77, 2}, {25, 78, 77}, {28, 78, 25},
    {0, 29, 79}, {0, 79, 80}, {26, 80, 0}, {26, 81, 80}, {27, 81, 26},

    // Cuenca Ojo Izquierdo (vértice 82)
    {56, 82, 58}, {58, 82, 60}, {60, 82, 57}, {57, 82, 61}, {61, 82, 59}, {59, 82, 56},
    // Cuenca Ojo Derecho (vértice 83)
    {64, 66, 83}, {66, 65, 83}, {65, 63, 83}, {63, 62, 83}, {62, 67, 83}, {67, 64, 83},

    // --- CIERRE DE OREJAS AL CRÁNEO ---
    {9, 49, 10}, {10, 49, 12}, {46, 48, 47}, {46, 49, 48},
    {8, 11, 51}, {11, 24, 51}, {50, 52, 51}, {50, 53, 52},

    // --- CRÁNEO SUPERIOR Y PARIETALES ---
    {5, 89, 3}, {3, 89, 88}, {3, 88, 4}, {4, 88, 90},
    {5, 6, 89}, {6, 9, 89}, {9, 91, 89},
    {4, 90, 7}, {7, 90, 8}, {8, 90, 92},

    // --- PARTE POSTERIOR (OCCIPITAL) ---
    {89, 93, 88}, {88, 93, 90},
    {89, 91, 94}, {89, 94, 93},
    {90, 95, 92}, {90, 93, 95},
    {93, 94, 96}, {93, 96, 95},

    // --- LATERALES Y CONEXIÓN TRAS OREJAS ---
    {9, 46, 91}, {46, 97, 91}, {91, 97, 94},
    {8, 92, 51}, {51, 92, 98}, {92, 95, 98},
    {46, 48, 97}, {48, 99, 97}, {97, 99, 94},
    {51, 98, 52}, {52, 98, 100}, {98, 95, 100},

    // --- NUCA ---
    {94, 99, 96}, {96, 99, 101},
    {95, 96, 100}, {96, 101, 100},

    // --- CUELLO Y MANDÍBULA INFERIOR ---
    {48, 14, 15}, {48, 15, 99}, {15, 102, 99},
    {52, 21, 22}, {52, 100, 21}, {21, 100, 103},
    {99, 102, 101}, {101, 102, 104},
    {100, 101, 103}, {101, 104, 103},

    // --- BASE DEL CUELLO Y CIERRE INFERIOR ---
    {15, 16, 105}, {15, 105, 102},
    {16, 17, 105}, {17, 18, 105},
    {18, 19, 106}, {19, 20, 106},
    {20, 21, 106}, {21, 103, 106},
    {18, 106, 105},

    // Tapa inferior en vértice 107
    {105, 106, 107},
    {106, 103, 107},
    {103, 104, 107},
    {104, 102, 107},
    {102, 105, 107}
};

typedef struct Vecino {
    int destino;
    struct Vecino *sig;
} Vecino;

typedef struct {
    float x, y, z;
    float h, v;
    int tipo;
    Vecino *adyacente;
} Punto;

Punto grafo[TOTAL_PUNTOS];

Punto *ojoizq[7];
Punto *ojoder[7];
Punto *boca[8];
Punto *cejas[6];

Punto ojoizqrep[7];
Punto ojoderrep[7];
Punto bocarep[8];
Punto cejasrep[6];

int total_ojos = 7;
int total_boca = 8;
int total_cejas = 6;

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
    int indicesOjoIzq[7] = { 56, 57, 58, 59, 60, 61, 82 };
    int indicesOjoDer[7] = { 64, 62, 65, 67, 66, 63, 83 };
    int indicesBoca[8]   = { 36, 37, 39, 44, 54, 55, 74, 75 };
    int indicesCejas[6]  = { 76, 77, 78, 79, 80, 81 };

    for (int i = 0; i < total_ojos; i++)
    {
        ojoizq[i] = &grafo[indicesOjoIzq[i]];
        ojoder[i] = &grafo[indicesOjoDer[i]];
        ojoizqrep[i] = grafo[indicesOjoIzq[i]];
        ojoderrep[i] = grafo[indicesOjoDer[i]];
    }

    for (int i = 0; i < total_boca; i++)
    {
        boca[i] = &grafo[indicesBoca[i]];
        bocarep[i] = grafo[indicesBoca[i]];
    }

    for (int i = 0; i < total_cejas; i++)
    {
        cejas[i] = &grafo[indicesCejas[i]];
        cejasrep[i] = grafo[indicesCejas[i]];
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

        conexion(a, b); conexion(b, a);
        conexion(b, c); conexion(c, b);
        conexion(c, a); conexion(a, c);
    }
}

void GenerarGeometriaSuave(Mesh *mesh)
{
    int totalTriangulos = sizeof(triangulos) / sizeof(triangulos[0]);
    Vector3 normalesAcumuladas[TOTAL_PUNTOS] = {0};
    Vector3 centroCabeza = { 0.03f, 0.12f, -0.32f };

    int indice = 0;
    for (int i = 0; i < totalTriangulos; i++)
    {
        int v0 = triangulos[i][0];
        int v1 = triangulos[i][1];
        int v2 = triangulos[i][2];

        Vector3 a = {grafo[v0].x, grafo[v0].y, grafo[v0].z};
        Vector3 b = {grafo[v1].x, grafo[v1].y, grafo[v1].z};
        Vector3 c = {grafo[v2].x, grafo[v2].y, grafo[v2].z};

        Vector3 normal = Vector3CrossProduct(Vector3Subtract(b, a), Vector3Subtract(c, a));
        Vector3 centroTri = Vector3Scale(Vector3Add(Vector3Add(a, b), c), 1.0f / 3.0f);
        Vector3 dirAfuera = Vector3Subtract(centroTri, centroCabeza);

        if (Vector3DotProduct(normal, dirAfuera) < 0.0f)
        {
            int temp = v1; v1 = v2; v2 = temp;
            Vector3 vTemp = b; b = c; c = vTemp;
            normal = Vector3Negate(normal);
        }

        normal = Vector3Normalize(normal);

        normalesAcumuladas[v0] = Vector3Add(normalesAcumuladas[v0], normal);
        normalesAcumuladas[v1] = Vector3Add(normalesAcumuladas[v1], normal);
        normalesAcumuladas[v2] = Vector3Add(normalesAcumuladas[v2], normal);

        mesh->vertices[indice * 3 + 0] = a.x;
        mesh->vertices[indice * 3 + 1] = a.y;
        mesh->vertices[indice * 3 + 2] = a.z;
        indice++;

        mesh->vertices[indice * 3 + 0] = b.x;
        mesh->vertices[indice * 3 + 1] = b.y;
        mesh->vertices[indice * 3 + 2] = b.z;
        indice++;

        mesh->vertices[indice * 3 + 0] = c.x;
        mesh->vertices[indice * 3 + 1] = c.y;
        mesh->vertices[indice * 3 + 2] = c.z;
        indice++;
    }

    for (int i = 0; i < TOTAL_PUNTOS; i++)
    {
        if (Vector3Length(normalesAcumuladas[i]) > 0.0001f)
            normalesAcumuladas[i] = Vector3Normalize(normalesAcumuladas[i]);
    }

    indice = 0;
    for (int i = 0; i < totalTriangulos; i++)
    {
        int v0 = triangulos[i][0];
        int v1 = triangulos[i][1];
        int v2 = triangulos[i][2];

        Vector3 a = {grafo[v0].x, grafo[v0].y, grafo[v0].z};
        Vector3 b = {grafo[v1].x, grafo[v1].y, grafo[v1].z};
        Vector3 c = {grafo[v2].x, grafo[v2].y, grafo[v2].z};

        Vector3 normal = Vector3CrossProduct(Vector3Subtract(b, a), Vector3Subtract(c, a));
        Vector3 centroTri = Vector3Scale(Vector3Add(Vector3Add(a, b), c), 1.0f / 3.0f);
        if (Vector3DotProduct(normal, Vector3Subtract(centroTri, centroCabeza)) < 0.0f)
        {
            int temp = v1; v1 = v2; v2 = temp;
        }

        int verts[3] = {v0, v1, v2};
        for (int j = 0; j < 3; j++)
        {
            Vector3 n = normalesAcumuladas[verts[j]];
            mesh->normals[indice * 3 + 0] = n.x;
            mesh->normals[indice * 3 + 1] = n.y;
            mesh->normals[indice * 3 + 2] = n.z;
            indice++;
        }
    }
}

void ActualizarModeloCara(void)
{
    if (modeloCara.meshCount == 0) return;

    Mesh *mesh = &modeloCara.meshes[0];
    GenerarGeometriaSuave(mesh);

    UpdateMeshBuffer(*mesh, 0, mesh->vertices, mesh->vertexCount * 3 * sizeof(float), 0);
    UpdateMeshBuffer(*mesh, 2, mesh->normals, mesh->vertexCount * 3 * sizeof(float), 0);
}

void DibujarOjos(Vector3 posicionCabeza, float escala)
{
    Vector3 centroOjoIzq = {
        (grafo[56].x + grafo[57].x) * 0.5f,
        (grafo[58].y + grafo[59].y) * 0.5f,
        -0.01f
    };

    Vector3 centroOjoDer = {
        (grafo[64].x + grafo[62].x) * 0.5f,
        (grafo[66].y + grafo[67].y) * 0.5f,
        -0.01f
    };

    Vector3 ojos[2] = { centroOjoIzq, centroOjoDer };


    for (int i = 0; i < 2; i++)
    {
        Vector3 posGlobo = Vector3Add(posicionCabeza, Vector3Scale(ojos[i], escala));

        // Esclerótica (globo blanco)
        DrawSphere(posGlobo, 0.168f * escala, BLACK);
        // Iris
        DrawSphere((Vector3){-0.23f+(.51*i), 5.61f, 0.5f}, 0.034f * escala, WHITE);

    }
}

void CaraSeria(void)
{
    for (int i = 0; i < total_boca; i++) {
        boca[i]->x = bocarep[i].x;
        boca[i]->y = bocarep[i].y;
        boca[i]->z = bocarep[i].z;
    }
    for (int i = 0; i < total_ojos; i++) {
        ojoder[i]->x = ojoderrep[i].x;
        ojoder[i]->y = ojoderrep[i].y;
        ojoizq[i]->x = ojoizqrep[i].x;
        ojoizq[i]->y = ojoizqrep[i].y;
    }
    for (int i = 0; i < total_cejas; i++) {
        cejas[i]->x = cejasrep[i].x;
        cejas[i]->y = cejasrep[i].y;
    }
    ActualizarModeloCara();
}

void CaraTriste(void)
{
    CaraSeria();
    cejas[0]->y += 0.035f; cejas[2]->y -= 0.045f;
    cejas[3]->y += 0.035f; cejas[5]->y -= 0.045f;

    ojoizq[4]->y -= 0.025f; ojoder[2]->y -= 0.025f;

    boca[0]->x += 0.04f;  boca[0]->y -= 0.05f;
    boca[1]->y -= 0.05f;
    boca[2]->x -= 0.04f;  boca[2]->y -= 0.05f;
    boca[3]->y += 0.02f;
    boca[4]->y -= 0.02f;
    boca[5]->y -= 0.02f;
    boca[6]->y -= 0.02f;
    boca[7]->y -= 0.02f;

    ActualizarModeloCara();
}

void CaraFeliz(void)
{
    CaraSeria();
    for (int i = 0; i < total_cejas; i++) cejas[i]->y += 0.025f;

    ojoizq[3]->y += 0.025f; ojoizq[5]->y += 0.025f; ojoder[3]->y += 0.025f;

    boca[0]->y += 0.02f;
    boca[1]->y -= 0.05f;
    boca[2]->y += 0.02f;
    boca[3]->y -= 0.05f;
    boca[4]->y += 0.02f;
    boca[5]->y -= 0.02f;
    boca[6]->y += 0.02f;
    boca[7]->y -= 0.02f;

    ActualizarModeloCara();
}

void CaraEnojada(void)
{
    CaraSeria();
    cejas[0]->x += 0.03f; cejas[0]->y -= 0.06f; cejas[1]->y -= 0.03f; cejas[2]->y += 0.03f;
    cejas[3]->x -= 0.03f; cejas[3]->y -= 0.06f; cejas[4]->y -= 0.03f; cejas[5]->y += 0.03f;

    ojoizq[2]->y -= 0.03f; ojoder[4]->y -= 0.03f;

    boca[0]->y -= 0.05f;
    boca[1]->y -= 0.05f;
    boca[2]->y -= 0.05f;
    boca[3]->y -= 0.05f;
    boca[4]->y += 0.02f;
    boca[5]->y -= 0.02f;
    boca[6]->y += 0.02f;
    boca[7]->y -= 0.02f;

    ActualizarModeloCara();
}

Model CrearModeloCara(void)
{
    int totalTriangulos = sizeof(triangulos) / sizeof(triangulos[0]);
    Mesh mesh = {0};

    mesh.vertexCount = totalTriangulos * 3;
    mesh.triangleCount = totalTriangulos;

    mesh.vertices = MemAlloc(mesh.vertexCount * 3 * sizeof(float));
    mesh.normals = MemAlloc(mesh.vertexCount * 3 * sizeof(float));

    if (mesh.vertices == NULL || mesh.normals == NULL)
    {
        TraceLog(LOG_ERROR, "No se pudo reservar memoria para el Mesh");
        return (Model){0};
    }

    GenerarGeometriaSuave(&mesh);

    UploadMesh(&mesh, true);

    Model modelo = LoadModelFromMesh(mesh);
    modelo.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = (Color){235, 210, 190, 255};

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

Sound recarga;
Sound shell;
Sound patito;
Sound disparo;
Sound risa;
Sound lupa;
Music ufollegando;
Music abdu;
Music pasos;
Music fondo;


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
    bool revelada;
    struct NodoBala *sig;
} Bala;

typedef struct PilaBalas
{
    Bala *head;
    int cantidad;
} PilaBalas;

void ReasignarModelo(ListaObjetos *lista, const char *nombre, Model nuevoModelo);
Objeto *ObtenerObjeto(ListaObjetos *lista, const char *nombre);

void RevisarVictoria(PilaBalas *vidaJugador, PilaBalas *vidaPC)
{
    if (vidaJugador->cantidad <= 0 || vidaPC->cantidad <= 0)
    {
        turnoActual = terminado;
    }
}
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
    nuevo->revelada=false;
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

    if (*head == NULL) {
        *head = nuevo;
        return;
    }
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

Vector3 ReflejarPosicionIA(Vector3 posicion)
{
    posicion.z = (2.0f * centroMesaZ) - posicion.z;
    posicion.z +=5.6f;
    return posicion;
}

void InicializarEscopetaIA(Shader spotlight)
{
    modeloEscopetaIA = LoadModel("assets/modelos/escopeta.glb");
    for (int j = 0; j < modeloEscopetaIA.materialCount; j++)
                    {
                       modeloEscopetaIA.materials[j].shader = spotlight;
                    }
    posicionNormalIA = ReflejarPosicionIA(
        posicionNormalEscopeta
    );

    posicionApuntarJugadorIA = ReflejarPosicionIA(
        posicionApuntarCara
    );

    posicionApuntarPropioIA = ReflejarPosicionIA(
        posicionApuntarPropio
    );

    posicionActualIA = posicionNormalIA;
}

float SmoothStep(float t)
{
    return t * t * (3.0f - 2.0f * t);
}

void DibujarModelos(ListaObjetos *lista,Objeto seleccionado,Shader spotlight,int locSeleccion,PilaBalas *corazones
)
{
    float colorSeleccion[4];
    while (lista != NULL)
    {   
        Objeto objeto = lista->obj;
        if (objeto.nombre != NULL && strcmp(objeto.nombre, "escopeta") == 0 && (ObjActual != NULL ||(turnoActual == pc && estadoIA != IA_ESPERANDO && estadoIA != IA_DECIDIENDO)))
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
        
        if(strcmp(objeto.nombre, "cara")!=0) 
        DrawModelEx(
            objeto.modelo,
            objeto.posicion,
            objeto.ejeRotacion,
            objeto.rotacion,
            objeto.escala,
            WHITE
        );
        else if(!PilaVacia(corazones)){
        DrawModelEx(
            objeto.modelo,
            objeto.posicion,
            objeto.ejeRotacion,
            objeto.rotacion,
            objeto.escala,
            GREEN
        );}

        lista = lista->sig;
    }
    Vector3 posCabeza = { 0.0f, 5.5f, 0.0f }; // La misma posición donde dibujas modeloCara
    float escalaCabeza = 1.0f;

    DibujarOjos(posCabeza, escalaCabeza);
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


int balasRojas = 0;
int balasAzules = 0;

float tiempoMensajeInicio = 0.0f;
float tiempoMensajeBalas = 0.0f;

//void dibujarBotones (
void InstanciarBala(PilaBalas *pila) {
    int NumBalas = 1 + rand() % TOTAL_BALAS;; // Generar un número aleatorio entre 1 y 8
    int tipoBala = rand() % 2; // 0 para bala roja, 1 para bala azul
    if (tipoBala == 0) {
            Objeto Balaobj = {0};
            Balaobj.modelo = LoadModel("assets/modelos/balaRoja.glb");
            Balaobj.posicion = (Vector3){ 0.3*0, 3.1f, 0.5f };
            Balaobj.ejeRotacion = (Vector3){ 0, 1, 0 };
            Balaobj.rotacion = 0.0f;
            Balaobj.nombre="bala roja";
            Balaobj.escala = (Vector3){ 1.0f, 1.0f, 1.0f };
            Balaobj.caja = TransformarBoundingBox(GetModelBoundingBox(Balaobj.modelo), Balaobj.posicion,Balaobj.ejeRotacion,Balaobj.rotacion,Balaobj.escala);
            push(pila,Balaobj);
            Objeto Balaobj1= {0};
            Balaobj1.modelo = LoadModel("assets/modelos/balaAzul.glb");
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
            Objeto Balaobj = {0};
            Balaobj.modelo = LoadModel("assets/modelos/balaAzul.glb");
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
            Objeto Balaobj1 = {0};
            Balaobj1.modelo = LoadModel("assets/modelos/balaRoja.glb");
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
            Objeto Balaobj= {0};
            Balaobj.modelo = LoadModel("assets/modelos/balaRoja.glb");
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
            Objeto Balaobj= {0};
            Balaobj.modelo = LoadModel("assets/modelos/balaAzul.glb");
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

void ContarBalas(PilaBalas *pila)
{
    Bala *actual = pila->head;

    balasRojas = 0;
    balasAzules = 0;

    while (actual != NULL)
    {
        if (strcmp(actual->bala.nombre, "bala roja") == 0)
            balasRojas++;

        else if (strcmp(actual->bala.nombre, "bala azul") == 0)
            balasAzules++;

        actual = actual->sig;
    }
}

void InstanciarCorazones(PilaBalas *pila,int juga)
{
    if (pila == NULL || pila->cantidad >= 3) return;
    if (juga==0){
    for (int i = 0; i < MAX_VIDA; i++)
    {
        Objeto corazonobj = {0};
        corazonobj.modelo = LoadModel("assets/modelos/corazon.glb");;

        corazonobj.posicion = (Vector3){ -1.3+(.25*i), 4.4f, 2.8-(.2*i)};

        corazonobj.ejeRotacion = (Vector3){0, 1, 0};
        corazonobj.rotacion = 130.0f;
        corazonobj.escala = (Vector3){.55f, .55f, .55f};

        corazonobj.activo = false;
        corazonobj.nombre = "corazon";
        corazonobj.modeloruta = "assets/modelos/corazon.glb";
        push(pila, corazonobj);
    }}
    else
    {
    for (int i = 0; i < MAX_VIDA; i++)
    {
        Objeto corazonobj = {0};
        corazonobj.modelo = LoadModel("assets/modelos/corazon.glb");;
        //CorazonContainer1.posicion = (Vector3){ 1.5f, 4.1f, -1.2f };
        corazonobj.posicion = (Vector3){ 1.6-(.25*i), 4.4f, -0.5-(.2*i)};

        corazonobj.ejeRotacion = (Vector3){0, 1, 0};
        corazonobj.rotacion = 45.0f;
        corazonobj.escala = (Vector3){.55f, .55f, .55f};

        corazonobj.activo = false;
        corazonobj.nombre = "corazon";
        corazonobj.modeloruta = "corazon.glb";
        push(pila, corazonobj);
    }}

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
    Model escopeta = LoadModel("assets/modelos/escopeta.glb");
    Model mesa = LoadModel("assets/modelos/mesa.glb");
    Model lupa = LoadModel("assets/modelos/lupa.glb");
    Model boton = LoadModel("assets/modelos/boton.glb");
    Model botonbase = LoadModel("assets/modelos/botonbase.glb");

    Objeto objEscopeta;
    objEscopeta.modelo = escopeta;
    objEscopeta.posicion = (Vector3){ 0.0f, 4.1f, 0.0f };
    objEscopeta.ejeRotacion = (Vector3){ 1, 0, 0 };
    objEscopeta.rotacion = -90.0f;
    objEscopeta.activo = true;
    objEscopeta.nombre="escopeta";
    objEscopeta.modeloruta="assets/modelos/escopeta.glb";
    objEscopeta.escala = (Vector3){ 1, 1, 1 };
    objEscopeta.caja = TransformarBoundingBox(
        GetModelBoundingBox(escopeta),
        objEscopeta.posicion,
        objEscopeta.ejeRotacion,
        objEscopeta.rotacion,
        objEscopeta.escala
    );
    Pieza corredera;
    corredera.modelo = LoadModel("assets/modelos/Corredera.glb");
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
    objboton.modeloruta="assets/modelos/boton.glb";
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

    Objeto cara = {0};

    cara.nombre = "cara";
    modeloCara = CrearModeloCara();
    cara.modelo = modeloCara;
    cara.caja = cajacara;
    cara.activo = true;

    cara.posicion = (Vector3){0.0f, 5.5f, 0.0f};
    cara.ejeRotacion = (Vector3){0.0f, 1.0f, 0.0f};
    cara.rotacion = 0.0f;
    cara.escala = (Vector3){1.0f, 1.0f, 1.0f};
    append(cara, lista);
    Objeto CorazonContainer;
    CorazonContainer.modelo=LoadModel("assets/modelos/Vida.glb");
    CorazonContainer.posicion = (Vector3){ -1.2f, 4.1f, 2.3f };
    CorazonContainer.ejeRotacion = (Vector3){ 0, 1, 0 };
    CorazonContainer.rotacion = 130.0f;
    CorazonContainer.activo = false;
    CorazonContainer.nombre="corazonholder";
    CorazonContainer.modeloruta="assets/modelos/Vida.glb";
    CorazonContainer.escala = (Vector3){ .5f, .5f, .5f };
    CorazonContainer.caja = TransformarBoundingBox(
        GetModelBoundingBox(CorazonContainer.modelo),
        CorazonContainer.posicion,
        CorazonContainer.ejeRotacion,
        CorazonContainer.rotacion,
        CorazonContainer.escala
    );
    append(CorazonContainer,lista);

    Objeto CorazonContainer1;
    CorazonContainer1.modelo = LoadModel("assets/modelos/Vida.glb");
    CorazonContainer1.posicion = (Vector3){ 1.5f, 4.1f, -1.2f };
    CorazonContainer1.ejeRotacion = (Vector3){ 0, 1, 0 };
    CorazonContainer1.rotacion = 70.0f;
    CorazonContainer1.activo = false;
    CorazonContainer1.nombre="corazonholder";
    CorazonContainer1.modeloruta="assets/modelos/Vida.glb";
    CorazonContainer1.escala = (Vector3){ .5f, .5f, .5f };
    CorazonContainer1.caja = TransformarBoundingBox(
        GetModelBoundingBox(LoadModel("assets/modelos/Vida.glb")),
        CorazonContainer1.posicion,
        CorazonContainer1.ejeRotacion,
        CorazonContainer1.rotacion,
        CorazonContainer1.escala
    );
    append(CorazonContainer1,lista);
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


void ActualizarIA(
    float delta,
    PilaBalas *pila,
    PilaBalas *corazones,
    PilaBalas *pccorazones,
    ListaObjetos *objetos
)
{
    if (turnoActual != pc || turnoActual == terminado)
        return;

    switch (estadoIA)
    {
        case IA_ESPERANDO:
        {
            tiempoIA = 0.0f;
            estadoIA = IA_DECIDIENDO;
            break;
        }

        case IA_DECIDIENDO:
        {
            tiempoIA += delta;

            if (tiempoIA >= 0.8f)
            {
                // 0 = disparar al jugador
                // 1 = dispararse a sí misma
                iaDisparoPropio = GetRandomValue(0, 1);

                tiempoIA = 0.0f;

                // Comenzar recogiendo la escopeta
                posicionActualIA = ReflejarPosicionIA(
                    posicionInicialEscopeta
                );

                estadoIA = IA_RECOGIENDO;
            }

            break;
        }

        case IA_RECOGIENDO:
        {
            tiempoIA += delta;

            float t = tiempoIA / duracionAgarrar;

            if (t > 1.0f)
                t = 1.0f;

            t = SmoothStep(t);

            posicionActualIA = Vector3Lerp(
                ReflejarPosicionIA(posicionInicialEscopeta),
                posicionNormalIA,
                t
            );

            rotacionIA = Lerp(0.0f, 90.0f, t) + 180.0f;

            if (tiempoIA >= duracionAgarrar)
            {
                tiempoIA = 0.0f;
                estadoIA = IA_APUNTANDO;
            }

            break;
        }

        case IA_APUNTANDO:
        {
            tiempoIA += delta;

            float t = tiempoIA / duracionApuntarcara;

            if (t > 1.0f)
                t = 1.0f;

            t = SmoothStep(t);

            Vector3 destino;

            if (iaDisparoPropio)
                destino = posicionApuntarPropioIA;
            else
                destino = posicionApuntarJugadorIA;

            posicionActualIA = Vector3Lerp(
                posicionNormalIA,
                destino,
                t
            );

            if (iaDisparoPropio)
                rotacionIA = Lerp(270.0f, 370.0f, t);
            else
                rotacionIA = 270.0f;

            if (tiempoIA >= duracionApuntarcara)
            {
                tiempoIA = 0.0f;
                estadoIA = IA_DISPARANDO;
            }

            break;
        }

        case IA_DISPARANDO:
        {
            tiempoIA += delta;

            if (tiempoIA >= 1.0f)
            {
                Bala *bala = pop(pila);

                if (bala != NULL)
                {
                    bool balaReal =strcmp(bala->bala.nombre, "bala roja") == 0;
                    PlaySound(shell);
                    if (balaReal)
                    {
                        PlaySound(disparo);

                        if (iaDisparoPropio)
                        {
                            CaraEnojada();

                            Bala *corazon = pop(pccorazones);

                            if (corazon != NULL)
                            {   
                                free(corazon);
                            }
                        }
                        else
                        {
                            CaraFeliz();
                            Bala *corazon = pop(corazones);

                            if (corazon != NULL)
                            {
                                UnloadModel(corazon->bala.modelo);
                                free(corazon);
                            }
                        }

                        CambiarTurno();
                    }
                   else
                    {
                        
                        if (!iaDisparoPropio)
                        {
                            CaraTriste();
                            CambiarTurno();
                        }
                        else
                        {
                            CaraFeliz();
                        }

                     
                    }
                        Model nuevomodelo = CrearModeloCara();
                        ReasignarModelo(objetos, "cara", nuevomodelo);
                    UnloadModel(bala->bala.modelo);
                    free(bala);
                }

                RevisarVictoria(corazones, pccorazones);

                tiempoIA = 0.0f;
                estadoIA = IA_ESPERANDO;
                posicionActualIA = posicionNormalIA;
            }

            break;
        }
    }
}

void DibujarResplandorCorazon(Vector3 posicion)
{
    float tiempo = (float)GetTime();

    // Pulsación suave de la luz
    float pulso = 1.0f + 0.12f * sinf(tiempo * 1.0f);

    // Halo exterior
    DrawSphere(
        posicion,
        0.23f * pulso,
        (Color){255, 0, 0, 15}
    );

    // Halo intermedio
    DrawSphere(
        posicion,
        0.22f * pulso,
        (Color){255, 0, 0, 20}
    );

    // Halo interior
    DrawSphere(
        posicion,
        0.21f * pulso,
        (Color){255, 20, 20, 25}
    );
}
void MensajeBalas();

//////////////TODO LO PDE LA CINEMATICA
//para animar la cinematica
typedef enum {
    acercamiento,
    mirarovni,
    abduccion,
    end
} EstadoCinematica;

EstadoCinematica estadoCinematica = acercamiento;
int escenaprincipal = 0;
float tiempoCinematica = 0.0f;
// Posiciones de la cámara
Vector3 inicioCamara = {0.0f, 5.5f, 10.5f};
Vector3 destinoCamara = {0.0f, 5.5f, -7.5f};

// Posiciones de los modelos
Vector3 posicionCasa = {0.0f, 5.0f, -15.0f};
Vector3 posicionOvni = {0.0f, 25.0f, -12.0f};

// Duraciones
float duracionAvance = 30.0f;
float duracionMirada = 15.0f;
float duracionAbduccion = 10.0f;

bool ya1,ya2,ya3=false;

void ActualizarCinematica(Camera3D *camara, float delta)
{
    tiempoCinematica += delta;

    float t;
    switch (estadoCinematica)
    {
        case acercamiento:
        {
            if(!ya1){
            PlayMusicStream(pasos);
            PlayMusicStream(fondo);
            ya1=true;
            }
            t = tiempoCinematica / duracionAvance;

            if (t > 1.0f)
                t = 1.0f;

            t = SmoothStep(t);

            camara->position = Vector3Lerp(
                inicioCamara,
                destinoCamara,
                t
            );

            camara->target = Vector3Add(
                camara->position,
                (Vector3){0.0f, 0.0f, -1.0f}
            );

            if (tiempoCinematica >= duracionAvance)
            {
                tiempoCinematica = 0.0f;
                estadoCinematica = mirarovni;
            }

            break;
        }

        case mirarovni:
        {
            if(!ya2){
            StopMusicStream(pasos);
            StopMusicStream(fondo);
            PlayMusicStream(ufollegando);
            ya2=true;
            }
            t = tiempoCinematica / duracionMirada;

            if (t > 1.0f)
                t = 1.0f;

            t = SmoothStep(t);

            Vector3 direccionInicial = {0.0f, 0.0f, -1.0f};

            Vector3 direccionFinal = Vector3Normalize(
                Vector3Subtract(
                    posicionOvni,
                    camara->position
                )
            );

            Vector3 direccion = Vector3Normalize(
                Vector3Lerp(
                    direccionInicial,
                    direccionFinal,
                    t
                )
            );

            camara->target = Vector3Add(
                camara->position,
                direccion
            );

            if (tiempoCinematica >= duracionMirada)
            {
                tiempoCinematica = 0.0f;
                estadoCinematica = abduccion;
            }

            break;
        }

        case abduccion:
        {
            if(!ya3){
            StopMusicStream(ufollegando);
            PlayMusicStream(abdu);
            ya3=true;
            }

            t = tiempoCinematica / duracionAbduccion;

            if (t > 1.0f)
                t = 1.0f;

            t = SmoothStep(t);

            Vector3 inicio = destinoCamara;
            Vector3 destino = {0.0f, 14.0f, -10.0f};

            camara->position = Vector3Lerp(
                inicio,
                destino,
                t
            );

            // Mantener la mirada hacia el OVNI
            Vector3 direccion = Vector3Normalize(
                Vector3Subtract(
                    posicionOvni,
                    camara->position
                )
            );

            camara->target = Vector3Add(
                camara->position,
                direccion
            );

            if (tiempoCinematica >= duracionAbduccion)
            {
                tiempoCinematica = 0.0f;
                estadoCinematica = end;
            }

            break;
        }

        case end:
        {
            escenaprincipal = 1;
            break;
        }
    }
}

int menuPrincipal = 1;
int cinematicaPausada = 0;

void ReiniciarCinematica(Camera3D *camara)
{

    ya1 = false;
    ya2 = false;
    ya3 = false;
    tiempoCinematica = 0.0f;
    estadoCinematica = acercamiento;
    cinematicaPausada = 0;

    camara->position = inicioCamara;

    camara->target = Vector3Add(
        camara->position,
        (Vector3){0.0f, 0.0f, -1.0f}
    );
}

int main(void)
{
    
    InitWindow(1280, 720, "buckshot roulete");
    SetTargetFPS(60);
    InitAudioDevice();
    Model ovni =LoadModel("assets/modelos/ovni.glb");
    Model casa =LoadModel("assets/modelos/casa.glb");
   
    recarga = LoadSound("assets/sonidos/recarga.wav");
    shell = LoadSound("assets/sonidos/shell.wav");
    patito = LoadSound("assets/sonidos/patitouwu.wav");
    disparo = LoadSound("assets/sonidos/disparo.wav");
    risa = LoadSound("assets/sonidos/risamalvada.wav");
    lupa = LoadSound("assets/sonidos/lupa.wav");
    abdu= LoadMusicStream("assets/sonidos/abduccion.wav");
    ufollegando = LoadMusicStream("assets/sonidos/ufollegando.wav");
    pasos = LoadMusicStream("assets/sonidos/pasos.wav");
    fondo = LoadMusicStream("assets/sonidos/grillos.wav");

    tiempoMensajeInicio=0.0f;
    float timer = 0.0f;
    
    Music atmosfera = LoadMusicStream("assets/sonidos/atmosfera.wav");
    PlayMusicStream(atmosfera);
    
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
    
    ContarBalas(&pila);
    PilaBalas corazones;
    InicializarPila(&corazones);
    InstanciarCorazones(&corazones,0);
    PilaBalas pccorazones;
    InicializarPila(&pccorazones);
    InstanciarCorazones(&pccorazones,1);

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
        "assets/spotlight.vs",
        "assets/spotlight.fs"
    );
    for (int i = 0; i < casa.materialCount; i++)
                        {
                            casa.materials[i].shader = spotlight;
                        }
    InicializarEscopetaIA(spotlight);

    int locLightPower = GetShaderLocation(spotlight, "lightPower");
    float lightPower=4.0f;//potencia de la luz, pa luiego modificarlo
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
        if (menuPrincipal == 1)
        {
            if (IsKeyPressed(KEY_ONE))
            {
                menuPrincipal = 0;
                escenaprincipal = 0;
                ReiniciarCinematica(&camara);
            }

            if (IsKeyPressed(KEY_TWO))
            {
                menuPrincipal = 0;
                escenaprincipal = 1;
            }

            BeginDrawing();

                ClearBackground((Color){10, 15, 45, 255});

                DrawText("BUCKSHOT ROULETTE",
                    GetScreenWidth()/2 - MeasureText("BUCKSHOT ROULETTE", 40)/2,
                    120, 40, WHITE);

                DrawText("1. Iniciar cinematicaa",
                    GetScreenWidth()/2 - 180, 250, 22, WHITE);

                DrawText("2.Jugar partida directa",
                    GetScreenWidth()/2 - 180, 300, 22, WHITE);

                DrawText("ESC - Salir",
                    GetScreenWidth()/2 - 180, 350, 22, LIGHTGRAY);

            EndDrawing();
        }
        else if (escenaprincipal == 0)
        {
            if (IsKeyPressed(KEY_P)){
                cinematicaPausada = !cinematicaPausada;
                if (cinematicaPausada)
                {
                    PauseMusicStream(pasos);
                    PauseMusicStream(fondo);
                    PauseMusicStream(ufollegando);
                    PauseMusicStream(abdu);
                }
                else
                {
                    ResumeMusicStream(pasos);
                    ResumeMusicStream(fondo);
                    ResumeMusicStream(ufollegando);
                    ResumeMusicStream(abdu);
                }}
            if (IsKeyPressed(KEY_R))
                ReiniciarCinematica(&camara);

            if (IsKeyPressed(KEY_Q))
            {
                menuPrincipal = 1;
                cinematicaPausada = 0;
            }

            float luzcinematica = 5.0f;

            int luzambiental = GetShaderLocation(spotlight, "luzambiental");

            SetShaderValue(spotlight, luzambiental,
                &luzcinematica, SHADER_UNIFORM_FLOAT);
            UpdateMusicStream(pasos);
            UpdateMusicStream(fondo);
            UpdateMusicStream(ufollegando);
            UpdateMusicStream(abdu);
            if (!cinematicaPausada)
                ActualizarCinematica(&camara, delta);

            BeginDrawing();

                ClearBackground((Color){10, 15, 45, 255});

                BeginMode3D(camara);

                    DrawModel(casa, posicionCasa, 1.0f, WHITE);
                    DrawModel(ovni, posicionOvni, 1.0f, WHITE);

                EndMode3D();

                DrawText(
                    cinematicaPausada ? "PAUSADO" : "REPRODUCIENDO",
                    30, 25, 25,
                   WHITE
                );

                DrawText("P. Pausar/Reanudar",
                    30, GetScreenHeight() - 100, 20, WHITE);

                DrawText("R. Reiniciar cinematica",
                    30, GetScreenHeight() - 70, 20, WHITE);

                DrawText("Q. Volver al menu",
                    30, GetScreenHeight() - 40, 20, WHITE);

            EndDrawing();
        }
        else if (escenaprincipal == 1)
        {
            if (CantidadBalas(&pila)==0)
            {
                tiempoMensajeBalas=4.0;
                LiberarPila(&pila);
                InstanciarBala(&pila);
            }
            UpdateMusicStream(atmosfera);
            
            
            Vector2 mouse = GetMouseDelta();
            MouseControl(&camara,delta,mouse);
        
            //dibujar escena
            BeginDrawing();
                ClearBackground(BLACK);

                BeginMode3D(camara);
                //DibujarCara();   

                // Actualizar potencia de luz
                if (IsKeyDown(KEY_UP))
                    lightPower += 2.0f * delta;

                if (IsKeyDown(KEY_DOWN))
                    lightPower -= 2.0f * delta;

                if (lightPower < 0.0f)
                    lightPower = 0.0f;

                // Propiedades de iluminación
                Vector3 lightPos = { 0.0f, 6.5f, 3.5f };
                Vector3 lightDir = { 0.0f, -1.0f, 0.0f };

                float innerCutoff = cosf(40.5f * DEG2RAD);
                float outerCutoff = cosf(80.5f * DEG2RAD);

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
                i = 0;
                while (i < 3)
                {
                    Bala *cora = ObtenerBala(&corazones, i);
                    if (cora != NULL)
                    {
                        for (int j = 0; j < cora->bala.modelo.materialCount; j++)
                        {
                            cora->bala.modelo.materials[j].shader = spotlight;
                        }
                    }

                    i++;
                }

                // Detectar objeto seleccionado
                sele= DetectarColision(&camara, lista);
                if (sele.nombre != NULL && ((!ObjActual && strcmp(sele.nombre, "cara") != 0) || (ObjActual && strcmp(sele.nombre, "cara") == 0)))
                {
                    seleccionado = sele;
                }
                else
                {
                    // Con un objeto en la mano, solo permitimos iluminar el botón
                    if (sele.activo &&
                        (strcmp(sele.nombre, "botondisparo") == 0 || strcmp(sele.nombre, "cara"))  )
                    {
                        seleccionado = sele;
                    }
                    else
                    {
                        seleccionado = (Objeto){0};
                    }
                }
                
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&  turnoActual == jugador)
                {
                    if (ObjActual == NULL)
                    {
                        if (seleccionado.activo && seleccionado.nombre != NULL && strcmp(seleccionado.nombre, "escopeta") == 0 && !animando && !escopetaEnMano)
                        {
                            ObjActual = malloc(sizeof(Objeto));

                            if (ObjActual != NULL)
                            {
                                *ObjActual = seleccionado;
                                disparoProcesado = false;
                                escopetaEnMano = true;
                                agarrandoEscopeta = true;
                                animando = true;
                                tiempoanimacion = 0.0f;
                            }
                        }
                        if (seleccionado.activo && seleccionado.nombre != NULL && strcmp(seleccionado.nombre, "lupa") == 0 && !animando && !escopetaEnMano)
                        {
                            PlaySound(lupa);
                            Bala *bala = ObtenerBala(&pila, 0);
                            if (bala != NULL) bala->revelada = true;

                            // Modificar el objeto real de la lista, no la copia
                            Objeto *lupaObj = ObtenerObjeto(lista, "lupa");
                            if (lupaObj != NULL && lupaObj->activo)
                            {
                                lupaObj->activo = false;
                        
                                
                                UnloadModel(lupaObj->modelo);
                                lupaObj->modelo = (Model){0}; 
                            }
                        }
                    }

                    if (sele.activo && sele.nombre != NULL && strcmp(sele.nombre, "botondisparo") == 0 && !agarrandoEscopeta)
                    {
                        PlaySound(patito);
                            if(escopetaEnMano)
                        {
                            apuntandopropio = true;
                            animando = true;
                            tiempoanimacion = 0.0f;
                        }
                    }
                    if (sele.activo && sele.nombre != NULL && strcmp(sele.nombre, "cara") == 0 && escopetaEnMano && !agarrandoEscopeta)
                    {
                        agarrandoEscopeta = false;
                        apuntandocara = true;
                        animando = true;
                        tiempoanimacion = 0.0f;
                    }
                }
            int des;  
            bool ya=false;  
            // ANIMACIÓN DE RECOGER ESCOPETA
            if (agarrandoEscopeta)
            {
                if (!ya) {PlaySound(recarga); ya=true;}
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
                jugadorDisparoPropio = false;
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
                    DisparoEscena=true;
                    animando=false;
                    tiempoanimacion = duracionApuntarcara;
                    apuntandocara = false;
                }


            }

            // ANIMACIÓN DE APUNTARSE A SÍ MISMO
            else if (apuntandopropio)
            {
                jugadorDisparoPropio = true;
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

            DibujarModelos(lista, seleccionado, spotlight, locSeleccion,&corazones);

            Vector3 rotar = {0.0f, 1.0f, 0.0f};
            if (escopetaEnMano) rotar= (Vector3){0.0f, 1.0f, 0.0f};    

            if (apuntandopropio) rotar= (Vector3){1.0f, 1.0f, 0.0f};    

            if (apuntandocara) rotar = (Vector3){0.0f, 1.0f, 0.0f};    
                    
            if (ObjActual)
            DrawModelEx(
                    ObjActual->modelo,
                    posicionActual,
                    rotar,
                ObjActual->rotacion,
                    escalaEscopetaMano,
                    WHITE
                );

            if (DisparoEscena && !disparoProcesado )
            {
                timer += GetFrameTime();
                if (timer >= 1.0f)
                {
                    
                    Bala *bala = pop(&pila);
                    PlaySound(shell);
                    if (bala != NULL)
                    {
                        if (strcmp(bala->bala.nombre, "bala roja") == 0)
                        {
                            PlaySound(disparo);
                            if (jugadorDisparoPropio)
                            {
                                CaraFeliz();
                                
                                PlaySound(risa);
                                Bala *corazon =pop(&corazones);
                                if (corazon != NULL)
                                    {
                                        UnloadModel(corazon->bala.modelo);
                                        free(corazon);
                                    }
                            }
                            else {
                                CaraEnojada();
                                Bala *corazon =pop(&pccorazones);
                                if (corazon != NULL)
                                {
                                    UnloadModel(corazon->bala.modelo);
                                    free(corazon);
                                }
                            
                            }
                            CambiarTurno();
                        }
                        else
                        {
                            if (!jugadorDisparoPropio)
                            {
                                CaraFeliz();
                                CambiarTurno();
                            }
                            else CaraTriste();

                        }

                        UnloadModel(bala->bala.modelo);
                        free(bala);

                        
                        
                    }

                    RevisarVictoria(&corazones, &pccorazones);
                    
                    DisparoEscena = false;
                    disparoProcesado = true;
                    free(ObjActual);
                    ObjActual = NULL;
                    timer = 0.0f;
                    
                }
                Model nuevomodelo = CrearModeloCara();
                ReasignarModelo(lista, "cara", nuevomodelo);   
            }

            ActualizarIA(
                delta,
                &pila,
                &corazones,
                &pccorazones,
                lista
            );
            if (turnoActual == pc && estadoIA != IA_ESPERANDO &&estadoIA != IA_DECIDIENDO)
            {
                DrawModelEx(
                    modeloEscopetaIA,
                    posicionActualIA,
                    (Vector3){0.0f, 1.0f, 0.0f},
                    rotacionIA,
                    escalaEscopetaMano,
                    WHITE
                );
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
                        DrawModelEx(
                            bala->bala.modelo,
                            bala->bala.posicion,
                            bala->bala.ejeRotacion,
                            bala->bala.rotacion,
                            bala->bala.escala,
                            bala->revelada ? WHITE : BLACK
                        );
                    }

                    i++;
                }
                i=0;

                while (i < corazones.cantidad)
                {
                    Bala *corazon = ObtenerBala(&corazones, i);

                    if (corazon != NULL)
                    {
                        DibujarResplandorCorazon(corazon->bala.posicion);
                        DrawModelEx(
                            corazon->bala.modelo,
                            corazon->bala.posicion,
                            corazon->bala.ejeRotacion,
                            corazon->bala.rotacion,
                            corazon->bala.escala,
                            WHITE
                        );
                    }

                    i++;
                }
                i=0;
                while (i < pccorazones.cantidad)
                {
                    Bala *corazon = ObtenerBala(&pccorazones, i);

                    if (corazon != NULL)
                    {
                        DrawBoundingBox(corazon->bala.caja, RED);

                        DrawModelEx(
                            corazon->bala.modelo,
                            corazon->bala.posicion,
                            corazon->bala.ejeRotacion,
                            corazon->bala.rotacion,
                            corazon->bala.escala,
                            WHITE
                        );
                    }

                    i++;
                }

                DrawSphere(lightPos, 0.15f, YELLOW);
                
            EndMode3D();

            if (tiempoMensajeInicio < 4.0f)
                tiempoMensajeInicio += delta;
                
            if (tiempoMensajeInicio < 4.0f)
            {
                DrawText(
                    "INICIO DE LA PARTIDA",
                    470, 270,
                    25,
                    WHITE
                );
                DrawRectangle(
                    350, 250,
                    580, 150,
                    (Color){0, 0, 0, 220}
                );

                MensajeBalas();
            }

            if (tiempoMensajeBalas < 0.0f)
                tiempoMensajeBalas -= delta;

            if (tiempoMensajeBalas > 0.0f)
            {
                DrawRectangle(
                    350, 250,
                    580, 150,
                    (Color){0, 0, 0, 220}
                );

                MensajeBalas();
            }
            

            if (turnoActual == jugador)
            {
                DrawText("TURNO: JUGADOR", 20, 90, 25, GREEN);
            }
            else if (turnoActual == pc)
            {
                DrawText("TURNO: COMPUTADORA", 20, 90, 25, RED);
            }
            else
            {
                DrawText("FIN DEL JUEGO", 20, 90, 30, YELLOW);

                if (corazones.cantidad <= 0)
                    DrawText("GANA LA COMPUTADORA", 20, 130, 25, RED);
                else
                    DrawText("GANA EL JUGADOR", 20, 130, 25, GREEN);
            }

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
    }           
    LiberarPila(&pila);
    LiberarPila(&pccorazones);
    LiberarPila(&corazones);

    limpiarModelos(&lista);
    UnloadMusicStream(atmosfera);   
    UnloadShader(spotlight);
    CloseWindow();

    return 0;

}


void ReasignarModelo(ListaObjetos *lista, const char *nombre, Model nuevoModelo)
{
    Objeto *objeto = ObtenerObjeto(lista, nombre);
    if (objeto != NULL)
    {
        for (int i = 0; i < modeloCara.materialCount; i++)
            modeloCara.materials[i].shader = (Shader){0}; // evita liberar el spotlight
        UnloadModel(modeloCara);

        modeloCara = nuevoModelo;
        objeto->modelo = nuevoModelo;
    }
}
void DescargarModeloSeguro(Model *m)
{
    for (int i = 0; i < m->materialCount; i++)
        m->materials[i].shader = (Shader){0};
    UnloadModel(*m);
}
Objeto *ObtenerObjeto(ListaObjetos *lista, const char *nombre)
{
    while (lista != NULL)
    {
        if (lista->obj.nombre != NULL &&
            strcmp(lista->obj.nombre, nombre) == 0)
        {
            return &lista->obj;
        }

        lista = lista->sig;
    }

    return NULL;
}

void MensajeBalas(){
            DrawText(
                TextFormat("Balas rojas: %d", balasRojas),
                450, 325,
                25,
                RED
            );

            DrawText(
                TextFormat("Balas azules: %d", balasAzules),
                650, 325,
                25,
                SKYBLUE
            );
}

