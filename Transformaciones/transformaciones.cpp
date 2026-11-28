#include "raylib.h"
#include <cmath>

constexpr float PI_F = 3.14159265358979323846f;
static const Color FONDO = {15, 23, 38, 255};
static const Color PANEL = {24, 37, 55, 255};
static const Color TEXTO = {225, 235, 248, 255};
static const Color CIAN = {56, 189, 248, 255};
static const Color AMBAR = {251, 191, 36, 255};
static const Color VERDE = {74, 222, 128, 255};

void ActualizarCamara(Camera3D &camara, float &yaw, float &pitch, float &distancia) {
    float dt = GetFrameTime();
    if (IsKeyDown(KEY_LEFT)) yaw -= dt;
    if (IsKeyDown(KEY_RIGHT)) yaw += dt;
    if (IsKeyDown(KEY_UP)) pitch += dt;
    if (IsKeyDown(KEY_DOWN)) pitch -= dt;
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        Vector2 delta = GetMouseDelta();
        yaw -= delta.x * 0.006f;
        pitch += delta.y * 0.006f;
    }
    pitch = std::fmax(0.10f, std::fmin(1.45f, pitch));
    distancia = std::fmax(6.0f, std::fmin(40.0f, distancia - GetMouseWheelMove() * 1.4f));
    camara.position = {camara.target.x + distancia * std::cos(pitch) * std::sin(yaw),
                       camara.target.y + distancia * std::sin(pitch),
                       camara.target.z + distancia * std::cos(pitch) * std::cos(yaw)};
}

void PanelInfo(int x, int y, int ancho, Color color, const char *titulo,
               const char *formula, const char *valor) {
    DrawRectangle(x, y, ancho, 88, PANEL);
    DrawRectangle(x, y, 4, 88, color);
    DrawText(titulo, x + 13, y + 10, 20, color);
    DrawText(formula, x + 13, y + 38, 17, TEXTO);
    DrawText(valor, x + 13, y + 62, 16, LIGHTGRAY);
}

