/* LEVEL_24:0x030638 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct A {
    char pad[0x14];
    float scale;
} A;

extern A *D_001C527C;
extern A *D_001C5280;
extern A *D_001C5284;
extern A *D_001C528C;
extern A *D_001C5290;
extern A *D_001C5294;
extern A *D_001C5298;
extern A *D_001C52A0[3];
extern A *D_001C52AC;

extern struct GDE_Sound *func_11FB68(unsigned hash);

void func_030638(void)
{
    if (!D_001C527C)
        {
            struct GDE_Sound *resolved_sound = func_11FB68(0x1298E61B);
            D_001C527C = (A *)resolved_sound;
        }
    if (!D_001C5280)
        {
            struct GDE_Sound *resolved_sound = func_11FB68(0xF4F95945);
            D_001C5280 = (A *)resolved_sound;
        }
    if (!D_001C5284)
        {
            struct GDE_Sound *resolved_sound = func_11FB68(0x090979AC);
            D_001C5284 = (A *)resolved_sound;
        }
    if (!D_001C528C)
        {
            struct GDE_Sound *resolved_sound = func_11FB68(0xF5F63C3D);
            D_001C528C = (A *)resolved_sound;
        }
    if (!D_001C5290)
        {
            struct GDE_Sound *resolved_sound = func_11FB68(0x5B9C5FD5);
            D_001C5290 = (A *)resolved_sound;
        }
    if (!D_001C5294)
        {
            struct GDE_Sound *resolved_sound = func_11FB68(0x4DABDBB6);
            D_001C5294 = (A *)resolved_sound;
        }
    if (!D_001C5298)
        {
            struct GDE_Sound *resolved_sound = func_11FB68(0xB84BF700);
            D_001C5298 = (A *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_11FB68(0xC8DA3575);
        D_001C52A0[0] = (A *)resolved_sound;
    }
    if (D_001C52A0[0])
        D_001C52A0[0]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_11FB68(0x23ED8E76);
        D_001C52A0[1] = (A *)resolved_sound;
    }
    if (D_001C52A0[1])
        D_001C52A0[1]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_11FB68(0xCC2FE548);
        D_001C52A0[2] = (A *)resolved_sound;
    }
    if (D_001C52A0[2])
        D_001C52A0[2]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_11FB68(0x8569B635);
        D_001C52AC = (A *)resolved_sound;
    }
    if (D_001C52AC)
        D_001C52AC->scale *= 0.7f;
}
