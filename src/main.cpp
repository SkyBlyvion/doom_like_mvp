#include "raylib.h"
#include <cmath>

constexpr int screenWidth = 800;
constexpr int screenHeight = 600;

constexpr int mapWidth = 24;
constexpr int mapHeight = 24;

// Simple world map : 0 = vide, >0 = mur
static int worldMap[mapWidth][mapHeight] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

struct Player {
    double x;
    double y;
    double dirX;
    double dirY;
    double planeX;
    double planeY;
};

int main() {
    InitWindow(screenWidth, screenHeight, "Doom-like MVP (raycasting + raylib)");
    SetTargetFPS(60);

    // Position de départ, direction et "caméra"
    Player player{
        12.0, 12.0,   // position (au centre du carré vide)
        -1.0, 0.0,    // direction (vers la gauche sur la map)
        0.0, 0.66     // plan caméra (contrôle le FOV)
    };

    while (!WindowShouldClose()) {
        const double frameTime = GetFrameTime();
        const double moveSpeed = 5.0 * frameTime;
        const double rotSpeed  = 3.0 * frameTime;

        // Déplacement avant / arrière
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
            double newX = player.x + player.dirX * moveSpeed;
            double newY = player.y + player.dirY * moveSpeed;
            if (worldMap[(int)newX][(int)player.y] == 0) player.x = newX;
            if (worldMap[(int)player.x][(int)newY] == 0) player.y = newY;
        }
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
            double newX = player.x - player.dirX * moveSpeed;
            double newY = player.y - player.dirY * moveSpeed;
            if (worldMap[(int)newX][(int)player.y] == 0) player.x = newX;
            if (worldMap[(int)player.x][(int)newY] == 0) player.y = newY;
        }

        // Rotation droite
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
            double oldDirX = player.dirX;
            player.dirX = player.dirX * std::cos(-rotSpeed) - player.dirY * std::sin(-rotSpeed);
            player.dirY = oldDirX * std::sin(-rotSpeed) + player.dirY * std::cos(-rotSpeed);

            double oldPlaneX = player.planeX;
            player.planeX = player.planeX * std::cos(-rotSpeed) - player.planeY * std::sin(-rotSpeed);
            player.planeY = oldPlaneX * std::sin(-rotSpeed) + player.planeY * std::cos(-rotSpeed);
        }

        // Rotation gauche
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
            double oldDirX = player.dirX;
            player.dirX = player.dirX * std::cos(rotSpeed) - player.dirY * std::sin(rotSpeed);
            player.dirY = oldDirX * std::sin(rotSpeed) + player.dirY * std::cos(rotSpeed);

            double oldPlaneX = player.planeX;
            player.planeX = player.planeX * std::cos(rotSpeed) - player.planeY * std::sin(rotSpeed);
            player.planeY = oldPlaneX * std::sin(rotSpeed) + player.planeY * std::cos(rotSpeed);
        }

        BeginDrawing();
        ClearBackground(BLACK);

        // Ciel et sol simples
        DrawRectangle(0, 0, screenWidth, screenHeight / 2, DARKBLUE);
        DrawRectangle(0, screenHeight / 2, screenWidth, screenHeight / 2, DARKGRAY);

        // Boucle de raycasting : une colonne par pixel en X
        for (int x = 0; x < screenWidth; ++x) {
            double cameraX = 2.0 * x / double(screenWidth) - 1.0;
            double rayDirX = player.dirX + player.planeX * cameraX;
            double rayDirY = player.dirY + player.planeY * cameraX;

            int mapX = int(player.x);
            int mapY = int(player.y);

            double sideDistX;
            double sideDistY;

            double deltaDistX = (rayDirX == 0) ? 1e30 : std::abs(1.0 / rayDirX);
            double deltaDistY = (rayDirY == 0) ? 1e30 : std::abs(1.0 / rayDirY);
            double perpWallDist = 0.0;

            int stepX;
            int stepY;

            int hit = 0;
            int side = 0; // 0 = côté X, 1 = côté Y

            // Calcul du step et de la distance initiale à la première frontière
            if (rayDirX < 0) {
                stepX = -1;
                sideDistX = (player.x - mapX) * deltaDistX;
            } else {
                stepX = 1;
                sideDistX = (mapX + 1.0 - player.x) * deltaDistX;
            }
            if (rayDirY < 0) {
                stepY = -1;
                sideDistY = (player.y - mapY) * deltaDistY;
            } else {
                stepY = 1;
                sideDistY = (mapY + 1.0 - player.y) * deltaDistY;
            }

            // DDA : on avance case par case jusqu'à toucher un mur
            while (hit == 0) {
                if (sideDistX < sideDistY) {
                    sideDistX += deltaDistX;
                    mapX += stepX;
                    side = 0;
                } else {
                    sideDistY += deltaDistY;
                    mapY += stepY;
                    side = 1;
                }

                // Sécurité : si on sort de la map, on arrête ce rayon
                if (mapX < 0 || mapX >= mapWidth || mapY < 0 || mapY >= mapHeight) {
                    hit = 1;
                    break;
                }

                if (worldMap[mapX][mapY] > 0) hit = 1;
            }

            if (mapX < 0 || mapX >= mapWidth || mapY < 0 || mapY >= mapHeight) {
                continue;
            }

            // Distance perpendiculaire à la paroi (évite le fisheye)
            if (side == 0) {
                perpWallDist = (mapX - player.x + (1 - stepX) / 2.0) / rayDirX;
            } else {
                perpWallDist = (mapY - player.y + (1 - stepY) / 2.0) / rayDirY;
            }

            if (perpWallDist <= 0) continue;

            // Hauteur de la colonne à dessiner
            int lineHeight = int(screenHeight / perpWallDist);

            int drawStart = -lineHeight / 2 + screenHeight / 2;
            if (drawStart < 0) drawStart = 0;
            int drawEnd = lineHeight / 2 + screenHeight / 2;
            if (drawEnd >= screenHeight) drawEnd = screenHeight - 1;

            // Couleur en fonction du type de mur
            Color color = WHITE;
            int tileType = worldMap[mapX][mapY];
            switch (tileType) {
                case 1: color = RED; break;
                default: color = WHITE; break;
            }
            // Faces "côté Y" un peu plus sombres pour donner du relief
            if (side == 1) {
                color.r = (unsigned char)(color.r * 0.7f);
                color.g = (unsigned char)(color.g * 0.7f);
                color.b = (unsigned char)(color.b * 0.7f);
            }

            DrawLine(x, drawStart, x, drawEnd, color);
        }

        DrawText("W/S ou Up/Down pour avancer/reculer, A/D ou Left/Right pour tourner, ESC pour quitter",
                 10, 10, 18, YELLOW);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
