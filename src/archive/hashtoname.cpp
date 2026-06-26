#include "hashtoname.hpp"

/// Uses a hash lookup table and some additional brute forcing to turn a hash
/// to a known file name.
std::optional<std::string_view> hashFindName(u32 hash, const HashNameTable& table) {
    // First look through the hash lookup table.
	for(auto i = 0; i < table.tableLength; ++i) {
		if(table.pTable[i].hash == hash) {
			return table.pTable[i].nameView();
		}
	}

	// If that fails, we have one more weapon:
	// case-specific brute forcing.

#define tryNameIntSuffix(name, format, end)              \
	for(auto i = 0; i < end; ++i) {                      \
		char iffName[32] {};                             \
		sprintf(&iffName[0], name format ".iff", i + 1); \
		if(vcCrcStringCase(iffName) == hash) {           \
			return std::string_view(&iffName[0]);        \
		}                                                \
	}

	tryNameIntSuffix("Schedule", "%d", 998)
	tryNameIntSuffix("goal", "%02d", 98)
	tryNameIntSuffix("floor", "%02d", 98)
	tryNameIntSuffix("coach", "%03d", 998)
	tryNameIntSuffix("ref", "%03d", 998)
	tryNameIntSuffix("players/plyr", "%04d", 9998)
	tryNameIntSuffix("CreateTeamJMB", "%02d", 98)
	tryNameIntSuffix("STAD_CRT", "%02d", 98)
	tryNameIntSuffix("glassBreaking", "%d", 6)

#undef tryNameIntSuffix

	// Well, we tried.
	return std::nullopt;
}
