// // #include "raylib.h"

// // int main(void) {
// //     const int width = 900;
// //     const int height = 600;

// //     InitWindow(width, height, "GPA Calculator - My_C_APP1");
// //     SetTargetFPS(60);

// //     Color bg = (Color){ 24, 24, 27, 255 };      // خلفية داكنة حديثة
// //     Color text = (Color){ 244, 244, 245, 255 };

// //     while (!WindowShouldClose()) {
// //         BeginDrawing();
// //         ClearBackground(bg);

// //         DrawText("Raylib is ready!", 340, 280, 24, text);

// //         EndDrawing();
// //     }

// //     CloseWindow();
// //     return 0;
// // }

// #include "raylib.h"
// #include "ui.h"

// int main(void) {
//     const int width  = 960;
//     const int height = 600;

//     SetConfigFlags(FLAG_MSAA_4X_HINT); // لتنعيم الحواف الدائرية والخطوط
//     InitWindow(width, height, "CS GPA Calculator");
//     SetTargetFPS(60);

//     AppUI ui;
//     ui_init(&ui);

//     while (!WindowShouldClose()) {
//         BeginDrawing();
//         ui_update_and_draw_welcome(&ui, width, height);
//         EndDrawing();
//     }

//     CloseWindow();
//     return 0;
// }

#include "raylib.h"
#include "ui.h"

int main(void) {
    const int width  = 420;
    const int height = 820;

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(width, height, "CS GPA Calculator");
    SetTargetFPS(60);

    AppUI ui;
    ui_init(&ui);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ui_update_and_draw_welcome(&ui, width, height);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}