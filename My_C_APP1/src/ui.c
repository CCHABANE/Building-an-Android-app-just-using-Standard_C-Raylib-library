// // // #include "ui.h"
// // // #include <math.h>

// // // static Color lerp_color(Color a, Color b, float t) {
// // //     return (Color){
// // //         (unsigned char)(a.r + (b.r - a.r) * t),
// // //         (unsigned char)(a.g + (b.g - a.g) * t),
// // //         (unsigned char)(a.b + (b.b - a.b) * t),
// // //         (unsigned char)(a.a + (b.a - a.a) * t)
// // //     };
// // // }

// // // void ui_init(AppUI *ui) {
// // //     ui->selected_year = YEAR_NONE;
// // //     ui->accent = (Color){ 148, 163, 184, 255 }; // رمادي هادئ قبل الاختيار
// // //     for (int i = 0; i < 3; i++) ui->hover[i] = 0.0f;
// // // }

// // // static void draw_subtle_grid(int w, int h, Color dot_color) {
// // //     const int step = 36;
// // //     for (int y = step / 2; y < h; y += step) {
// // //         for (int x = step / 2; x < w; x += step) {
// // //             DrawPixel(x, y, dot_color);
// // //         }
// // //     }
// // // }

// // // void ui_update_and_draw_welcome(AppUI *ui, int screen_w, int screen_h) {
// // //     // لوحة الألوان
// // //     const Color bg          = { 14, 16, 21, 255 };
// // //     const Color card_base   = { 22, 25, 33, 255 };
// // //     const Color text_main   = { 241, 245, 249, 255 };
// // //     const Color text_muted  = { 148, 163, 184, 255 };
// // //     const Color border_idle = { 45, 51, 66, 255 };

// // //     const Color year_colors[3] = {
// // //         { 229, 72,  77,  255 }, // L1 - أحمر
// // //         { 59,  130, 246, 255 }, // L2 - أزرق
// // //         { 34,  197, 94,  255 }  // L3 - أخضر
// // //     };
// // //     const char *badges[3]    = { "L1", "L2", "L3" };
// // //     const char *titles[3]    = { "Licence 1", "Licence 2", "Licence 3" };
// // //     const char *subtitles[3] = { "1st Year CS", "2nd Year CS", "3rd Year CS" };

// // //     // 1. الخلفية + شبكة النقاط
// // //     ClearBackground(bg);
// // //     draw_subtle_grid(screen_w, screen_h, (Color){ 40, 45, 58, 180 });

// // //     // 2. العنوان العلوي
// // //     const char *header = "CS GPA CALCULATOR";
// // //     int header_size = 34;
// // //     int header_w = MeasureText(header, header_size);
// // //     int header_x = (screen_w - header_w) / 2;
// // //     int header_y = 75;

// // //     DrawText(header, header_x, header_y, header_size, text_main);

// // //     // شريط مضيء رفيع تحت العنوان يتلون حسب السنة
// // //     DrawRectangleRounded(
// // //         (Rectangle){ (float)(screen_w / 2 - 48), (float)(header_y + 46), 96, 4 },
// // //         1.0f, 8, ui->accent
// // //     );

// // //     // 3. نص التوجيه
// // //     const char *prompt = "Select your academic year";
// // //     int prompt_size = 22;
// // //     int prompt_w = MeasureText(prompt, prompt_size);
// // //     DrawText(prompt, (screen_w - prompt_w) / 2, 195, prompt_size, text_muted);

// // //     // 4. رسم البطاقات الثلاث
// // //     const float card_w = 220.0f;
// // //     const float card_h = 240.0f;
// // //     const float gap    = 28.0f;
// // //     const float total_w = card_w * 3.0f + gap * 2.0f;
// // //     const float start_x = ((float)screen_w - total_w) / 2.0f;
// // //     const float base_y  = 255.0f;

// // //     Vector2 mouse = GetMousePosition();
// // //     bool any_hover = false;

// // //     for (int i = 0; i < 3; i++) {
// // //         Rectangle rect = { start_x + i * (card_w + gap), base_y, card_w, card_h };
// // //         bool is_hovered = CheckCollisionPointRec(mouse, rect);
// // //         bool is_selected = (ui->selected_year == (AcademicYear)(i + 1));

// // //         if (is_hovered) any_hover = true;

// // //         // تحديث الحركة الناعمة للبطاقة
// // //         float target = (is_hovered || is_selected) ? 1.0f : 0.0f;
// // //         ui->hover[i] += (target - ui->hover[i]) * GetFrameTime() * 10.0f;
// // //         float t = ui->hover[i];

// // //         // رفع البطاقة قليلاً للأعلى عند التمرير
// // //         rect.y -= t * 8.0f;

// // //         // تفاعل النقر
// // //         if (is_hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
// // //             ui->selected_year = (AcademicYear)(i + 1);
// // //             ui->accent = year_colors[i];
// // //         }

// // //         // خلفية وحدود البطاقة
// // //         Color tint_bg = lerp_color(card_base, year_colors[i], t * 0.14f);
// // //         Color border  = lerp_color(border_idle, year_colors[i], t);

// // //         DrawRectangleRounded(rect, 0.09f, 16, tint_bg);
// // //         DrawRectangleRoundedLinesEx(rect, 0.09f, 16, is_selected ? 2.5f : 1.5f, border);

// // //         // دائرة/شارة السنة في أعلى البطاقة (L1 / L2 / L3)
// // //         float circle_x = rect.x + rect.width / 2.0f;
// // //         float circle_y = rect.y + 78.0f;
// // //         DrawCircle((int)circle_x, (int)circle_y, 34.0f, Fade(year_colors[i], 0.18f + t * 0.12f));
// // //         DrawCircleLines((int)circle_x, (int)circle_y, 34.0f, year_colors[i]);

// // //         int badge_w = MeasureText(badges[i], 28);
// // //         DrawText(badges[i], (int)(circle_x - badge_w / 2.0f), (int)(circle_y - 14.0f), 28, year_colors[i]);

// // //         // عنوان البطاقة
// // //         int title_w = MeasureText(titles[i], 24);
// // //         DrawText(titles[i], (int)(rect.x + (rect.width - title_w) / 2.0f), (int)(rect.y + 142.0f), 24, text_main);

