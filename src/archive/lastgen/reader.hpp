#pragma once
#include <archive/hashtoname.hpp>
#include <archive/lastgen/types.hpp>
#include <filesystem>
#include <mco/io/stream.hpp>
#include <vector>

namespace vc::archive::lastgen {
	/// FIXME: may be nice to handle split archives "properly" by actually opening 0 and subsequent ones
	/// like actual VCDvd irx code does..
	class ArchiveReader {
		mco::Stream& archiveStream;
		const HashNameTable* table;
		HashBruteforce* bruteforce;
		ArchiveHeader header;
		std::vector<ArchiveTocEntry> toc;

	   public:
		explicit ArchiveReader(mco::Stream& stream)
			: archiveStream(stream) {
			// TODO: Require random-access stream
		}

		bool init(const HashNameTable& table, HashBruteforce* bruteforfe);
		const std::vector<ArchiveTocEntry>& getToc() const;

		std::string getFilenameForEnt(const ArchiveTocEntry& ent);

		/// Returns a path for an entry.
		std::filesystem::path getPathForEnt(const ArchiveTocEntry& ent);

		void dumpFile(const ArchiveTocEntry& ent);
	};
} // namespace vc::lastgen
