/* LEVEL_22:0x02D490 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct A {
    char pad[0x14];
    float scale;
} A;

extern A *D_0015397C;
extern A *D_00153980;
extern A *D_00153984;
extern A *D_0015398C;
extern A *D_00153990;
extern A *D_00153994;
extern A *D_00153998;
extern A *D_001539A0[3];
extern A *D_001539AC;

extern struct GDE_Sound *func_100C58(unsigned hash);

void func_02D490(void)
{
    if (!D_0015397C)
        {
            struct GDE_Sound *resolved_sound = func_100C58(0x1298E61B);
            D_0015397C = (A *)resolved_sound;
        }
    if (!D_00153980)
        {
            struct GDE_Sound *resolved_sound = func_100C58(0xF4F95945);
            D_00153980 = (A *)resolved_sound;
        }
    if (!D_00153984)
        {
            struct GDE_Sound *resolved_sound = func_100C58(0x090979AC);
            D_00153984 = (A *)resolved_sound;
        }
    if (!D_0015398C)
        {
            struct GDE_Sound *resolved_sound = func_100C58(0xF5F63C3D);
            D_0015398C = (A *)resolved_sound;
        }
    if (!D_00153990)
        {
            struct GDE_Sound *resolved_sound = func_100C58(0x5B9C5FD5);
            D_00153990 = (A *)resolved_sound;
        }
    if (!D_00153994)
        {
            struct GDE_Sound *resolved_sound = func_100C58(0x4DABDBB6);
            D_00153994 = (A *)resolved_sound;
        }
    if (!D_00153998)
        {
            struct GDE_Sound *resolved_sound = func_100C58(0xB84BF700);
            D_00153998 = (A *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_100C58(0xC8DA3575);
        D_001539A0[0] = (A *)resolved_sound;
    }
    if (D_001539A0[0])
        D_001539A0[0]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_100C58(0x23ED8E76);
        D_001539A0[1] = (A *)resolved_sound;
    }
    if (D_001539A0[1])
        D_001539A0[1]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_100C58(0xCC2FE548);
        D_001539A0[2] = (A *)resolved_sound;
    }
    if (D_001539A0[2])
        D_001539A0[2]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_100C58(0x8569B635);
        D_001539AC = (A *)resolved_sound;
    }
    if (D_001539AC)
        D_001539AC->scale *= 0.7f;
}
