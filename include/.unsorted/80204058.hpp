#pragma once

#include "gs/GSmath.hpp"

#include <revolution.h>

class GScamera;
class GSparticle;
class GStexture;
class GSvolume;
struct _UnkParticleStruct_1;

// Called when a particle hits a volume.
typedef BOOL (*Unk802054E0Callback)(
    GSparticle *particle, GSvolume *volume, GSvec *hitNormal, GSvec *hitPos, f32 hitRatio);

// TODO Names
extern GSmtx lbl_804921F0;                 // the view matrix
extern GSquat lbl_80492220;                // the rotation of the camera
extern GSvec lbl_80492230;                 // the position of the camera
extern GSvec lbl_8049223C;                 // the direction of the camera
extern GSvec lbl_80492248;                 // its up vector
extern GSvec lbl_80492254;                 // its right vector
extern _UnkParticleStruct_1 *lbl_8063F488; // the list of the effects
extern f32 lbl_8063F48C;                   // the distance of the near plane
extern bool lbl_8063F490;                  // the effects are drawn on the screen, without a camera
extern Unk802054E0Callback lbl_8063F494;   // called when a particle hits a volume
extern s32 lbl_8063F498;                   // the pass that is drawn

void fn_80204058();
void fn_80204270();
void fn_802042E0(f32 deltaTime);
void fn_802043B0(GScamera *camera);
void fn_802044C4();
void fn_802046E0(GScamera *camera);
void fn_802054E0(Unk802054E0Callback callback);
void fn_80204814(BOOL force, bool twoColors, bool transition, bool arg3);
void fn_80204FB8(u32 blendMode);
void fn_80205278(u32 arg0);
void fn_80205420(u8 slot,
                 GStexture *texture,
                 GXTexWrapMode wrapS,
                 GXTexWrapMode wrapT,
                 GXTexFilter minFilter,
                 GXTexFilter magFilter);
