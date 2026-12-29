// #ifndef CALC_H
// #define CALC_H

// #include <stdbool.h>

// #define MAX_SUBJECTS 20
// #define MAX_NAME_LEN 64

// typedef struct {
//     char name[MAX_NAME_LEN];
//     int coef;
//     int credit;
//     bool has_td;
//     bool has_tp;
//     float td;
//     float tp;
//     float exam;
// } Subject;

// typedef struct {
//     Subject subjects[MAX_SUBJECTS];
//     int count;
// } Semester;

// float calc_subject_avg(const Subject *s);
// float calc_semester_avg(const Semester *sem);
// int calc_total_coef(const Semester *sem);
// int calc_total_credits(const Semester *sem);
// int calc_earned_credits(const Semester *sem);
// bool sem_add_subject(Semester *sem, const char *name, int coef, int credit, bool has_td, bool has_tp);

// #endif

#ifndef CALC_H 
//Called include guarde ifndef stands for IF NOT DEFINED

#define CALC_H //ITS defined now

typedef struct Module{
const char * code; // that make struct save code address not all array code
//constexp
//const just like final in JAVA
const char * name;
int coef;
// size_t credit; #include <stddef.h>
int credit;
bool hasTD;
bool hasTP;
}MD;
//this is an array of structs:
static const MD L2S1_Modules[] = {
{"UEF312","ASD3",4,6,true,true},
{"UEF322","OOP1",4,5,false,true},
{"UEF311","ARCHI",3,5,true,true},
{"UEM312","PS",2,4,true},//has tp is false automatically in C99-C23,bool is embedded in C without need to stdbool.h IN C23
{"UEM311","MN",2,4,.hasTP = true},//variable name is required because compiler is applying by order
{"UEF321","SI",2,4,true},
{"UET311","PM",1,2,true},
};


#define L2S1_COUNT (sizeof(L2S1_Modules) / sizeof(L2S1_Modules[0]))
//L2S1_COUNT (sizeof(L2S1_Modules) returns size of array in bytes (sizeof() is standard function)
//sizeof(L2S1_Modules[0]) returns size of 1 element
//so we can determine array size by this atithmethique operation


// struct of marks that we'll get by user
typedef struct {
    float exam;
    float td;
    float tp;
} ModuleGrades;

// final Result struct
typedef struct {
    float gpa;
    int total_credits;
    int earned_credits;
} SemesterResult;

// declaring functions we need them
float CalculateModuleAVG(const MD *m, const ModuleGrades *g);
SemesterResult CalculateAVG(const MD *modules, const ModuleGrades *grades, int count);

/* ================= L1 - S1 (Semestre 1) ================= */
static const MD L1S1_Modules[] = {
    {"UEF111", "Analyse 1",               4, 6, true,  false},
    {"UEF112", "Algebre 1",               2, 4, true,  false},
    {"UEF121", "Algo. & Structures 1",    5, 7, true,  true},
    {"UEF122", "Structure Machine 1",     3, 5, true,  false},
    {"UEM111", "Logiciels Libres",        1, 2, false, false},
    {"UET111", "Langue Etrangere",        1, 2, false, false},
    {"UED111", "Electricite Generale",    2, 4, true,  false}
};
#define L1S1_COUNT (sizeof(L1S1_Modules) / sizeof(L1S1_Modules[0]))

/* ================= L1 - S2 (Semestre 2) ================= */
static const MD L1S2_Modules[] = {
    {"UEF211", "Analyse 2",               4, 6, true,  false},
    {"UEF212", "Algebre 2",               2, 4, true,  false},
    {"UEF221", "Algo. & Structures 2",    5, 7, true,  true},
    {"UEF222", "Structure Machine 2",     3, 5, true,  false},
    {"UEM211", "Logique Mathematique",    1, 2, true,  false},
    {"UEM212", "Intro. Intelligence Art.",1, 2, false, true},
    {"UED211", "Electronique Fond.",      2, 4, true,  false}
};
#define L1S2_COUNT (sizeof(L1S2_Modules) / sizeof(L1S2_Modules[0]))

/* ================= L2 - S2 (Semestre 4) ================= */
static const MD L2S2_Modules[] = {
    {"UEF411", "Systeme d'Exploit. 1",    4, 5, true,  true},
    {"UEF422", "Theorie des Langages",    3, 5, true,  false},
    {"UEF421", "Base de Donnees",         3, 5, true,  true},
    {"UEF422", "Prog. Orientee Objet 2",  4, 5, false, true},
    {"UEM411", "Programmation Lineaire",  2, 4, true,  false},
    {"UEM412", "Probabilites & Stat. 2",  2, 4, true,  false},
    {"UED411", "Entreprenariat",          1, 2, false, false}
};
#define L2S2_COUNT (sizeof(L2S2_Modules) / sizeof(L2S2_Modules[0]))

/* ================= L3 - S1 (Semestre 5) ================= */
static const MD L3S1_Modules[] = {
    {"UEF511", "Reseaux",                 4, 5, true,  true},
    {"UEF512", "Compilation",             3, 5, true,  true},
    {"UEF521", "Genie Logiciel",          3, 5, true,  false},
    {"UEF522", "Dev. Applications Web",   3, 5, false, true},
    {"UEM511", "Outils Prog. Scient.",    2, 4, false, true},
    {"UEM512", "Theorie des Graphes",     2, 4, true,  false},
    {"UET511", "Redaction Scientifique",  1, 2, false, true}
};
#define L3S1_COUNT (sizeof(L3S1_Modules) / sizeof(L3S1_Modules[0]))

/* ================= L3 - S2 (Semestre 6) ================= */
static const MD L3S2_Modules[] = {
    {"UEF611", "Systeme d'Exploit. 2",    3, 5, true,  true},
    {"UEF622", "Securite Informatique",   3, 5, false, true},
    {"UEF621", "Recherche d'Information", 3, 5, true,  false},
    {"UEF622", "Fondements de l'IA",      3, 5, false, true},
    {"UEM611", "Projet",                  4, 6, false, false},
    {"UEM612", "Intelligence Metier",     1, 2, false, false},
    {"UET611", "Deontologie de l'Info.",  1, 2, false, false}
};
#define L3S2_COUNT (sizeof(L3S2_Modules) / sizeof(L3S2_Modules[0]))



#endif// leave include guarde




