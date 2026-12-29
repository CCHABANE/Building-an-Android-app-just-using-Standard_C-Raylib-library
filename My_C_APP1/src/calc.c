// #include "calc.h"
// #include <string.h>

// static float clamp_grade(float g) {
//     if (g < 0.0f) return 0.0f;
//     if (g > 20.0f) return 20.0f;
//     return g;
// }

// float calc_subject_avg(const Subject *s) {
//     float exam = clamp_grade(s->exam);
//     float td   = clamp_grade(s->td);
//     float tp   = clamp_grade(s->tp);

//     if (s->has_td && s->has_tp) return exam * 0.6f + td * 0.2f + tp * 0.2f;
//     if (s->has_td) return exam * 0.6f + td * 0.4f;
//     if (s->has_tp) return exam * 0.6f + tp * 0.4f;
//     return exam;
// }

// int calc_total_coef(const Semester *sem) {
//     int total = 0;
//     for (int i = 0; i < sem->count; i++) total += sem->subjects[i].coef;
//     return total;
// }

// float calc_semester_avg(const Semester *sem) {
//     float weighted_sum = 0.0f;
//     int total_coef = 0;
//     for (int i = 0; i < sem->count; i++) {
//         weighted_sum += calc_subject_avg(&sem->subjects[i]) * (float)sem->subjects[i].coef;
//         total_coef += sem->subjects[i].coef;
//     }
//     return (total_coef == 0) ? 0.0f : weighted_sum / (float)total_coef;
// }

// int calc_total_credits(const Semester *sem) {
//     int total = 0;
//     for (int i = 0; i < sem->count; i++) total += sem->subjects[i].credit;
//     return total;
// }

// int calc_earned_credits(const Semester *sem) {
//     if (calc_semester_avg(sem) >= 10.0f) return calc_total_credits(sem);
//     int earned = 0;
//     for (int i = 0; i < sem->count; i++) {
//         if (calc_subject_avg(&sem->subjects[i]) >= 10.0f) earned += sem->subjects[i].credit;
//     }
//     return earned;
// }

// bool sem_add_subject(Semester *sem, const char *name, int coef, int credit, bool has_td, bool has_tp) {
//     if (sem->count >= MAX_SUBJECTS) return false;
//     Subject *s = &sem->subjects[sem->count++];
//     strncpy(s->name, name, MAX_NAME_LEN - 1);
//     s->name[MAX_NAME_LEN - 1] = '\0';
//     s->coef   = coef;
//     s->credit = credit;
//     s->has_td = has_td;
//     s->has_tp = has_tp;
//     s->td = s->tp = s->exam = 0.0f;
//     return true;
// }



#include "calc.h"
float CalculateModuleAVG(const MD *m, const ModuleGrades *g) {
    if (m->hasTD && m->hasTP)
        return g->exam * 0.6f + g->td * 0.2f + g->tp * 0.2f;
    if (m->hasTD)
        return g->exam * 0.6f + g->td * 0.4f;
    if (m->hasTP)
        return g->exam * 0.6f + g->tp * 0.4f;
    return g->exam;
}

SemesterResult CalculateAVG(const MD *modules, const ModuleGrades *grades, int count) {
    SemesterResult res = {0};
    float weighted_sum = 0.0f;
    int total_coef = 0;

    for (int i = 0; i < count; i++) {
        float mod_avg = CalculateModuleAVG(&modules[i], &grades[i]);
        weighted_sum += mod_avg * (float)modules[i].coef;
        total_coef   += modules[i].coef;
        res.total_credits += modules[i].credit;

        if (mod_avg >= 10.0f) {
            res.earned_credits += modules[i].credit;
        }
    }

    res.gpa = (total_coef > 0) ? (weighted_sum / (float)total_coef) : 0.0f;

    if (res.gpa >= 10.0f) {
        res.earned_credits = res.total_credits;
    }

    return res;
}