int main() {
    const int W = 1200, H = 760;
    InitWindow(W, H, "Hands-on 4 | Transformaciones 3D");
    SetTargetFPS(60);

    Camera3D camara = {};
    camara.target = {0.0f, 1.0f, 0.0f};
    camara.up = {0.0f, 1.0f, 0.0f};
    camara.fovy = 45.0f;
    camara.projection = CAMERA_PERSPECTIVE;
    float yaw = 0.30f, pitch = 0.50f, distancia = 22.0f;
    float tiempo = 0.0f;
    bool pausa = false;

    // Prisma rectangular: su asimetria permite apreciar la rotacion.
    Model prisma = LoadModelFromMesh(GenMeshCube(2.1f, 1.4f, 0.85f));

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_SPACE)) pausa = !pausa;
        if (IsKeyPressed(KEY_R)) tiempo = 0.0f;
        if (IsKeyPressed(KEY_C)) { yaw = 0.30f; pitch = 0.50f; distancia = 22.0f; }
        if (!pausa) tiempo += GetFrameTime();
        ActualizarCamara(camara, yaw, pitch, distancia);

        // 1. Translacion: p' = p + d. Solo cambia la posicion.
        Vector3 origen = {-5.0f, 1.0f, 0.0f};
        float dz = 2.5f * std::sin(tiempo);
        Vector3 posicion = {origen.x, origen.y, origen.z + dz};

        // 2. Rotacion: giro alrededor del eje Y, en grados.
        float angulo = std::fmod(45.0f * tiempo, 360.0f);
        Vector3 centro = {0.0f, 1.0f, 0.0f};

        // 3. Escalamiento uniforme: radio' = s * radio.
        float radio = 0.85f;
        float escala = 1.0f + 0.45f * std::sin(1.4f * tiempo);
        float radioEscalado = radio * escala;
        Vector3 centroEsfera = {5.0f, 1.5f, 0.0f};

        BeginDrawing();
        ClearBackground(FONDO);
        BeginMode3D(camara);
            DrawGrid(20, 1.0f);
            DrawLine3D({0, 0.03f, 0}, {9, 0.03f, 0}, RED);
            DrawLine3D({0, 0, 0}, {0, 4, 0}, GREEN);
            DrawLine3D({0, 0.03f, 0}, {0, 0.03f, 8}, BLUE);

            // Translacion: trayectoria, posicion inicial y cubo desplazado.
            DrawLine3D({-5, 0.04f, -2.5f}, {-5, 0.04f, 2.5f}, CIAN);
            DrawCubeWires(origen, 1.3f, 1.3f, 1.3f, Fade(CIAN, 0.55f));
            DrawCube(posicion, 1.3f, 1.3f, 1.3f, CIAN);
            DrawCubeWires(posicion, 1.3f, 1.3f, 1.3f, DARKBLUE);
            DrawLine3D(origen, posicion, WHITE);

            // Rotacion: prisma y eje vertical que permanece fijo.
            DrawModelWiresEx(prisma, centro, {0, 1, 0}, 0.0f, {1, 1, 1}, Fade(AMBAR, 0.35f));
            DrawModelEx(prisma, centro, {0, 1, 0}, angulo, {1, 1, 1}, AMBAR);
            DrawModelWiresEx(prisma, centro, {0, 1, 0}, angulo, {1, 1, 1}, BROWN);
            DrawLine3D({0, 0, 0}, {0, 3.4f, 0}, AMBAR);

            // Escalamiento: esfera original de referencia y esfera escalada.
            DrawSphereWires(centroEsfera, radio, 12, 16, WHITE);
            DrawSphere(centroEsfera, radioEscalado, Fade(VERDE, 0.80f));
            DrawSphereWires(centroEsfera, radioEscalado, 12, 16, DARKGREEN);
            DrawSphere(centroEsfera, 0.045f, WHITE);
        EndMode3D();

        Vector2 a = GetWorldToScreen({-5, 3.0f, 0}, camara);
        Vector2 b = GetWorldToScreen({0, 3.65f, 0}, camara);
        Vector2 c = GetWorldToScreen({5, 3.2f, 0}, camara);
        DrawText("TRANSLACION", (int)a.x - 65, (int)a.y, 18, CIAN);
        DrawText("ROTACION", (int)b.x - 48, (int)b.y, 18, AMBAR);
        DrawText("ESCALAMIENTO", (int)c.x - 70, (int)c.y, 18, VERDE);

        DrawRectangle(0, 0, W, 92, FONDO);
        DrawText("TUTORIAL 1 | TRANSFORMACIONES 3D", 24, 16, 30, TEXTO);
        DrawText("C++ / raylib  -  Posicion, orientacion y dimensiones", 25, 54, 19, LIGHTGRAY);
        DrawText(pausa ? "PAUSA" : "EN EJECUCION", 1010, 22, 19, pausa ? AMBAR : VERDE);
        PanelInfo(24, H - 136, 376, CIAN, "01  Translacion", "p' = p + d", TextFormat("dz = %.2f u", dz));
        PanelInfo(412, H - 136, 376, AMBAR, "02  Rotacion", "theta = 45 * t (eje Y)", TextFormat("Angulo = %.1f grados", angulo));
        PanelInfo(800, H - 136, 376, VERDE, "03  Escalamiento", "r' = s * r", TextFormat("Factor s = %.2f | radio = %.2f", escala, radioEscalado));
        DrawText("Flechas / clic derecho + mouse: camara   |   Rueda: zoom   |   ESPACIO: pausa   |   R: reiniciar   |   C: vista inicial", 24, H - 31, 16, LIGHTGRAY);
        EndDrawing();
    }
    UnloadModel(prisma);
    CloseWindow();
    return 0;
}
