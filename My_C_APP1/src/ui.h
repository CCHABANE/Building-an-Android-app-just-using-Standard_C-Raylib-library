// // #ifndef UI_H
// // #define UI_H

// // #include "raylib.h"

// // typedef enum {
// //     YEAR_NONE = 0,
// //     YEAR_L1   = 1,
// //     YEAR_L2   = 2,
// //     YEAR_L3   = 3
// // } AcademicYear;

// // typedef struct {
// //     AcademicYear selected_year;
// //     Color accent;
// //     float hover[3];   // حركة ناعمة (0.0 إلى 1.0) لكل بطاقة
// // } AppUI;

// // void ui_init(AppUI *ui);
// // void ui_update_and_draw_welcome(AppUI *ui, int screen_w, int screen_h);

// // #endif

// #ifndef UI_H
// #define UI_H

// #include "raylib.h"

// typedef enum {
//     YEAR_NONE = 0,
//     YEAR_L1   = 1,
//     YEAR_L2   = 2,
//     YEAR_L3   = 3
// } AcademicYear;

// typedef struct {
//     AcademicYear selected_year;
//     int selected_semester;   // 0 = غير محدد، 1 = S1، 2 = S2
//     Color accent;
//     float hover[3];          // حركة تمرير الفأرة على بطاقات السنوات
//     float sem_hover[2];      // حركة تمرير الفأرة على S1 و S2
//     float sem_anim;          // حركة ظهور/توسّع حاوية S1/S2 (0.0 إلى 1.0)
// } AppUI;

// void ui_init(AppUI *ui);
// void ui_update_and_draw_welcome(AppUI *ui, int screen_w, int screen_h);

// #endif


#ifndef UI_H
#define UI_H

#include "raylib.h"



#define UI_MAX_MODULES 12

typedef enum {
    YEAR_NONE = 0,
    YEAR_L1   = 1,
    YEAR_L2   = 2,
    YEAR_L3   = 3
} AcademicYear;

typedef enum {
    SCREEN_WELCOME = 0,
    SCREEN_GRADES  = 1
} AppScreen;

typedef struct {
    const char *code;
    const char *name;
    int coef;
    int credit;
    bool has_td;
    bool has_tp;
    char exam_buf[8];
    char td_buf[8];
    char tp_buf[8];
} UIModuleCard;

typedef struct {

    float current_gpa;
    int earned_credits;
    int total_credits;

    AppScreen screen;
    AcademicYear selected_year;
    int selected_semester;   // 0 = غير محدد، 1 = S1، 2 = S2
    Color accent;

    // حركات الشاشة الأولى
    float hover[3];
    float sem_hover[2];
    float sem_anim;

    // حالة شاشة الواجهة (كشف النقاط)
    UIModuleCard modules[UI_MAX_MODULES];
    int module_count;
    float scroll_y;
    float scroll_target;

    // الحقل النشط للكتابة فقط
    int active_module;       // -1 إذا لا يوجد
    int active_field;        // 0 = Exam, 1 = TD, 2 = TP
    float cursor_timer;

    // السحب بالفأرة/اللمس
    bool dragging;
    float last_mouse_y;
    float drag_dist;
} AppUI;

void ui_init(AppUI *ui);
void ui_update_and_draw_welcome(AppUI *ui, int screen_w, int screen_h);

#endif