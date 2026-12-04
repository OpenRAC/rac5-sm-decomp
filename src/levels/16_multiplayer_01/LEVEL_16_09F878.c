int func_09F878(unsigned short a0)
{
    int a1 = 1;

    if (a0 != 0x2122) {
        if (a0 >= 0x100) {
            a1 = 0;
        } else {
            unsigned int hi = a0 >> 4;
            unsigned int lo = a0 & 0xF;
            switch (hi) {
            case 7:
                if (lo == 0xF) {
                    a1 = 0;
                }
                break;
            case 10:
                switch (lo) {
                case 0:
                case 6:
                case 8:
                case 10:
                case 11:
                case 12:
                case 15:
                    a1 = 0;
                    break;
                }
                break;
            case 11:
                if (lo != 2 && lo != 0xF) {
                    a1 = 0;
                }
                break;
            }
        }
    }
    return a1;
}
