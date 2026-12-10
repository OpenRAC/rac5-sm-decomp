/* USA LEVEL_17.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_118580.c
   (LEVEL_16.REL 0x118580), placed at 0x117F30..+136. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_16:0x118580 -- finds a record by key, replaces it with the last record and shrinks the count. */
typedef struct {
    unsigned int key;
    int w4;
    int w8;
    int wC;
    int w10;
} Rec;

extern int D_002D13C0;
extern Rec D_002D11E0[];

void func_118580(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_002D13C0; i++) {
        if (D_002D11E0[i].key == key) {
            D_002D13C0 = D_002D13C0 - 1;
            D_002D11E0[i] = D_002D11E0[D_002D13C0];
            return;
        }
    }
}
