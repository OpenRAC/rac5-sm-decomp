/* RAC5 role
 * Symbol: MCPTRANS_InitState__Fb
 * Name: MCPTRANS_InitState
 * Kind: recovered
 * Subsystem: Memory card screen / Transitions
 * Confidence: high
 * Behavior: Sets up a level transition. The new and the previous level
 *   number choose one of four transition states; the multiplayer state also
 *   joins the help hints of the level into one text. It then resets the
 *   transition flags, matrices and camera, picks the next path from the
 *   landing or flight table of the state (never the same twice in a row) and
 *   starts the camera at the first key of that path.
 * Evidence: The boot symbol table names this function, the hint table
 *   MCPTRANS_mpHelpHints and the path tables g_land_transitions,
 *   g_fly_transitions, g_clank_land_transitions and g_clank_transitions.
 *   MCPTRANS_Init and MCPTRANS_Animate call it. The meaning of the word at
 *   offset 0x184 of g_McpGlobals, which also selects the hints, is not known.
 * Scope: SCUS_976.15, BOOT 0x01E68F48, one placement
 */

/* USA boot 0x01E68F48, 2892 bytes. */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    VEC4 v[4];
} MATRIX4;

typedef struct {
    VEC4 rotation;
    VEC3 position;
    unsigned int flags;
} TransitionKey;

typedef struct {
    float speed;
    VEC3 camera;
    VEC3 offset;
    int pad1C;
    TransitionKey keys[1];
} Transition;

typedef struct {
    char pad000[0x184];
    int field184;
} tMcpGlobals;

struct GdeHeader;

extern tMcpGlobals g_McpGlobals;
extern int mcptrans_level;
extern int mcptrans_prev_level;
extern int mcptrans_level_index;
extern int transition_state;
extern unsigned char transition_active;
extern unsigned char completion_flag;
extern unsigned char fade_flag;
extern unsigned char g_bSkyboardInSpace;
extern unsigned char mcptrans_landing;
extern unsigned char D_01EDE35C;
extern int m_bDrawParticlesCountdown;
extern float g_planetTextAlpha;
extern char MCPTRANS_mpHelpHints[][256];
extern char D_01F66FE8[];
extern const MATRIX4 g_identityMatrix;

extern float D_01EDE344;
extern VEC3 D_01EF0350;
extern VEC3 D_01EF0360;
extern float D_01EF036C;
extern struct {
    unsigned int last;
    unsigned int key;
} D_01EF0374;
extern VEC3 D_01EF0578;
extern VEC3 D_01EF0588;
extern VEC3 D_01F66EA0;
extern float D_01F66EAC;
extern float D_01F66EB0;
extern struct GdeHeader *D_01F66EE8;
extern struct GdeHeader *D_01F66EEC;
extern struct GdeHeader *D_01F66EF4;
extern VEC3 D_01F66F00;
extern VEC3 D_01F66F10;
extern VEC3 D_01F66F20;
extern MATRIX4 D_01F66F30;
extern MATRIX4 D_01F66F70;
extern VEC3 D_01F66FB0;
extern VEC3 D_01F66FC0;
extern VEC3 D_01F66FD0;
extern float D_01F66FDC;
extern unsigned char D_01F66FE0;
extern struct {
    TransitionKey *keys;
} D_01F677E8;

extern Transition *g_land_transitions[];
extern unsigned int g_num_land_trans;
extern Transition *g_fly_transitions[];
extern unsigned int g_num_fly_trans;
extern Transition *g_clank_land_transitions[];
extern unsigned int g_num_clank_land_trans;
extern Transition *g_clank_transitions[];
extern unsigned int g_num_clank_trans;

extern void PAR_Reset__Fv(void);
extern char *strcpy(char *, const char *);
extern int rand(void);
extern float fmodf(float, float);
extern unsigned int sceKernelGetSystemTimeLow__Fv(void);
extern void VEC_SetVec3__FP4VEC3fff(VEC3 *, float, float, float);
extern void VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff(MATRIX4 *, float, float);