// // //         // وصف صغير
// // //         int sub_w = MeasureText(subtitles[i], 16);
// // //         DrawText(subtitles[i], (int)(rect.x + (rect.width - sub_w) / 2.0f), (int)(rect.y + 178.0f), 16, text_muted);
// // //     }

// // //     SetMouseCursor(any_hover ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);
// // // }

// // #include "ui.h"

// // static Color lerp_color(Color a, Color b, float t) {
// //     return (Color){
// //         (unsigned char)(a.r + (b.r - a.r) * t),
// //         (unsigned char)(a.g + (b.g - a.g) * t),
// //         (unsigned char)(a.b + (b.b - a.b) * t),
// //         (unsigned char)(a.a + (b.a - a.a) * t)
// //     };
// // }

// // void ui_init(AppUI *ui) {
// //     ui->selected_year = YEAR_NONE;
// //     ui->accent = (Color){ 148, 163, 184, 255 };
// //     for (int i = 0; i < 3; i++) ui->hover[i] = 0.0f;
// // }

// // static void draw_subtle_grid(int w, int h, Color dot_color) {
// //     const int step = 32;
// //     for (int y = step / 2; y < h; y += step) {
// //         for (int x = step / 2; x < w; x += step) {
// //             DrawPixel(x, y, dot_color);
// //         }
// //     }
// // }

// // void ui_update_and_draw_welcome(AppUI *ui, int screen_w, int screen_h) {
// //     // لوحة الألوان
// //     const Color bg          = { 14, 16, 21, 255 };
// //     const Color card_base   = { 22, 25, 33, 255 };
// //     const Color text_main   = { 241, 245, 249, 255 };
// //     const Color text_muted  = { 148, 163, 184, 255 };
// //     const Color border_idle = { 45, 51, 66, 255 };

// //     const Color year_colors[3] = {
// //         { 229, 72,  77,  255 }, // L1 - أحمر
// //         { 59,  130, 246, 255 }, // L2 - أزرق
// //         { 34,  197, 94,  255 }  // L3 - أخضر
// //     };
// //     const char *badges[3]    = { "L1", "L2", "L3" };
// //     const char *titles[3]    = { "Licence 1", "Licence 2", "Licence 3" };
// //     const char *subtitles[3] = { "1st Year CS", "2nd Year CS", "3rd Year CS" };

// //     // 1. الخلفية + شبكة النقاط
// //     ClearBackground(bg);
// //     draw_subtle_grid(screen_w, screen_h, (Color){ 40, 45, 58, 170 });

// //     // 2. العنوان العلوي
// //     const char *header = "CS GPA CALCULATOR";
// //     int header_size = 24;
// //     int header_w = MeasureText(header, header_size);
// //     int header_x = (screen_w - header_w) / 2;
// //     int header_y = 68;

// //     DrawText(header, header_x, header_y, header_size, text_main);

// //     // شريط مضيء رفيع تحت العنوان يتلون حسب السنة
// //     DrawRectangleRounded(
// //         (Rectangle){ (float)(screen_w / 2 - 40), (float)(header_y + 36), 80, 4 },
// //         1.0f, 8, ui->accent
// //     );

// //     // 3. نص التوجيه
// //     const char *prompt = "Select your academic year";
// //     int prompt_size = 18;
// //     int prompt_w = MeasureText(prompt, prompt_size);
// //     DrawText(prompt, (screen_w - prompt_w) / 2, 165, prompt_size, text_muted);

// //     // 4. رسم البطاقات المستطيلة فوق بعضها (أسلوب الهاتف)
// //     const float margin_x = 28.0f;
// //     const float card_w   = (float)screen_w - margin_x * 2.0f;
// //     const float card_h   = 104.0f;
// //     const float gap      = 18.0f;
// //     const float start_y  = 225.0f;

// //     Vector2 mouse = GetMousePosition();
// //     bool any_hover = false;

// //     for (int i = 0; i < 3; i++) {
// //         Rectangle rect = { margin_x, start_y + i * (card_h + gap), card_w, card_h };
// //         bool is_hovered = CheckCollisionPointRec(mouse, rect);
// //         bool is_selected = (ui->selected_year == (AcademicYear)(i + 1));

// //         if (is_hovered) any_hover = true;

// //         // تحديث الحركة الناعمة
// //         float target = (is_hovered || is_selected) ? 1.0f : 0.0f;
// //         ui->hover[i] += (target - ui->hover[i]) * GetFrameTime() * 10.0f;
// //         float t = ui->hover[i];

// //         // إزاحة بسيطة جداً لليمين عند التمرير
// //         rect.x += t * 4.0f;

// //         // تفاعل النقر
// //         if (is_hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
// //             ui->selected_year = (AcademicYear)(i + 1);
// //             ui->accent = year_colors[i];
// //         }

// //         // خلفية وحدود المستطيل
// //         Color tint_bg = lerp_color(card_base, year_colors[i], t * 0.14f);
// //         Color border  = lerp_color(border_idle, year_colors[i], t);

// //         DrawRectangleRounded(rect, 0.18f, 16, tint_bg);
// //         DrawRectangleRoundedLinesEx(rect, 0.18f, 16, is_selected ? 2.5f : 1.5f, border);

// //         // المساحة المتساوية على أقصى اليسار (مربع L1 / L2 / L3)
// //         float box_size = 72.0f;
// //         float pad = (card_h - box_size) / 2.0f;
// //         Rectangle badge_box = { rect.x + pad, rect.y + pad, box_size, box_size };

// //         DrawRectangleRounded(badge_box, 0.22f, 12, Fade(year_colors[i], 0.16f + t * 0.12f));
// //         DrawRectangleRoundedLinesEx(badge_box, 0.22f, 12, 1.5f, Fade(year_colors[i], 0.65f + t * 0.35f));

// //         int badge_size = 26;
// //         int badge_w = MeasureText(badges[i], badge_size);
// //         DrawText(
// //             badges[i],
// //             (int)(badge_box.x + (badge_box.width - badge_w) / 2.0f),
// //             (int)(badge_box.y + (badge_box.height - badge_size) / 2.0f),
// //             badge_size,
// //             year_colors[i]
// //         );

