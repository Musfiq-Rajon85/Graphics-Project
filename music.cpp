#include "music.h"
#include <windows.h>
#include <mmsystem.h>

#pragma comment(lib, "winmm.lib")

void startMusic()
{
    PlaySound(TEXT("bg_music.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
}

void stopMusic()
{
    PlaySound(NULL, NULL, 0);
}

void playCollisionSound()
{
    PlaySound(TEXT("collision.wav"), NULL, SND_FILENAME | SND_ASYNC);
}


