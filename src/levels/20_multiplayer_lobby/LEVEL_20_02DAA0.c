/* LEVEL_20:0x02DAA0 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct A {
    char pad[0x14];
    float scale;
} A;

extern A *D_00104814;
extern A *D_00104818;
extern A *D_0010481C;
extern A *D_00104824;
extern A *D_00104828;
extern A *D_0010482C;
extern A *D_00104830;
extern A *D_00104838[3];
extern A *D_00104844;

extern struct GDE_Sound *func_0DEBE0(unsigned hash);

void func_02DAA0(void)
{
    if (!D_00104814)
        {
            struct GDE_Sound *resolved_sound = func_0DEBE0(0x1298E61B);
            D_00104814 = (A *)resolved_sound;
        }
    if (!D_00104818)
        {
            struct GDE_Sound *resolved_sound = func_0DEBE0(0xF4F95945);
            D_00104818 = (A *)resolved_sound;
        }
    if (!D_0010481C)
        {
            struct GDE_Sound *resolved_sound = func_0DEBE0(0x090979AC);
            D_0010481C = (A *)resolved_sound;
        }
    if (!D_00104824)
        {
            struct GDE_Sound *resolved_sound = func_0DEBE0(0xF5F63C3D);
            D_00104824 = (A *)resolved_sound;
        }
    if (!D_00104828)
        {
            struct GDE_Sound *resolved_sound = func_0DEBE0(0x5B9C5FD5);
            D_00104828 = (A *)resolved_sound;
        }
    if (!D_0010482C)
        {
            struct GDE_Sound *resolved_sound = func_0DEBE0(0x4DABDBB6);
            D_0010482C = (A *)resolved_sound;
        }
    if (!D_00104830)
        {
            struct GDE_Sound *resolved_sound = func_0DEBE0(0xB84BF700);
            D_00104830 = (A *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_0DEBE0(0xC8DA3575);
        D_00104838[0] = (A *)resolved_sound;
    }
    if (D_00104838[0])
        D_00104838[0]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_0DEBE0(0x23ED8E76);
        D_00104838[1] = (A *)resolved_sound;
    }
    if (D_00104838[1])
        D_00104838[1]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_0DEBE0(0xCC2FE548);
        D_00104838[2] = (A *)resolved_sound;
    }
    if (D_00104838[2])
        D_00104838[2]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_0DEBE0(0x8569B635);
        D_00104844 = (A *)resolved_sound;
    }
    if (D_00104844)
        D_00104844->scale *= 0.7f;
}
