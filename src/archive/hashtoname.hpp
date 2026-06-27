//! Hash to name mapping table things.
#pragma once

#include <string_view>
#include <optional>
#include "hashtoname_table.hpp"

namespace vc {
    DECLARE_HASH_NAME_TABLE(nhl2k8_ps2);
    //DECLARE_HASH_NAME_TABLE(mlb2k8);

	/// Uses a hash lookup table and some additional brute forcing to turn an
    /// input hash into a plaintext file name.
    std::optional<std::string_view> hashFindName(u32 hash, const HashNameTable& table);
}