// //         // النص محاذى لليسار بجانب المربع (أسلوب تطبيقات الهاتف)
// //         float text_x = badge_box.x + badge_box.width + 20.0f;
// //         DrawText(titles[i], (int)text_x, (int)(rect.y + 28.0f), 22, text_main);
// //         DrawText(subtitles[i], (int)text_x, (int)(rect.y + 58.0f), 15, text_muted);

// //         // سهم صغير على أقصى اليمين
// //         const char *arrow = ">";
// //         DrawText(
// //             arrow,
// //             (int)(rect.x + rect.width - 28.0f),
// //             (int)(rect.y + (card_h - 22.0f) / 2.0f),
// //             22,
// //             lerp_color(text_muted, year_colors[i], t)
// //         );
// //     }

// //     SetMouseCursor(any_hover ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);
// // }

// #include "ui.h"

// static Color lerp_color(Color a, Color b, float t) {
//     return (Color){
//         (unsigned char)(a.r + (b.r - a.r) * t),
//         (unsigned char)(a.g + (b.g - a.g) * t),
//         (unsigned char)(a.b + (b.b - a.b) * t),
//         (unsigned char)(a.a + (b.a - a.a) * t)
//     };
// }

// void ui_init(AppUI *ui) {
//     ui->selected_year = YEAR_NONE;
//     ui->selected_semester = 0;
//     ui->accent = (Color){ 148, 163, 184, 255 };
//     ui->sem_anim = 0.0f;
//     for (int i = 0; i < 3; i++) ui->hover[i] = 0.0f;
//     for (int i = 0; i < 2; i++) ui->sem_hover[i] = 0.0f;
// }

// static void draw_subtle_grid(int w, int h, Color dot_color) {
//     const int step = 32;
//     for (int y = step / 2; y < h; y += step) {
//         for (int x = step / 2; x < w; x += step) {
//             DrawPixel(x, y, dot_color);
//         }
//     }
// }

// // دالة عامة قابلة لإعادة الاستخدام لجميع السنوات (تتغير فقط بالمكان واللون)
// // دالة عامة قابلة لإعادة الاستخدام لجميع السنوات (تتغير فقط بالمكان واللون)
// static bool draw_semester_picker(AppUI *ui, Rectangle parent_rect, Color year_color) {
//     const Color container_bg = { 18, 21, 28, 255 };
//     const Color box_idle     = { 24, 29, 38, 255 };

//     // حركة ظهور ناعمة عند فتح الاختيار
//     ui->sem_anim += (1.0f - ui->sem_anim) * GetFrameTime() * 12.0f;
//     float a = ui->sem_anim;

//     // مستطيل أصغر عرضاً وطولاً بقليل من البطاقة الأصلية
//     float shrink_x = 18.0f + (1.0f - a) * 14.0f;
//     float shrink_y = 10.0f + (1.0f - a) * 8.0f;
//     Rectangle outer = {
//         parent_rect.x + shrink_x,
//         parent_rect.y + shrink_y,
//         parent_rect.width  - shrink_x * 2.0f,
//         parent_rect.height - shrink_y * 2.0f
//     };

//     DrawRectangleRounded(outer, 0.20f, 16, Fade(container_bg, a));
//     DrawRectangleRoundedLinesEx(outer, 0.20f, 16, 2.0f, Fade(year_color, 0.85f * a));

//     // تقسيم المستطيل الداخلي إلى مربعين: S1 على اليسار و S2 على اليمين
//     const float pad = 10.0f;
//     const float gap = 12.0f;
//     const float btn_w = (outer.width - pad * 2.0f - gap) / 2.0f;
//     const float btn_h = outer.height - pad * 2.0f;

//     const char *labels[2] = { "S1", "S2" };
//     Vector2 mouse = GetMousePosition();
//     bool any_hover = false;

//     for (int s = 0; s < 2; s++) {
//         Rectangle btn = {
//             outer.x + pad + s * (btn_w + gap),
//             outer.y + pad,
//             btn_w,
//             btn_h
//         };

//         bool is_hovered  = CheckCollisionPointRec(mouse, btn);
//         bool is_selected = (ui->selected_semester == s + 1);
//         if (is_hovered) any_hover = true;

//         float target = (is_hovered || is_selected) ? 1.0f : 0.0f;
//         ui->sem_hover[s] += (target - ui->sem_hover[s]) * GetFrameTime() * 12.0f;
//         float t = ui->sem_hover[s];

//         if (is_hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//             ui->selected_semester = s + 1;
//         }

//         Color fill   = lerp_color(box_idle, year_color, 0.14f + t * 0.20f);
//         Color border = lerp_color(Fade(year_color, 0.55f), year_color, t);

//         DrawRectangleRounded(btn, 0.22f, 12, Fade(fill, a));
//         DrawRectangleRoundedLinesEx(btn, 0.22f, 12, is_selected ? 2.5f : 1.5f, Fade(border, a));

//         int font_size = 24;
//         int tw = MeasureText(labels[s], font_size);
//         DrawText(
//             labels[s],
//             (int)(btn.x + (btn.width - tw) / 2.0f),
//             (int)(btn.y + (btn.height - font_size) / 2.0f),
//             font_size,
//             Fade(year_color, a)
//         );
//     }

//     return any_hover;
// }

// void ui_update_and_draw_welcome(AppUI *ui, int screen_w, int screen_h) {
//     // لوحة الألوان
//     const Color bg          = { 14, 16, 21, 255 };
//     const Color card_base   = { 22, 25, 33, 255 };
//     const Color text_main   = { 241, 245, 249, 255 };
//     const Color text_muted  = { 148, 163, 184, 255 };
//     const Color border_idle = { 45, 51, 66, 255 };

//     const Color year_colors[3] = {
//         { 229, 72,  77,  255 }, // L1 - أحمر
//         { 59,  130, 246, 255 }, // L2 - أزرق
//         { 34,  197, 94,  255 }  // L3 - أخضر
//     };
//     const char *badges[3]    = { "L1", "L2", "L3" };
//     const char *titles[3]    = { "Licence 1", "Licence 2", "Licence 3" };
//     const char *subtitles[3] = { "1st Year CS", "2nd Year CS", "3rd Year CS" };

//     // 1. الخلفية + شبكة النقاط
//     ClearBackground(bg);
//     draw_subtle_grid(screen_w, screen_h, (Color){ 40, 45, 58, 170 });

