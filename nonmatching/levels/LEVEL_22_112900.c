/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_22.REL:112900 552/556 B, 90 different words, first +0x74.
 * LEVEL_23.REL:139CB8 552/556 B, 99 different words, first +0x4.
 * Retry when the following can be checked against retail.
 * Investigate the first state/material-store scheduling difference and bind local addresses independently in the two modules.
 */

typedef struct {
    char pad00[0x1C];
    float volume, pitch;
} Sound;

typedef struct {
    char pad00[0x100];
    int limit;
    float value104, value108, value10C;
    int materialIndex;
    float value114, value118, value11C;
    int enabled, visible, color;
    float value12C, value130, value134, value138, value13C, value140;
    unsigned int material0, material1;
    void *mesh;
    int points;
    int pending;
    int handle0, handle1, handle2;
    unsigned int material2, material3, material4;
    Sound *sound0, *sound1, *sound2;
} MineGlobals;

extern MineGlobals D_002E7278;
extern unsigned int D_001ED980[];
extern char D_00178788[];
extern void *func_0EB458(int, int, int, char *, int);
extern void func_08D858(void *, int, int, int, float, float);
extern int func_063738(unsigned int);
extern void func_143A58(int *, unsigned int, int *, int, int);
extern void func_1440B0(int *, unsigned int);
extern int func_100C58(unsigned int);

void func_112900(void)
{
    MineGlobals *mine = &D_002E7278;

    mine->points = 206;
    mine->mesh = func_0EB458(16, 0x26A0, 0, D_00178788, 0x3D0);
    func_08D858(mine->mesh, mine->points, 10, 10, 0.0f, 3.1415927410125732421875f);
    mine->material1 = (D_001ED980[13] << 16) | 0xE000204Du;
    mine->material0 = (D_001ED980[26] << 16) | 0xE000204Du;
    mine->limit = 12;
    mine->value108 = 1.0f;
    mine->value10C = 0.25f;
    mine->value104 = 0.25f;
    mine->materialIndex = func_063738(mine->material1);

    mine->material2 = (D_001ED980[124] << 16) | 0x580064D9u;
    mine->material3 = (D_001ED980[126] << 16) | 0x580024D9u;
    mine->material4 = (D_001ED980[26] << 16) | 0x580020D9u;
    mine->value114 = 0.03f;
    mine->visible = 1;
    mine->color = (int)0xFFFFC8C8u;
    mine->value130 = 0.3f;
    mine->value134 = 0.01f;
    mine->value138 = 0.02f;
    mine->value13C = 0.5f;
    mine->value140 = 0.75f;
    mine->value118 = 0.01f;
    mine->value11C = 0.01f;
    mine->enabled = 1;
    mine->value12C = 0.3f;
    mine->pending = 0;
    func_143A58(&mine->handle0, mine->material2, &mine->handle1, mine->material3, 0);
    func_1440B0(&mine->handle2, mine->material4);

    mine->sound0 = (Sound *)func_100C58(0x7106D955u);
    if (mine->sound0) {
        mine->sound0->volume = 20.0f;
        mine->sound0->pitch = 0.4f;
    }
    mine->sound1 = (Sound *)func_100C58(0xB7721099u);
    mine->sound2 = (Sound *)func_100C58(0x486517EAu);
    if (mine->sound2)
        mine->sound2->volume = 35.0f;
}
