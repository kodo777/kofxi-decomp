#include "symbols.h"

extern char s_4045e8[], s_4045f8[], s_404608[], s_404618[];

/* file_buildCharaUniPath 0x32D010, 144 bytes */
/* desc: Formats the .UNI file path for a character number according to the first settings option. */
void file_buildCharaUniPath(int a, int n)
{
    if (g_settings.opt0 == 0) {
        if (n < 24) {
            FUN_001297c8(a, s_4045e8, n);
        } else {
            FUN_001297c8(a, s_4045f8, n);
        }
    } else {
        if (n < 24) {
            FUN_001297c8(a, s_404608, n);
        } else {
            FUN_001297c8(a, s_404618, n);
        }
    }
}
