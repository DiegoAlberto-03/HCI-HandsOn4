#include "raylib.h"
#include <cmath>

constexpr float PI_F = 3.14159265358979323846f;
static const Color FONDO = {15, 23, 38, 255};
static const Color PANEL = {24, 37, 55, 255};
static const Color TEXTO = {225, 235, 248, 255};
static const Color CIAN = {56, 189, 248, 255};
static const Color AMBAR = {251, 191, 36, 255};
static const Color VERDE = {74, 222, 128, 255};

float EaseInOutSine(float u) {
    return 0.5f * (1.0f - std::cos(PI_F * u));
}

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
    distancia = std::fmax(6.0f, std::fmin(42.0f, distancia - GetMouseWheelMove() * 1.4f));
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
    const int W = 1200, H = 720;
    InitWindow(W, H, "Hands-on 4 | Cinematica 3D");
    SetTargetFPS(60);
    Camera3D camara = {};
    camara.target = {0.0f, 1.0f, 0.0f};
    camara.up = {0.0f, 1.0f, 0.0f};
    camara.fovy = 45.0f;
    camara.projection = CAMERA_PERSPECTIVE;
    float yaw = 0.22f, pitch = 0.53f, distancia = 25.0f;
    float tiempo = 0.0f;
    bool pausa = false, easing = false;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_SPACE)) pausa = !pausa;
        if (IsKeyPressed(KEY_R)) tiempo = 0.0f;
        if (IsKeyPressed(KEY_E)) easing = !easing;
        if (IsKeyPressed(KEY_C)) { yaw = 0.22f; pitch = 0.53f; distancia = 25.0f; }
        if (!pausa) tiempo += GetFrameTime();
        ActualizarCamara(camara, yaw, pitch, distancia);

        // 1. Movimiento lineal de ida y vuelta. Periodo completo: 6 s.
        // Sin easing: rapidez constante en cada tramo (6/3 = 2 u/s).
        float faseLineal = std::fmod(tiempo, 6.0f) / 3.0f;
        float u = (faseLineal <= 1.0f) ? faseLineal : 2.0f - faseLineal;
        float avance = easing ? EaseInOutSine(u) : u;
        Vector3 lineal = {-6.0f, 1.0f, -3.0f + 6.0f * avance};

        // 2. Movimiento armonico simple, equivalente a easing sinusoidal.
        // A = 1.5 u; T = 4 s; omega = 2*pi/T.
        float faseOsc = std::fmod(tiempo, 4.0f) / 4.0f;
        float amplitud = 1.5f;
        float omegaOsc = 2.0f * PI_F / 4.0f;
        float y = 2.25f + amplitud * std::sin(2.0f * PI_F * faseOsc);
        float velocidadY = amplitud * omegaOsc * std::cos(2.0f * PI_F * faseOsc);
        Vector3 oscilatorio = {0.0f, y, 0.0f};

        // 3. Movimiento circular uniforme. Radio = 2.4 u; T = 7 s.
        Vector3 centro = {6.0f, 1.1f, 0.0f};
        float radio = 2.4f;
        float omegaOrb = 2.0f * PI_F / 7.0f;
        float theta = std::fmod(tiempo, 7.0f) * omegaOrb;
        Vector3 orbital = {centro.x + radio * std::cos(theta), centro.y,
                           centro.z + radio * std::sin(theta)};

        BeginDrawing();
        ClearBackground(FONDO);
        BeginMode3D(camara);
            DrawGrid(22, 1.0f);
            DrawLine3D({0, 0.025f, 0}, {10, 0.025f, 0}, RED);
            DrawLine3D({0, 0, 0}, {0, 4.6f, 0}, GREEN);
            DrawLine3D({0, 0.025f, 0}, {0, 0.025f, 8}, BLUE);

            DrawLine3D({-6, 1, -3}, {-6, 1, 3}, CIAN);
            DrawCubeWires({-6, 1, -3}, 1.1f, 1.1f, 1.1f, Fade(CIAN, 0.45f));
            DrawCubeWires({-6, 1, 3}, 1.1f, 1.1f, 1.1f, Fade(CIAN, 0.45f));
            DrawCube(lineal, 1.1f, 1.1f, 1.1f, CIAN);
            DrawCubeWires(lineal, 1.1f, 1.1f, 1.1f, DARKBLUE);

            DrawLine3D({0, 0.75f, 0}, {0, 3.75f, 0}, AMBAR);
            DrawSphereWires({0, 0.75f, 0}, 0.55f, 10, 12, Fade(AMBAR, 0.4f));
            DrawSphereWires({0, 3.75f, 0}, 0.55f, 10, 12, Fade(AMBAR, 0.4f));
            DrawLine3D({-0.75f, 2.25f, 0}, {0.75f, 2.25f, 0}, WHITE);
            DrawSphere(oscilatorio, 0.55f, AMBAR);
            DrawSphereWires(oscilatorio, 0.55f, 10, 14, BROWN);

            for (int i = 0; i < 96; ++i) {
                float a = 2.0f * PI_F * i / 96.0f;
                float b = 2.0f * PI_F * (i + 1) / 96.0f;
                DrawLine3D({centro.x + radio * std::cos(a), centro.y, centro.z + radio * std::sin(a)},
                           {centro.x + radio * std::cos(b), centro.y, centro.z + radio * std::sin(b)}, VERDE);
            }
            DrawSphere(centro, 0.65f, AMBAR);
            DrawLine3D(centro, orbital, WHITE);
            DrawCube(orbital, 0.8f, 0.8f, 0.8f, VERDE);
            DrawCubeWires(orbital, 0.8f, 0.8f, 0.8f, DARKGREEN);
        EndMode3D();

        Vector2 a = GetWorldToScreen({-6, 3.0f, 0}, camara);
        Vector2 b = GetWorldToScreen({0, 4.7f, 0}, camara);
        Vector2 c = GetWorldToScreen({6, 3.0f, 0}, camara);
        DrawText("LINEAL", (int)a.x - 30, (int)a.y, 18, CIAN);
        DrawText("OSCILATORIO", (int)b.x - 65, (int)b.y, 18, AMBAR);
        DrawText("ORBITAL", (int)c.x - 42, (int)c.y, 18, VERDE);

        DrawRectangle(0, 0, W, 92, FONDO);
        DrawText("TUTORIAL 2 | CINEMATICA 3D", 24, 16, 30, TEXTO);
        DrawText("C++ / raylib  -  Trayectorias, tiempo, easing y fmod", 25, 54, 19, LIGHTGRAY);
        DrawText(pausa ? "PAUSA" : "EN EJECUCION", 1010, 22, 19, pausa ? AMBAR : VERDE);
        PanelInfo(24, H - 136, 376, CIAN, "01  Movimiento lineal", "z = -3 + 6 * avance",
                  TextFormat("z = %.2f | easing: %s", lineal.z, easing ? "SI" : "NO"));
        PanelInfo(412, H - 136, 376, AMBAR, "02  Movimiento oscilatorio", "y = y0 + A * sin(omega * t)",
                  TextFormat("y = %.2f | vy = %.2f u/s", y, velocidadY));
        PanelInfo(800, H - 136, 376, VERDE, "03  Movimiento orbital", "x = cx + r*cos(a); z = cz + r*sin(a)",
                  TextFormat("r = %.1f | angulo = %.1f grados", radio, theta * 180.0f / PI_F));
        DrawRectangle(0, H - 40, W, 40, FONDO);
        DrawText("Flechas / clic derecho: camara | Rueda: zoom | ESPACIO: pausa | R: reiniciar | C: vista | E: easing", 24, H - 28, 16, LIGHTGRAY);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