//     // 2. العنوان العلوي
//     const char *header = "CS GPA CALCULATOR";
//     int header_size = 24;
//     int header_w = MeasureText(header, header_size);
//     int header_x = (screen_w - header_w) / 2;
//     int header_y = 68;

//     DrawText(header, header_x, header_y, header_size, text_main);

//     DrawRectangleRounded(
//         (Rectangle){ (float)(screen_w / 2 - 40), (float)(header_y + 36), 80, 4 },
//         1.0f, 8, ui->accent
//     );

//     // 3. نص التوجيه (يتغيّر تلقائياً عند اختيار السنة)
//     const char *prompt = (ui->selected_year == YEAR_NONE)
//         ? "Select your academic year"
//         : "Select your semester";
//     int prompt_size = 18;
//     int prompt_w = MeasureText(prompt, prompt_size);
//     DrawText(prompt, (screen_w - prompt_w) / 2, 165, prompt_size, text_muted);

//     // 4. رسم البطاقات المستطيلة فوق بعضها
//     const float margin_x = 28.0f;
//     const float card_w   = (float)screen_w - margin_x * 2.0f;
//     const float card_h   = 104.0f;
//     const float gap      = 18.0f;
//     const float start_y  = 225.0f;

//     Vector2 mouse = GetMousePosition();
//     bool any_hover = false;

//     for (int i = 0; i < 3; i++) {
//         Rectangle base_rect = { margin_x, start_y + i * (card_h + gap), card_w, card_h };
//         bool is_selected = (ui->selected_year == (AcademicYear)(i + 1));

//         // إذا كانت هذه السنة مختارة، نعرض مكانها واجهة S1 / S2 العامة
//         if (is_selected) {
//             if (draw_semester_picker(ui, base_rect, year_colors[i])) {
//                 any_hover = true;
//             }
//             continue;
//         }

//         Rectangle rect = base_rect;
//         bool is_hovered = CheckCollisionPointRec(mouse, rect);
//         if (is_hovered) any_hover = true;

//         float target = is_hovered ? 1.0f : 0.0f;
//         ui->hover[i] += (target - ui->hover[i]) * GetFrameTime() * 10.0f;
//         float t = ui->hover[i];

//         rect.x += t * 4.0f;

//         // عند النقر على البطاقة: تتحوّل إلى S1 / S2 بلون هذه السنة
//         if (is_hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//             ui->selected_year = (AcademicYear)(i + 1);
//             ui->selected_semester = 0;
//             ui->accent = year_colors[i];
//             ui->sem_anim = 0.0f;
//         }

//         Color tint_bg = lerp_color(card_base, year_colors[i], t * 0.14f);
//         Color border  = lerp_color(border_idle, year_colors[i], t);

//         DrawRectangleRounded(rect, 0.18f, 16, tint_bg);
//         DrawRectangleRoundedLinesEx(rect, 0.18f, 16, 1.5f, border);

//         float box_size = 72.0f;
//         float pad = (card_h - box_size) / 2.0f;
//         Rectangle badge_box = { rect.x + pad, rect.y + pad, box_size, box_size };

//         DrawRectangleRounded(badge_box, 0.22f, 12, Fade(year_colors[i], 0.16f + t * 0.12f));
//         DrawRectangleRoundedLinesEx(badge_box, 0.22f, 12, 1.5f, Fade(year_colors[i], 0.65f + t * 0.35f));

//         int badge_size = 26;
//         int badge_w = MeasureText(badges[i], badge_size);
//         DrawText(
//             badges[i],
//             (int)(badge_box.x + (badge_box.width - badge_w) / 2.0f),
//             (int)(badge_box.y + (badge_box.height - badge_size) / 2.0f),
//             badge_size,
//             year_colors[i]
//         );

//         float text_x = badge_box.x + badge_box.width + 20.0f;
//         DrawText(titles[i], (int)text_x, (int)(rect.y + 28.0f), 22, text_main);
//         DrawText(subtitles[i], (int)text_x, (int)(rect.y + 58.0f), 15, text_muted);

//         const char *arrow = ">";
//         DrawText(
//             arrow,
//             (int)(rect.x + rect.width - 28.0f),
//             (int)(rect.y + (card_h - 22.0f) / 2.0f),
//             22,
//             lerp_color(text_muted, year_colors[i], t)
//         );
//     }

//     // إظهار الاختيار الحالي أسفل الشاشة للتجربة (قبل ربط شاشة المواد)
//     if (ui->selected_year != YEAR_NONE && ui->selected_semester != 0) {
//         const char *status = TextFormat("Selected: L%d - S%d", ui->selected_year, ui->selected_semester);
//         int sw = MeasureText(status, 18);
//         DrawText(status, (screen_w - sw) / 2, screen_h - 90, 18, ui->accent);
//     }

//     SetMouseCursor(any_hover ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);
// }



#include "ui.h"
#include "calc.h"
#include <string.h>
#include <stdlib.h>   // لدالة strtof

static Color lerp_color(Color a, Color b, float t) {
    return (Color){
        (unsigned char)(a.r + (b.r - a.r) * t),
        (unsigned char)(a.g + (b.g - a.g) * t),
        (unsigned char)(a.b + (b.b - a.b) * t),
        (unsigned char)(a.a + (b.a - a.a) * t)
    };
}

static void add_ui_module(AppUI *ui, const char *code, const char *name,
                          int coef, int credit, bool has_td, bool has_tp) {
    if (ui->module_count >= UI_MAX_MODULES) return;
    UIModuleCard *m = &ui->modules[ui->module_count++];
    m->code = code;
    m->name = name;
    m->coef = coef;
    m->credit = credit;
    m->has_td = has_td;
    m->has_tp = has_tp;
    m->exam_buf[0] = '\0';
    m->td_buf[0] = '\0';
    m->tp_buf[0] = '\0';
}

