#pragma once
#include "vcarchive_types.hpp"
#include "hashtoname.hpp"
#include <vector>
#include <filesystem>
#include <mco/io/stream.hpp>

/// FIXME: may be nice to handle split archives "properly" by actually opening 0 and subsequent ones
/// like actual VCDvd irx code does..
class VCArchiveReader {
	mco::Stream& archiveStream;
	const HashNameTable* table;
	VCArchiveHeader header;
	std::vector<VCArchiveTocEntry> toc;

   public:
	explicit VCArchiveReader(mco::Stream& stream)
		: archiveStream(stream) {
		// TODO: Require random-access stream
	}

	bool init(const HashNameTable& table);
	const std::vector<VCArchiveTocEntry>& getToc() const;

	std::string getFilenameForEnt(const VCArchiveTocEntry& ent);

	/// Returns a path for an entry.
	std::filesystem::path getPathForEnt(const VCArchiveTocEntry& ent);

	void dumpFile(const VCArchiveTocEntry& ent);
};
