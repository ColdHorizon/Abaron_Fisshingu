#ifndef MUSIC_MANAGER_H
#define MUSIC_MANAGER_H
#include <grrmod.h>
#include "beyond__ambient_it.h"
#include "beyond__ultra_it.h"
#include "mega_destructionModified_xm.h"
#include "technicolor_combustionModified8Bit_it.h"
class MusicManager {
public:
    int changeMusic =0;
    void unloadMusic()
    {
        GRRMOD_Stop();
        GRRMOD_Unload();
    }
    void ActivateMenuMusic()
    {
        GRRMOD_SetMOD(beyond__ambient_it, beyond__ambient_it_size);
        GRRMOD_SetVolume(64, 64);
        GRRMOD_Start();
    }
    void ActivateGameMusic()
    {
        GRRMOD_SetMOD(beyond__ultra_it, beyond__ultra_it_size);
        GRRMOD_SetVolume(64, 64);
        GRRMOD_Start();
    }
    void ActivateBattleMusic()
    {
        GRRMOD_SetMOD(technicolor_combustionModified8Bit_it, technicolor_combustionModified8Bit_it_size);
        GRRMOD_SetVolume(64, 64);
        GRRMOD_Start();
    }
    void ActivateMonsterMusic()
    {
        GRRMOD_SetMOD(mega_destructionModified_xm, mega_destructionModified_xm_size);
        GRRMOD_SetVolume(64, 64);
        GRRMOD_Start();
    }

};

#endif // MUSIC_MANAGER_H