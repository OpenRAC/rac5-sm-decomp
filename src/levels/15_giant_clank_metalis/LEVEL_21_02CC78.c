/* LEVEL_21:0x02CC78 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct A {
    char pad[0x14];
    float scale;
} A;

extern A *D_0014927C;
extern A *D_00149280;
extern A *D_00149284;
extern A *D_0014928C;
extern A *D_00149290;
extern A *D_00149294;
extern A *D_00149298;
extern A *D_001492A0[3];
extern A *D_001492AC;

extern struct GDE_Sound *func_0EDE90(unsigned hash);

void func_02CC78(void)
{
    if (!D_0014927C)
        {
            struct GDE_Sound *resolved_sound = func_0EDE90(0x1298E61B);
            D_0014927C = (A *)resolved_sound;
        }
    if (!D_00149280)
        {
            struct GDE_Sound *resolved_sound = func_0EDE90(0xF4F95945);
            D_00149280 = (A *)resolved_sound;
        }
    if (!D_00149284)
        {
            struct GDE_Sound *resolved_sound = func_0EDE90(0x090979AC);
            D_00149284 = (A *)resolved_sound;
        }
    if (!D_0014928C)
        {
            struct GDE_Sound *resolved_sound = func_0EDE90(0xF5F63C3D);
            D_0014928C = (A *)resolved_sound;
        }
    if (!D_00149290)
        {
            struct GDE_Sound *resolved_sound = func_0EDE90(0x5B9C5FD5);
            D_00149290 = (A *)resolved_sound;
        }
    if (!D_00149294)
        {
            struct GDE_Sound *resolved_sound = func_0EDE90(0x4DABDBB6);
            D_00149294 = (A *)resolved_sound;
        }
    if (!D_00149298)
        {
            struct GDE_Sound *resolved_sound = func_0EDE90(0xB84BF700);
            D_00149298 = (A *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_0EDE90(0xC8DA3575);
        D_001492A0[0] = (A *)resolved_sound;
    }
    if (D_001492A0[0])
        D_001492A0[0]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_0EDE90(0x23ED8E76);
        D_001492A0[1] = (A *)resolved_sound;
    }
    if (D_001492A0[1])
        D_001492A0[1]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_0EDE90(0xCC2FE548);
        D_001492A0[2] = (A *)resolved_sound;
    }
    if (D_001492A0[2])
        D_001492A0[2]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_0EDE90(0x8569B635);
        D_001492AC = (A *)resolved_sound;
    }
    if (D_001492AC)
        D_001492AC->scale *= 0.7f;
}