static const MD *get_current_modules(AppUI *ui, size_t *out_count) {
    if (ui->selected_year == YEAR_L1 && ui->selected_semester == 1) { *out_count = L1S1_COUNT; return L1S1_Modules; }
    if (ui->selected_year == YEAR_L1 && ui->selected_semester == 2) { *out_count = L1S2_COUNT; return L1S2_Modules; }
    if (ui->selected_year == YEAR_L2 && ui->selected_semester == 1) { *out_count = L2S1_COUNT; return L2S1_Modules; }
    if (ui->selected_year == YEAR_L2 && ui->selected_semester == 2) { *out_count = L2S2_COUNT; return L2S2_Modules; }
    if (ui->selected_year == YEAR_L3 && ui->selected_semester == 1) { *out_count = L3S1_COUNT; return L3S1_Modules; }
    *out_count = L3S2_COUNT;
    return L3S2_Modules;
}

// static void setup_l2_s1_ui(AppUI *ui) {
//     ui->module_count = 0;
//     add_ui_module(ui, "UEF311", "Architecture Ordinateurs", 3, 5, true,  true);
//     add_ui_module(ui, "UEF312", "Algo. & Structures 3",     4, 6, true,  true);male
//     add_ui_module(ui, "UEF321", "Systemes d'Information",   2, 4, true,  false);
//     add_ui_module(ui, "UEF322", "Prog. Orientee Objet 1",   4, 5, false, true);
//     add_ui_module(ui, "UEM311", "Methodes Numeriques",      2, 4, false, true);
//     add_ui_module(ui, "UEM312", "Probabilites & Stat. 1",   2, 4, true,  false);
//     add_ui_module(ui, "UET311", "Gestion de Projets",       1, 2, false, true);

//     ui->scroll_y = 0.0f;
//     ui->scroll_target = 0.0f;
//     ui->active_module = -1;
//     ui->active_field = -1;
// }

static void setup_selected_semester_ui(AppUI *ui) {
    size_t count = 0;
    const MD *mods = get_current_modules(ui, &count);

    ui->module_count = 0;
    for (size_t i = 0; i < count; i++) {
        add_ui_module(ui, mods[i].code, mods[i].name,
                      mods[i].coef, mods[i].credit,
                      mods[i].hasTD, mods[i].hasTP);
    }

    ui->current_gpa = 0.0f;
    ui->earned_credits = 0;
    ui->total_credits = 30;
    ui->scroll_y = 0.0f;
    ui->scroll_target = 0.0f;
    ui->active_module = -1;
    ui->active_field = -1;
}

void ui_init(AppUI *ui) {
    ui->current_gpa = 0.0f;
    ui->earned_credits = 0;
    ui->total_credits = 30;

    ui->screen = SCREEN_WELCOME;
    ui->selected_year = YEAR_NONE;
    ui->selected_semester = 0;
    ui->accent = (Color){ 148, 163, 184, 255 };
    ui->sem_anim = 0.0f;
    for (int i = 0; i < 3; i++) ui->hover[i] = 0.0f;
    for (int i = 0; i < 2; i++) ui->sem_hover[i] = 0.0f;

    ui->module_count = 0;
    ui->scroll_y = 0.0f;
    ui->scroll_target = 0.0f;
    ui->active_module = -1;
    ui->active_field = -1;
    ui->cursor_timer = 0.0f;
    ui->dragging = false;
    ui->last_mouse_y = 0.0f;
    ui->drag_dist = 0.0f;
}

static void draw_subtle_grid(int w, int h, Color dot_color) {
    const int step = 32;
    for (int y = step / 2; y < h; y += step) {
        for (int x = step / 2; x < w; x += step) {
            DrawPixel(x, y, dot_color);
        }
    }
}

static char *get_field_buf(UIModuleCard *m, int field) {
    if (field == 0) return m->exam_buf;
    if (field == 1) return m->td_buf;
    return m->tp_buf;
}

// static void recalculate_gpa(AppUI *ui) {
//     ModuleGrades grades[L2S1_COUNT];

//     for (int i = 0; i < ui->module_count && i < (int)L2S1_COUNT; i++) {
//         grades[i].exam = strtof(ui->modules[i].exam_buf, NULL);
//         grades[i].td   = strtof(ui->modules[i].td_buf, NULL);
//         grades[i].tp   = strtof(ui->modules[i].tp_buf, NULL);
//     }

//     SemesterResult res = CalculateAVG(L2S1_Modules, grades, ui->module_count);
//     ui->current_gpa    = res.gpa;
//     ui->earned_credits = res.earned_credits;
//     ui->total_credits  = res.total_credits;
// }

static void recalculate_gpa(AppUI *ui) {
    size_t count = 0;
    const MD *mods = get_current_modules(ui, &count);
    ModuleGrades grades[UI_MAX_MODULES];

    for (int i = 0; i < ui->module_count && i < (int)count; i++) {
        grades[i].exam = strtof(ui->modules[i].exam_buf, NULL);
        grades[i].td   = strtof(ui->modules[i].td_buf, NULL);
        grades[i].tp   = strtof(ui->modules[i].tp_buf, NULL);
    }

    SemesterResult res = CalculateAVG(mods, grades, count);
    ui->current_gpa    = res.gpa;
    ui->earned_credits = res.earned_credits;
    ui->total_credits  = res.total_credits;
}

static void handle_ui_typing(AppUI *ui) {
    bool changed = false;
    if (ui->active_module < 0 || ui->active_module >= ui->module_count) return;

    ui->cursor_timer += GetFrameTime();
    char *buf = get_field_buf(&ui->modules[ui->active_module], ui->active_field);
    int len = (int)strlen(buf);

    int key = GetCharPressed();
    while (key > 0) {
        bool is_digit = (key >= '0' && key <= '9');
        bool is_dot   = (key == '.' || key == ',') && (strchr(buf, '.') == NULL);

        if ((is_digit || is_dot) && len < 5) {
            buf[len++] = (key == ',') ? '.' : (char)key;
            buf[len] = '\0';

            // إذا تخطى المدخل 20 يتم تصفيره فوراً
            if (strtof(buf, NULL) > 20.0f) {
                buf[0] = '\0';
                len = 0;
            }

            changed = true;
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && len > 0) {
        buf[--len] = '\0';
        changed = true;
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) || IsKeyPressed(KEY_ESCAPE)) {
        ui->active_module = -1;
        ui->active_field = -1;
        changed = true;
    }

    if (changed) {
        recalculate_gpa(ui);
    }
}

