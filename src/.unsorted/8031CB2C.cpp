#include ".unsorted/8031C124.hpp"

#include <cstdarg>
#include <cstdio>

extern "C" {

u32 lbl_806402E8;

// TODO Sets the mask of the Unk8031CB34 levels that are printed; the game passes 0.
void fn_8031CB2C(s32 arg0) {
    lbl_806402E8 = arg0;
}

// TODO Prints a message of the library after the name of its level.
void fn_8031CB34(s32 level, const char *format, ...) {
    va_list args;

    if (level & lbl_806402E8) {
        switch (level) {
            case DWC_INFO:        printf("DWC_INFO     :"); break;
            case DWC_ERROR:       printf("++DWC_ERROR  :"); break;
            case DWC_DEBUG:       printf("DWC_DEBUG    :"); break;
            case DWC_WARN:        printf("DWC_WARN     :"); break;
            case DWC_ACHECK:      printf("DWC_ACHECK   :"); break;
            case DWC_LOGIN:       printf("DWC_LOGIN    :"); break;
            case DWC_MATCH_NN:    printf("DWC_MATCH_NN :"); break;
            case DWC_MATCH_GT2:   printf("DWC_MATCH_GT2:"); break;
            case DWC_TRANSPORT:   printf("DWC_TRANSPORT:"); break;
            case DWC_QR2_REQ:     printf("DWC_QR2_REQ  :"); break;
            case DWC_SB_UPDATE:   printf("DWC_SB_UPDATE:"); break;
            case DWC_SEND:        printf("DWC_SEND     :"); break;
            case DWC_RECV:        printf("DWC_RECV     :"); break;
            case DWC_UPDATE_SV:   printf("DWC_UPDATE_SV:"); break;
            case DWC_CONNECTINET: printf("DWC_CONNECTINET:"); break;
            case DWC_AUTH:        printf("DWC_AUTH     :"); break;
            case DWC_AC:          printf("DWC_AC       :"); break;
            case DWC_BM:          printf("DWC_BM       :"); break;
            case DWC_UTIL:        printf("DWC_UTIL     :"); break;
            case DWC_OPTION_CF:   printf("DWC_OPTION_CF:"); break;
            case DWC_GAMESPY:     printf("DWC_GAMESPY  :"); break;
            default:              printf("DWC_UNKNOWN  :"); break;
        }
        va_start(args, format);
        vprintf(format, args);
        va_end(args);
    }
}

} // extern "C"
