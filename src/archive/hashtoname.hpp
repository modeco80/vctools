//! Hash to name mapping table things.
#pragma once
#include <core/hashtoname.hpp>

namespace vc::archive {
    namespace lastgen {
        DECLARE_HASH_NAME_TABLE(nhl2k8_ps2);
        //DECLARE_HASH_NAME_TABLE(mlb2k8);
        HashBruteforce* nhlk8_ps2Bruteforce();
    }

}