static void draw_grades_ui(AppUI *ui, int screen_w, int screen_h) {
    const Color bg          = { 11, 14, 20, 255 };
    const Color header_bg   = { 13, 17, 25, 255 };
    const Color card_bg     = { 20, 25, 35, 255 };
    const Color field_bg    = { 13, 16, 23, 255 };
    const Color border_idle = { 38, 49, 68, 255 };
    const Color text_main   = { 241, 245, 249, 255 };
    const Color text_muted  = { 148, 163, 184, 255 };
    const Color accent      = ui->accent; // أزرق لـ L2

    ClearBackground(bg);
    draw_subtle_grid(screen_w, screen_h, Fade(accent, 0.14f));

    handle_ui_typing(ui);

    const float margin_x    = 18.0f;
    const float top_fixed_h = 148.0f;
    const float card_h      = 128.0f;
    const float card_gap    = 14.0f;
    const float content_w   = (float)screen_w - margin_x * 2.0f;

    float total_content_h = ui->module_count * (card_h + card_gap) + 24.0f;
    float visible_h = (float)screen_h - top_fixed_h;
    float max_scroll = total_content_h - visible_h;
    if (max_scroll < 0.0f) max_scroll = 0.0f;

    // التمرير بعجلة الفأرة أو السحب
    Vector2 mouse = GetMousePosition();
    bool in_list_area = (mouse.y > top_fixed_h);

    if (in_list_area) {
        float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) ui->scroll_target -= wheel * 48.0f;
    }

    if (in_list_area && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        ui->dragging = true;
        ui->last_mouse_y = mouse.y;
        ui->drag_dist = 0.0f;
    }
    if (ui->dragging) {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            float dy = mouse.y - ui->last_mouse_y;
            ui->scroll_target -= dy;
            ui->drag_dist += (dy < 0 ? -dy : dy);
            ui->last_mouse_y = mouse.y;
        } else {
            ui->dragging = false;
        }
    }

    if (ui->scroll_target < 0.0f) ui->scroll_target = 0.0f;
    if (ui->scroll_target > max_scroll) ui->scroll_target = max_scroll;
    ui->scroll_y += (ui->scroll_target - ui->scroll_y) * GetFrameTime() * 14.0f;

    bool any_hover = false;

    // منطقة البطاقات القابلة للتمرير
    BeginScissorMode(0, (int)top_fixed_h, screen_w, (int)visible_h);

    bool clicked_field = false;
    bool allow_click = (!ui->dragging && IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && ui->drag_dist < 8.0f);

    for (int i = 0; i < ui->module_count; i++) {
        UIModuleCard *m = &ui->modules[i];
        float y = top_fixed_h + 12.0f + i * (card_h + card_gap) - ui->scroll_y;
        if (y + card_h < top_fixed_h - 10.0f || y > screen_h + 10.0f) continue;

        Rectangle card = { margin_x, y, content_w, card_h };
        DrawRectangleRounded(card, 0.14f, 16, card_bg);
        DrawRectangleRoundedLinesEx(card, 0.14f, 16, 1.5f, border_idle);

        // خط أزرق عمودي على يسار البطاقة
        DrawRectangleRounded(
            (Rectangle){ card.x + 1, card.y + 18, 3.5f, card.height - 36 },
            1.0f, 6, Fade(accent, 0.85f)
        );

        // رمز الوحدة + اسم المادة
        DrawText(m->code, (int)(card.x + 16), (int)(card.y + 12), 11, Fade(accent, 0.90f));
        DrawText(m->name, (int)(card.x + 16), (int)(card.y + 26), 17, text_main);

        // المعامل والرصيد (عرض ثابت للواجهة فقط)
        const char *meta = TextFormat("Coef: %d | Cr: %d", m->coef, m->credit);
        int meta_w = MeasureText(meta, 12);
        DrawText(meta, (int)(card.x + card.width - meta_w - 14), (int)(card.y + 13), 12, text_muted);

        // خانات الإدخال (Exam / TD / TP)
        int fields[3];
        const char *labels[3];
        int fcount = 0;

        fields[fcount] = 0; labels[fcount] = "Exam"; fcount++;
        if (m->has_td) { fields[fcount] = 1; labels[fcount] = "TD"; fcount++; }
        if (m->has_tp) { fields[fcount] = 2; labels[fcount] = "TP"; fcount++; }

        const float pad_x = 14.0f;
        const float gap_x = 10.0f;
        const float f_y   = card.y + 56.0f;
        const float f_h   = 56.0f;
        const float f_w   = (card.width - pad_x * 2.0f - gap_x * (fcount - 1)) / (float)fcount;

        for (int f = 0; f < fcount; f++) {
            int f_id = fields[f];
            Rectangle box = { card.x + pad_x + f * (f_w + gap_x), f_y, f_w, f_h };
            bool is_active = (ui->active_module == i && ui->active_field == f_id);
            bool is_hover  = in_list_area && CheckCollisionPointRec(mouse, box);

            if (is_hover) any_hover = true;

            if (allow_click && is_hover) {
                ui->active_module = i;
                ui->active_field = f_id;
                ui->cursor_timer = 0.0f;
                clicked_field = true;
            }

            Color f_border = is_active ? accent : (is_hover ? Fade(accent, 0.55f) : border_idle);
            Color f_fill   = is_active ? lerp_color(field_bg, accent, 0.12f) : field_bg;

            DrawRectangleRounded(box, 0.22f, 12, f_fill);
            DrawRectangleRoundedLinesEx(box, 0.22f, 12, is_active ? 2.0f : 1.2f, f_border);

            DrawText(labels[f], (int)(box.x + 12), (int)(box.y + 8), 12, is_active ? accent : text_muted);

            char *buf = get_field_buf(m, f_id);
            if (is_active) {
                DrawText(buf, (int)(box.x + 12), (int)(box.y + 26), 19, text_main);
                if (((int)(ui->cursor_timer * 2.0f)) % 2 == 0) {
                    int tw = MeasureText(buf, 19);
                    DrawRectangle((int)(box.x + 13 + tw), (int)(box.y + 26), 2, 20, accent);
                }
            } else {
                const char *display = (buf[0] != '\0') ? buf : "--";
                Color vcol = (buf[0] != '\0') ? text_main : Fade(text_muted, 0.55f);
                DrawText(display, (int)(box.x + 12), (int)(box.y + 26), 19, vcol);
            }
        }
    }

    if (allow_click && !clicked_field && in_list_area) {
        ui->active_module = -1;
        ui->active_field = -1;
    }

    // شريط التمرير الرفيع على اليمين
    if (max_scroll > 0.0f) {
        float track_h = visible_h - 24.0f;
        float thumb_h = (visible_h / total_content_h) * track_h;
        if (thumb_h < 36.0f) thumb_h = 36.0f;
        float thumb_y = top_fixed_h + 12.0f + (ui->scroll_y / max_scroll) * (track_h - thumb_h);
        DrawRectangleRounded((Rectangle){ (float)screen_w - 7.0f, thumb_y, 3.5f, thumb_h }, 1.0f, 6, Fade(accent, 0.65f));
    }

    EndScissorMode();

    // الشريط العلوي الثابت (لا يتحرك مع التمرير)
    DrawRectangle(0, 0, screen_w, (int)top_fixed_h, header_bg);
    DrawLine(0, (int)top_fixed_h, screen_w, (int)top_fixed_h, Fade(accent, 0.30f));

    // زر الرجوع <
    Rectangle back_btn = { 16, 18, 36, 36 };
    bool back_hover = CheckCollisionPointRec(mouse, back_btn);
    if (back_hover) any_hover = true;
    DrawRectangleRounded(back_btn, 0.28f, 10, back_hover ? Fade(accent, 0.20f) : card_bg);
    DrawRectangleRoundedLinesEx(back_btn, 0.28f, 10, 1.2f, back_hover ? accent : border_idle);
    DrawText("<", (int)(back_btn.x + 13), (int)(back_btn.y + 8), 20, back_hover ? accent : text_main);

    if (back_hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        ui->active_module = -1;
        ui->active_field = -1;
        ui->screen = SCREEN_WELCOME;
    }

    // DrawText("Licence 2 - Semestre 3", 64, 21, 20, text_main);

    int sem_num = ((int)ui->selected_year - 1) * 2 + ui->selected_semester;
    DrawText(TextFormat("Licence %d - Semestre %d", (int)ui->selected_year, sem_num), 64, 21, 20, text_main);
    DrawText("UI Preview | Scroll & tap boxes", 64, 44, 12, Fade(accent, 0.85f));

    // بطاقة GPA و Credit الثابتة
    Rectangle stats_card = { margin_x, 72.0f, content_w, 60.0f };
    DrawRectangleRounded(stats_card, 0.24f, 16, lerp_color(card_bg, accent, 0.14f));
    DrawRectangleRoundedLinesEx(stats_card, 0.24f, 16, 1.8f, Fade(accent, 0.78f));

    DrawText("GPA :", (int)(stats_card.x + 22), (int)(stats_card.y + 20), 18, text_muted);
    DrawText(TextFormat("%.2f", ui->current_gpa), (int)(stats_card.x + 82), (int)(stats_card.y + 18), 24, text_main);

    DrawLine(
        (int)(stats_card.x + stats_card.width / 2.0f + 6),
        (int)(stats_card.y + 14),
        (int)(stats_card.x + stats_card.width / 2.0f + 6),
        (int)(stats_card.y + stats_card.height - 14),
        Fade(accent, 0.35f)
    );

    DrawText("Credit :", (int)(stats_card.x + stats_card.width / 2.0f + 22), (int)(stats_card.y + 20), 18, text_muted);
    DrawText(TextFormat("%d/%d", ui->earned_credits, ui->total_credits), (int)(stats_card.x + stats_card.width / 2.0f + 100), (int)(stats_card.y + 19), 21, accent);

    SetMouseCursor(any_hover ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);
}

