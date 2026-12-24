#pragma once

#include <revolution.h>

class GScamera;
class GSparticle;
class GStexture;
class GSvolume;
struct GSvec;

// Called when a particle hits a volume.
typedef BOOL (*Unk802054E0Callback)(
    GSparticle *particle, GSvolume *volume, GSvec *hitNormal, GSvec *hitPos, f32 hitRatio);

void fn_80204058();
void fn_80204270();
void fn_802042E0(f32 deltaTime);
void fn_802046E0(GScamera *camera);
void fn_802054E0(Unk802054E0Callback callback);
void fn_80204814(BOOL force, bool twoColors, bool transition, bool arg3);
void fn_80204FB8(u32 blendMode);
void fn_80205420(u32 slot,
                 GStexture *texture,
                 GXTexWrapMode wrapS,
                 GXTexWrapMode wrapT,
                 GXTexFilter minFilter,
                 GXTexFilter magFilter);
