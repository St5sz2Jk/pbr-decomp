#pragma once

#include "gs/render/GSrenderModule.hpp"

// Name known from RTTI
// Size: 0x14
class GSprocessModule : public GSrenderModule {
private:
    /* 0x10 */ u32 _10;

public:
    GSprocessModule();
};
