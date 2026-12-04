/* LEVEL_09:0x033D48 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct A {
    char pad[0x14];
    float scale;
} A;

extern A *D_001DE3FC;
extern A *D_001DE400;
extern A *D_001DE404;
extern A *D_001DE40C;
extern A *D_001DE410;
extern A *D_001DE414;
extern A *D_001DE418;
extern A *D_001DE420[3];
extern A *D_001DE42C;

extern struct GDE_Sound *func_123000(unsigned hash);

void func_033D48(void)
{
    if (!D_001DE3FC)
        {
            struct GDE_Sound *resolved_sound = func_123000(0x1298E61B);
            D_001DE3FC = (A *)resolved_sound;
        }
    if (!D_001DE400)
        {
            struct GDE_Sound *resolved_sound = func_123000(0xF4F95945);
            D_001DE400 = (A *)resolved_sound;
        }
    if (!D_001DE404)
        {
            struct GDE_Sound *resolved_sound = func_123000(0x090979AC);
            D_001DE404 = (A *)resolved_sound;
        }
    if (!D_001DE40C)
        {
            struct GDE_Sound *resolved_sound = func_123000(0xF5F63C3D);
            D_001DE40C = (A *)resolved_sound;
        }
    if (!D_001DE410)
        {
            struct GDE_Sound *resolved_sound = func_123000(0x5B9C5FD5);
            D_001DE410 = (A *)resolved_sound;
        }
    if (!D_001DE414)
        {
            struct GDE_Sound *resolved_sound = func_123000(0x4DABDBB6);
            D_001DE414 = (A *)resolved_sound;
        }
    if (!D_001DE418)
        {
            struct GDE_Sound *resolved_sound = func_123000(0xB84BF700);
            D_001DE418 = (A *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_123000(0xC8DA3575);
        D_001DE420[0] = (A *)resolved_sound;
    }
    if (D_001DE420[0])
        D_001DE420[0]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_123000(0x23ED8E76);
        D_001DE420[1] = (A *)resolved_sound;
    }
    if (D_001DE420[1])
        D_001DE420[1]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_123000(0xCC2FE548);
        D_001DE420[2] = (A *)resolved_sound;
    }
    if (D_001DE420[2])
        D_001DE420[2]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_123000(0x8569B635);
        D_001DE42C = (A *)resolved_sound;
    }
    if (D_001DE42C)
        D_001DE42C->scale *= 0.7f;
}
