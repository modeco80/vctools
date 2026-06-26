#pragma once

//! Hash to name mapping table things.
#include "../core/vc_crc32.hpp"
#include <optional>
#include "hashtoname_table.hpp"

extern "C" const HashNameTable gHashNameTable_nhl2k8;
//extern const HashNameTable gHashNameTable_mlb2k8;

/// Finds a name in a given hash name table.
std::optional<std::string_view> hashFindName(u32 hash, const HashNameTable& table);