static bool draw_semester_picker(AppUI *ui, Rectangle parent_rect, Color year_color) {
    const Color container_bg = { 18, 21, 28, 255 };
    const Color box_idle     = { 24, 29, 38, 255 };

    ui->sem_anim += (1.0f - ui->sem_anim) * GetFrameTime() * 12.0f;
    float a = ui->sem_anim;

    float shrink_x = 18.0f + (1.0f - a) * 14.0f;
    float shrink_y = 10.0f + (1.0f - a) * 8.0f;
    Rectangle outer = {
        parent_rect.x + shrink_x,
        parent_rect.y + shrink_y,
        parent_rect.width  - shrink_x * 2.0f,
        parent_rect.height - shrink_y * 2.0f
    };

    DrawRectangleRounded(outer, 0.20f, 16, Fade(container_bg, a));
    DrawRectangleRoundedLinesEx(outer, 0.20f, 16, 2.0f, Fade(year_color, 0.85f * a));

    const float pad = 10.0f;
    const float gap = 12.0f;
    const float btn_w = (outer.width - pad * 2.0f - gap) / 2.0f;
    const float btn_h = outer.height - pad * 2.0f;

    const char *labels[2] = { "S1", "S2" };
    Vector2 mouse = GetMousePosition();
    bool any_hover = false;

    for (int s = 0; s < 2; s++) {
        Rectangle btn = {
            outer.x + pad + s * (btn_w + gap),
            outer.y + pad,
            btn_w,
            btn_h
        };

        bool is_hovered  = CheckCollisionPointRec(mouse, btn);
        bool is_selected = (ui->selected_semester == s + 1);
        // if (is_hovered) any_hover = true;

        // float target = (is_hovered || is_selected) ? 1.0f : 0.0f;
        // ui->sem_hover[s] += (target - ui->sem_hover[s]) * GetFrameTime() * 12.0f;
        // float t = ui->sem_hover[s];

        // if (is_hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        //     ui->selected_semester = s + 1;
        //     if (ui->selected_year == YEAR_L2 && ui->selected_semester == 1) {
        //         setup_l2_s1_ui(ui);
        //         ui->screen = SCREEN_GRADES;
        //     }
        // }
        float target = (is_hovered || is_selected) ? 1.0f : 0.0f;
        ui->sem_hover[s] += (target - ui->sem_hover[s]) * GetFrameTime() * 12.0f;
        float t = ui->sem_hover[s];
        if (is_hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            ui->selected_semester = s + 1;
            setup_selected_semester_ui(ui);
            ui->screen = SCREEN_GRADES;
        }

        Color fill   = lerp_color(box_idle, year_color, 0.14f + t * 0.20f);
        Color border = lerp_color(Fade(year_color, 0.55f), year_color, t);

        DrawRectangleRounded(btn, 0.22f, 12, Fade(fill, a));
        DrawRectangleRoundedLinesEx(btn, 0.22f, 12, is_selected ? 2.5f : 1.5f, Fade(border, a));

        int font_size = 24;
        int tw = MeasureText(labels[s], font_size);
        DrawText(
            labels[s],
            (int)(btn.x + (btn.width - tw) / 2.0f),
            (int)(btn.y + (btn.height - font_size) / 2.0f),
            font_size,
            Fade(year_color, a)
        );
    }

    return any_hover;
}

