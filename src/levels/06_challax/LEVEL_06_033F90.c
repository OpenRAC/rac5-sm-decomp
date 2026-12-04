/* LEVEL_06:0x033F90 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct A {
    char pad[0x14];
    float scale;
} A;

extern A *D_001E34FC;
extern A *D_001E3500;
extern A *D_001E3504;
extern A *D_001E350C;
extern A *D_001E3510;
extern A *D_001E3514;
extern A *D_001E3518;
extern A *D_001E3520[3];
extern A *D_001E352C;

extern struct GDE_Sound *func_1206C0(unsigned hash);

void func_033F90(void)
{
    if (!D_001E34FC)
        {
            struct GDE_Sound *resolved_sound = func_1206C0(0x1298E61B);
            D_001E34FC = (A *)resolved_sound;
        }
    if (!D_001E3500)
        {
            struct GDE_Sound *resolved_sound = func_1206C0(0xF4F95945);
            D_001E3500 = (A *)resolved_sound;
        }
    if (!D_001E3504)
        {
            struct GDE_Sound *resolved_sound = func_1206C0(0x090979AC);
            D_001E3504 = (A *)resolved_sound;
        }
    if (!D_001E350C)
        {
            struct GDE_Sound *resolved_sound = func_1206C0(0xF5F63C3D);
            D_001E350C = (A *)resolved_sound;
        }
    if (!D_001E3510)
        {
            struct GDE_Sound *resolved_sound = func_1206C0(0x5B9C5FD5);
            D_001E3510 = (A *)resolved_sound;
        }
    if (!D_001E3514)
        {
            struct GDE_Sound *resolved_sound = func_1206C0(0x4DABDBB6);
            D_001E3514 = (A *)resolved_sound;
        }
    if (!D_001E3518)
        {
            struct GDE_Sound *resolved_sound = func_1206C0(0xB84BF700);
            D_001E3518 = (A *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_1206C0(0xC8DA3575);
        D_001E3520[0] = (A *)resolved_sound;
    }
    if (D_001E3520[0])
        D_001E3520[0]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_1206C0(0x23ED8E76);
        D_001E3520[1] = (A *)resolved_sound;
    }
    if (D_001E3520[1])
        D_001E3520[1]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_1206C0(0xCC2FE548);
        D_001E3520[2] = (A *)resolved_sound;
    }
    if (D_001E3520[2])
        D_001E3520[2]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_1206C0(0x8569B635);
        D_001E352C = (A *)resolved_sound;
    }
    if (D_001E352C)
        D_001E352C->scale *= 0.7f;
}