static inline void Set3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Set4(VEC4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static inline void Add3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void MCPTRANS_InitState__Fb(int keep_particles)
{
    Transition *transition;
    unsigned int index;

    if (!keep_particles)
        PAR_Reset__Fv();

    switch (mcptrans_level) {
    case 16:
    case 17:
    case 18:
    case 19:
        transition_state = 3;
        break;
    case 3:
        if (mcptrans_prev_level == 22) {
            transition_state = 2;
            transition_active = 0;
            g_bSkyboardInSpace = 0;
        } else {
            transition_state = 0;
            transition_active = 1;
        }
        break;
    case 4:
        transition_active = 1;
        if (mcptrans_prev_level == 21 || mcptrans_prev_level == 15)
            transition_state = 1;
        else
            transition_state = 0;
        break;
    case 23:
        transition_state = 0;
        mcptrans_level_index = 10;
        transition_active = 1;
        break;
    case 5:
        transition_state = 1;
        mcptrans_level_index = 5;
        transition_active = 1;
        break;
    case 7:
        transition_active = 1;
        if (mcptrans_prev_level == 21)
            transition_state = 1;
        else
            transition_state = 0;
        break;
    case 15:
    case 21:
        transition_state = 1;
        transition_active = 0;
        break;
    case 22:
        transition_state = 2;
        transition_active = 0;
        g_bSkyboardInSpace = 0;
        break;
    default:
        transition_state = 0;
        transition_active = 1;
        break;
    }

    if (transition_state == 3) {
        unsigned int hint = 0;
        unsigned int next;
        int first = 1;
        int spaced = 1;
        unsigned int lines = 1;
        unsigned int i;
        char *text;

        if (g_McpGlobals.field184 != 1) {
            if (g_McpGlobals.field184 == 2) {
                lines = 2;
                hint = 8;
            } else {
                switch (mcptrans_level) {
                case 16:
                    spaced = 0;
                    hint = 16;
                    break;
                case 17:
                    spaced = 0;
                    hint = 32;
                    break;
                case 18:
                    lines = 3;
                    hint = 48;
                    break;
                case 19:
                    lines = 2;
                    hint = 64;
                    break;
                }
            }
        }
        text = D_01F66FE8;
        while (MCPTRANS_mpHelpHints[hint][0]) {
            if (!first)
                *text++ = '-';
            strcpy(text, MCPTRANS_mpHelpHints[hint]);
            next = hint + 1;
            while (*text)
                text++;
            if (first) {
                for (i = 1; i < lines; i++)
                    *text++ = '\n';
            }
            if (first || spaced)
                *text++ = '\n';
            *text++ = '\n';
            hint = next;
            first = 0;
        }
        *text = 0;
    }

    g_planetTextAlpha = 0.0f;
    m_bDrawParticlesCountdown = 2;
    completion_flag = 0;
    fade_flag = 0;
    D_01EDE35C = 0;
    VEC_SetVec3__FP4VEC3fff(&D_01F66FB0, 0.0f, 0.0f, 5000.0f);
    VEC_SetVec3__FP4VEC3fff(&D_01F66FC0, 550.0f, 550.0f, 550.0f);
    VEC_SetVec3__FP4VEC3fff(&D_01F66EA0, 0.0f, 0.0f, 0.0f);
    D_01F66FE0 = 1;
    D_01F66FDC = 0.0f;
    D_01EDE344 = 0.0f;
    D_01F66F30 = g_identityMatrix;
    D_01F66FD0 = D_01EF0350;

    switch (transition_state) {
    case 0:
        D_01F66EF4 = D_01F66EE8;
        D_01F66F20.x = D_01F66F20.y = D_01F66F20.z = 1.5f;
        VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff(&D_01F66F70, 0.0f, 0.0f);
        Set4(&D_01F66F70.v[3], 0.0f, 0.0f, 0.0f, 1.0f);
        break;
    case 1:
        VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff(&D_01F66F70, 0.0f, 0.0f);
        Set4(&D_01F66F70.v[3], 0.0f, 0.0f, 0.0f, 1.0f);
        D_01F66F20.x = D_01F66F20.y = D_01F66F20.z = 0.2f;
        D_01F66EF4 = 0;
        Set3(&D_01EF0578, 0.0f, 0.0f, 0.0f);
        Set3(&D_01EF0588, 28.0f, 28.0f, 2.0f);
        break;
    case 2:
        VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff(&D_01F66F70, 0.0f, 0.0f);
        Set4(&D_01F66F70.v[3], 0.0f, 0.0f, 0.0f, 1.0f);
        D_01F66EF4 = D_01F66EEC;
        D_01F66F20.x = D_01F66F20.y = D_01F66F20.z = 8.0f;
        Set3(&D_01EF0578, 0.0f, 0.0f, 18.0f);
        Set3(&D_01EF0588, 5.0f, 5.0f, 2.0f);
        D_01F66F00 = D_01EF0360;
        D_01F66FD0 = D_01F66F00;
        break;
    case 3:
        D_01F66EF4 = 0;
        Set3(&D_01F66FD0, 0.0f, 0.0f, 1.0f);
        D_01F66F00 = D_01F66FD0;
        break;
    }

    D_01EDE35C = mcptrans_landing;
    mcptrans_landing = 0;
    transition = 0;
    switch (transition_state) {
    case 3:
        D_01F66EAC = (float)(rand() / 0x7FFFFFFF) * 6.28f;
        D_01F66EB0 = (float)(rand() / 0x7FFFFFFF) * 6.28f;
        break;
    case 0:
        if (D_01EDE35C) {
            index = sceKernelGetSystemTimeLow__Fv() % g_num_land_trans;
            if (index == D_01EF0374.last)
                index = (index + 1) % g_num_land_trans;
            D_01EF0374.last = index;
            transition = g_land_transitions[index];
            D_01F66EAC = fmodf((float)mcptrans_level * (float)mcptrans_level + 4.0f, 6.28f);
            D_01F66EB0 = 0.0f;
        } else {
            index = sceKernelGetSystemTimeLow__Fv() % g_num_fly_trans;
            if (index == D_01EF0374.last)
                index = (index + 1) % g_num_land_trans;
            D_01EF0374.last = index;
            transition = g_fly_transitions[index];
            D_01F66EAC = (float)(sceKernelGetSystemTimeLow__Fv() % 6280) / 1000.0f;
            D_01F66EB0 = 0.0f;
        }
        break;
    case 1:
        if (D_01EDE35C) {
            index = sceKernelGetSystemTimeLow__Fv() % g_num_clank_land_trans;
            if (index == D_01EF0374.last)
                index = (index + 1) % g_num_land_trans;
            D_01EF0374.last = index;
            transition = g_clank_land_transitions[index];
            D_01F66EAC = fmodf((float)mcptrans_level * (float)mcptrans_level + 4.0f, 6.28f);
        } else {
            index = sceKernelGetSystemTimeLow__Fv() % g_num_clank_trans;
            if (index == D_01EF0374.last)
                index = (index + 1) % g_num_land_trans;
            D_01EF0374.last = index;
            transition = g_clank_transitions[index];
            D_01F66EAC = (float)(sceKernelGetSystemTimeLow__Fv() % 6280) / 1000.0f;
        }
        break;
    }

    if (transition != 0) {
        D_01F677E8.keys = transition->keys;
        D_01EF036C = transition->speed * 0.75f;
        D_01F66FD0 = transition->camera;
        D_01F66F00 = transition->keys[0].position;
        D_01F66F10 = transition->offset;
        Add3(&D_01F66F00, &D_01F66F00, &D_01F66F10);
    }
}
