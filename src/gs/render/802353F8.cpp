#include ".unsorted/8025B6AC.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/80235A74.hpp"
#include "gs/render/GStexture.hpp"

#include "common.hpp"

void fn_802353F8(GSrenderStruct1 *arg0) {
    GStexture::initTexturePool(arg0->_14);
    new GSrender(arg0);
    Unk80496754::fn_80235A88();
    if (arg0->_17) {
        fn_8025B6AC();
    }
}
