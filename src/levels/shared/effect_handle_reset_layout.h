typedef struct { int handle; char pad04[0xC]; int table[5]; } Fx;
typedef struct { char pad00[0x45]; unsigned char b45; unsigned char b46; char pad47[0x58 - 0x47]; Fx *fx; char pad5C[0x70 - 0x5C]; int w70; } Obj;
