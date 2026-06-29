//! Macros for building the hash to name tables
#pragma once
#include <core/vc_crc32.hpp>

/// Hash to name table entry structure.
struct HashNameTableEntry {
	u32 hash;
	const char* name;
	u32 length;
	constexpr auto nameView() const {
		return std::string_view(name, length);
	}
};

struct HashNameTable {
	const HashNameTableEntry* pTable;
	u32 tableLength;
};

#define DECLARE_HASH_NAME_TABLE(name) \
	extern const HashNameTable HashNameTable_##name

/// Begins the hash to name table.
#define BEGIN_HASH_NAME_TABLE(name) \
	constinit const static HashNameTableEntry hashNameMappingTable_##name[] = {
/// Adds a hash to the name table. Computes the hash at compile time.
#define HASH_NAME(name) \
	{ vc::crc32StringCase(name), name, (sizeof(name) - 1) }

// mainly to avoid listing them a billion times over.
#define HASH_NAME_LANGUAGE(name) \
	HASH_NAME("English/" name),  \
	HASH_NAME("Spanish/" name),  \
	HASH_NAME("French/" name),   \
	HASH_NAME("German/" name),   \
	HASH_NAME("Italian/" name)

#define HASH_NAME_LANGUAGE_EXCEPT_ENGLISH(name) \
	HASH_NAME("Spanish/" name),                 \
	HASH_NAME("French/" name),                  \
	HASH_NAME("German/" name),                  \
	HASH_NAME("Italian/" name)

#define HASH_NAME_LANGUAGE_SUFFIX(prefix, suffix) \
	HASH_NAME(prefix "English" suffix),           \
	HASH_NAME(prefix "Spanish" suffix),           \
	HASH_NAME(prefix "French" suffix),            \
	HASH_NAME(prefix "German" suffix),            \
	HASH_NAME(prefix "Italian" suffix)

#define HASH_NAME_AUDIO(name)            \
	HASH_NAME("audio/" name ".iff"),     \
	HASH_NAME("audio/" name ".buildpc"), \
	HASH_NAME("audio/" name ".bin")

#define END_HASH_NAME_TABLE(name)                                                                   \
	}                                                                                               \
	;                                                                                               \
                                                                                                    \
	DECLARE_HASH_NAME_TABLE(name) = {                                                               \
		.pTable = &hashNameMappingTable_##name[0],                                                  \
		.tableLength = sizeof(hashNameMappingTable_##name) / sizeof(hashNameMappingTable_##name[0]) \
	};
