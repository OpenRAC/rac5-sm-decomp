/*
 * USA boot interval [0x01EC53B8, 0x01EC5728).
 * The isolated SN link with gnu-ee-trial emits 752 of 880 body bytes.
 * 175 word positions differ, starting at +0x4.
 * Identify a return-value control flow that preserves the distinct retail
 * branch exits under a measured compiler route.
 */

/* Translate memory-card command results into boot error codes. */
#define MC_ERROR(code) ((int)(0x81080000U | (code)))

int sceMcConvertError(int command, int result)
{
    if (result >= 0) {
        return result;
    }
    if (command == 32) {
        return 0;
    }
    if (result == -1) {
        return MC_ERROR(0x9003);
    }
    if (result == -2) {
        return MC_ERROR(0x2F);
    }
    if (result == -3) {
        if (command == 5) {
            return 5;
        }
        return command == 22 ? 5 : MC_ERROR(0x1C);
    }
    if (result == -4) {
        if (command == 15 || command == 12 || command == 13 || command == 2) {
            return MC_ERROR(0x02);
        }
        if (command == 11) {
            return MC_ERROR(0x11);
        }
        if (command == 19) {
            return MC_ERROR(0x02);
        }
        if (command == 10 || command == 5 || command == 22 ||
            command == 3 || command == 4) {
            return MC_ERROR(0x09);
        }
        if (command == 6) {
            return MC_ERROR(0x09);
        }
        return command == 27 ? MC_ERROR(0x09) : MC_ERROR(0x02);
    }
    if (result == -5) {
        if (command == 13 || command == 18 || command == 2 ||
            command == 5 || command == 22) {
            return MC_ERROR(0x0D);
        }
        if (command == 6) {
            return MC_ERROR(0x0D);
        }
        return command == 27 ? MC_ERROR(0x0D) : MC_ERROR(0x6F);
    }
    if (result == -6) {
        if (command == 13) {
            return MC_ERROR(0x05);
        }
        return command == 12 ? MC_ERROR(0x05) : MC_ERROR(0x5A);
    }
    if (result == -7) {
        return MC_ERROR(0x18);
    }
    if (result == -8) {
        return MC_ERROR(0x05);
    }
    if (result == -100) {
        return MC_ERROR(0x8001);
    }
    if (result == -101) {
        return MC_ERROR(0x8003);
    }
    if (result == -91) {
        return MC_ERROR(0x800A);
    }
    if (result == -120 || result == -121) {
        return MC_ERROR(0x8009);
    }
    if (result == -200) {
        return MC_ERROR(0x10);
    }
    if (result == -210 || result == -403) {
        return MC_ERROR(0x16);
    }
    if (result == -9 || result == -40) {
        return MC_ERROR(0x05);
    }
    if (result == -10 || result == -11 || result == -12 ||
        result == -13 || result == -14 || result == -15 ||
        result == -41 || result == -42) {
        return MC_ERROR(0x13);
    }
    return MC_ERROR(0x13);
}
