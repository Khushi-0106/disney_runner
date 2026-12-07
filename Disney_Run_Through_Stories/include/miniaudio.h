#ifndef MINIAUDIO_H
#define MINIAUDIO_H

#ifdef _WIN32
#include <windows.h>
#include <mmsystem.h>
#endif
#include <stdio.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int ma_result;
#define MA_SUCCESS 0
#define MA_ERROR   -1

typedef struct {
    int initialized;
} ma_engine;

static inline ma_result ma_engine_init(void* pConfig, ma_engine* pEngine) {
    if (pEngine) pEngine->initialized = 1;
    return MA_SUCCESS;
}

static inline void ma_engine_uninit(ma_engine* pEngine) {
    if (pEngine) pEngine->initialized = 0;
}

static inline ma_result ma_engine_play_sound(ma_engine* pEngine, const char* pFilePath, void* pSoundGroup) {
#ifdef _WIN32
    if (pFilePath) {
        PlaySoundA(pFilePath, NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
    }
#endif
    return MA_SUCCESS;
}

#ifdef __cplusplus
}
#endif

#endif // MINIAUDIO_H
