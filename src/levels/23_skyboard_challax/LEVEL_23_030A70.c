/* LEVEL_23:0x030A70 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct A {
    char pad[0x14];
    float scale;
} A;

extern A *D_001C79FC;
extern A *D_001C7A00;
extern A *D_001C7A04;
extern A *D_001C7A0C;
extern A *D_001C7A10;
extern A *D_001C7A14;
extern A *D_001C7A18;
extern A *D_001C7A20[3];
extern A *D_001C7A2C;

extern struct GDE_Sound *func_11AEE0(unsigned hash);

void func_030A70(void)
{
    if (!D_001C79FC)
        {
            struct GDE_Sound *resolved_sound = func_11AEE0(0x1298E61B);
            D_001C79FC = (A *)resolved_sound;
        }
    if (!D_001C7A00)
        {
            struct GDE_Sound *resolved_sound = func_11AEE0(0xF4F95945);
            D_001C7A00 = (A *)resolved_sound;
        }
    if (!D_001C7A04)
        {
            struct GDE_Sound *resolved_sound = func_11AEE0(0x090979AC);
            D_001C7A04 = (A *)resolved_sound;
        }
    if (!D_001C7A0C)
        {
            struct GDE_Sound *resolved_sound = func_11AEE0(0xF5F63C3D);
            D_001C7A0C = (A *)resolved_sound;
        }
    if (!D_001C7A10)
        {
            struct GDE_Sound *resolved_sound = func_11AEE0(0x5B9C5FD5);
            D_001C7A10 = (A *)resolved_sound;
        }
    if (!D_001C7A14)
        {
            struct GDE_Sound *resolved_sound = func_11AEE0(0x4DABDBB6);
            D_001C7A14 = (A *)resolved_sound;
        }
    if (!D_001C7A18)
        {
            struct GDE_Sound *resolved_sound = func_11AEE0(0xB84BF700);
            D_001C7A18 = (A *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_11AEE0(0xC8DA3575);
        D_001C7A20[0] = (A *)resolved_sound;
    }
    if (D_001C7A20[0])
        D_001C7A20[0]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_11AEE0(0x23ED8E76);
        D_001C7A20[1] = (A *)resolved_sound;
    }
    if (D_001C7A20[1])
        D_001C7A20[1]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_11AEE0(0xCC2FE548);
        D_001C7A20[2] = (A *)resolved_sound;
    }
    if (D_001C7A20[2])
        D_001C7A20[2]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_11AEE0(0x8569B635);
        D_001C7A2C = (A *)resolved_sound;
    }
    if (D_001C7A2C)
        D_001C7A2C->scale *= 0.7f;
}
