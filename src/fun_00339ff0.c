#include "symbols.h"

/* practice_clampOpts 0x339FF0, 560 bytes */
void practice_clampOpts(void)
{
    if (g_practice.o0 == 0) {
        switch (g_practice.o1) {
        case 0:
        case 11:
            break;
        case 9:
            switch (g_practice.o2) {
            case 7:
                g_practice.o2 = 0;
                break;
            }
            break;
        case 10:
            switch (g_practice.o2) {
            case 7:
            case 5:
                g_practice.o2 = 0;
                break;
            }
            switch (g_practice.o4) {
            case 1:
            case 2:
            case 5:
            case 6:
            case 7:
                g_practice.o4 = 0;
                break;
            }
            break;
        case 1:
            switch (g_practice.o2) {
            case 6:
            case 7:
            case 5:
                g_practice.o2 = 0;
                break;
            }
            break;
        case 7:
        case 8:
            switch (g_practice.o1) {
            case 6:
                g_practice.o2 = 0;
                break;
            }
            switch (g_practice.o2) {
            case 6:
            case 7:
            case 5:
                g_practice.o2 = 0;
                break;
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            switch (g_practice.o2) {
            case 6:
            case 7:
            case 5:
                g_practice.o2 = 0;
                break;
            }
            switch (g_practice.o4) {
            case 1:
            case 2:
            case 3:
            case 5:
            case 6:
                g_practice.o4 = 0;
                break;
            }
            break;
        }
    }
}
