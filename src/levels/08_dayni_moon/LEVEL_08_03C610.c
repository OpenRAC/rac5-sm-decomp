/* LEVEL_08:0x03C610 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct A {
    char pad[0x14];
    float scale;
} A;

extern A *D_0023D4BC;
extern A *D_0023D4C0;
extern A *D_0023D4C4;
extern A *D_0023D4CC;
extern A *D_0023D4D0;
extern A *D_0023D4D4;
extern A *D_0023D4D8;
extern A *D_0023D4E0[3];
extern A *D_0023D4EC;

extern struct GDE_Sound *func_13B5A0(unsigned hash);

void func_03C610(void)
{
    if (!D_0023D4BC)
        {
            struct GDE_Sound *resolved_sound = func_13B5A0(0x1298E61B);
            D_0023D4BC = (A *)resolved_sound;
        }
    if (!D_0023D4C0)
        {
            struct GDE_Sound *resolved_sound = func_13B5A0(0xF4F95945);
            D_0023D4C0 = (A *)resolved_sound;
        }
    if (!D_0023D4C4)
        {
            struct GDE_Sound *resolved_sound = func_13B5A0(0x090979AC);
            D_0023D4C4 = (A *)resolved_sound;
        }
    if (!D_0023D4CC)
        {
            struct GDE_Sound *resolved_sound = func_13B5A0(0xF5F63C3D);
            D_0023D4CC = (A *)resolved_sound;
        }
    if (!D_0023D4D0)
        {
            struct GDE_Sound *resolved_sound = func_13B5A0(0x5B9C5FD5);
            D_0023D4D0 = (A *)resolved_sound;
        }
    if (!D_0023D4D4)
        {
            struct GDE_Sound *resolved_sound = func_13B5A0(0x4DABDBB6);
            D_0023D4D4 = (A *)resolved_sound;
        }
    if (!D_0023D4D8)
        {
            struct GDE_Sound *resolved_sound = func_13B5A0(0xB84BF700);
            D_0023D4D8 = (A *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0xC8DA3575);
        D_0023D4E0[0] = (A *)resolved_sound;
    }
    if (D_0023D4E0[0])
        D_0023D4E0[0]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0x23ED8E76);
        D_0023D4E0[1] = (A *)resolved_sound;
    }
    if (D_0023D4E0[1])
        D_0023D4E0[1]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0xCC2FE548);
        D_0023D4E0[2] = (A *)resolved_sound;
    }
    if (D_0023D4E0[2])
        D_0023D4E0[2]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0x8569B635);
        D_0023D4EC = (A *)resolved_sound;
    }
    if (D_0023D4EC)
        D_0023D4EC->scale *= 0.7f;
}