static void draw_app_wordmark(float x, float y, Color c_blue, Color text_main) {
    // السطر الأول: CS GPA
    const int top_size = 44;
    DrawText("C", (int)x,     (int)y, top_size, c_blue);
    DrawText("C", (int)x + 2, (int)y, top_size, c_blue);

    int c_top_w = MeasureText("C", top_size) + 2;
    DrawText("S GPA", (int)(x + c_top_w), (int)y, top_size, text_main);

    // السطر الثاني: CALCULATOR (يبدأ من نفس نقطة X)
    const int bot_size = 25;
    float bot_y = y + 46.0f;

    DrawText("C", (int)x,     (int)bot_y, bot_size, c_blue);
    DrawText("C", (int)x + 1, (int)bot_y, bot_size, c_blue);

    int c_bot_w = MeasureText("C", bot_size) + 1;
    DrawText("ALCULATOR", (int)(x + c_bot_w), (int)bot_y, bot_size, Fade(text_main, 0.90f));
}

void ui_update_and_draw_welcome(AppUI *ui, int screen_w, int screen_h) {
    if (ui->screen == SCREEN_GRADES) {
        draw_grades_ui(ui, screen_w, screen_h);
        return;
    }

    const Color bg          = { 14, 16, 21, 255 };
    const Color card_base   = { 22, 25, 33, 255 };
    const Color text_main   = { 241, 245, 249, 255 };
    const Color text_muted  = { 148, 163, 184, 255 };
    const Color border_idle = { 45, 51, 66, 255 };

    const Color year_colors[3] = {
        { 229, 72,  77,  255 }, // L1 - أحمر
        { 59,  130, 246, 255 }, // L2 - أزرق
        { 34,  197, 94,  255 }  // L3 - أخضر
    };
    const char *badges[3]    = { "L1", "L2", "L3" };
    const char *titles[3]    = { "Licence 1", "Licence 2", "Licence 3" };
    const char *subtitles[3] = { "1st Year CS", "2nd Year CS", "3rd Year CS" };

    ClearBackground(bg);
    draw_subtle_grid(screen_w, screen_h, (Color){ 40, 45, 58, 170 });

    const float margin_x = 28.0f;
    const Color c_brand_blue = { 37, 132, 255, 255 };

    draw_app_wordmark(margin_x, 48.0f, c_brand_blue, text_main);

    DrawRectangleRounded(
        (Rectangle){ margin_x, 128.0f, 64.0f, 4.0f },
        1.0f, 8, ui->accent
    );

    const char *prompt = (ui->selected_year == YEAR_NONE)
        ? "Select your academic year"
        : "Select your semester";
    DrawText(prompt, (int)margin_x, 162, 17, text_muted);

    const float card_w   = (float)screen_w - margin_x * 2.0f;
    const float card_h   = 104.0f;
    const float gap      = 18.0f;
    const float start_y  = 225.0f;

    Vector2 mouse = GetMousePosition();
    bool any_hover = false;

    for (int i = 0; i < 3; i++) {
        Rectangle base_rect = { margin_x, start_y + i * (card_h + gap), card_w, card_h };
        bool is_selected = (ui->selected_year == (AcademicYear)(i + 1));

        if (is_selected) {
            if (draw_semester_picker(ui, base_rect, year_colors[i])) {
                any_hover = true;
            }
            continue;
        }

        Rectangle rect = base_rect;
        bool is_hovered = CheckCollisionPointRec(mouse, rect);
        if (is_hovered) any_hover = true;

        float target = is_hovered ? 1.0f : 0.0f;
        ui->hover[i] += (target - ui->hover[i]) * GetFrameTime() * 10.0f;
        float t = ui->hover[i];

        rect.x += t * 4.0f;

        if (is_hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            ui->selected_year = (AcademicYear)(i + 1);
            ui->selected_semester = 0;
            ui->accent = year_colors[i];
            ui->sem_anim = 0.0f;
        }

        Color tint_bg = lerp_color(card_base, year_colors[i], t * 0.14f);
        Color border  = lerp_color(border_idle, year_colors[i], t);

        DrawRectangleRounded(rect, 0.18f, 16, tint_bg);
        DrawRectangleRoundedLinesEx(rect, 0.18f, 16, 1.5f, border);

        float box_size = 72.0f;
        float pad = (card_h - box_size) / 2.0f;
        Rectangle badge_box = { rect.x + pad, rect.y + pad, box_size, box_size };

        DrawRectangleRounded(badge_box, 0.22f, 12, Fade(year_colors[i], 0.16f + t * 0.12f));
        DrawRectangleRoundedLinesEx(badge_box, 0.22f, 12, 1.5f, Fade(year_colors[i], 0.65f + t * 0.35f));

        int badge_size = 26;
        int badge_w = MeasureText(badges[i], badge_size);
        DrawText(
            badges[i],
            (int)(badge_box.x + (badge_box.width - badge_w) / 2.0f),
            (int)(badge_box.y + (badge_box.height - badge_size) / 2.0f),
            badge_size,
            year_colors[i]
        );

        float text_x = badge_box.x + badge_box.width + 20.0f;
        DrawText(titles[i], (int)text_x, (int)(rect.y + 28.0f), 22, text_main);
        DrawText(subtitles[i], (int)text_x, (int)(rect.y + 58.0f), 15, text_muted);

        const char *arrow = ">";
        DrawText(
            arrow,
            (int)(rect.x + rect.width - 28.0f),
            (int)(rect.y + (card_h - 22.0f) / 2.0f),
            22,
            lerp_color(text_muted, year_colors[i], t)
        );
    }

    SetMouseCursor(any_hover ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);
}