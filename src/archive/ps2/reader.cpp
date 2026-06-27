#include <cstdio>
#include <mco/io/file_stream.hpp>
#include <mco/io/stream_utils.hpp>

#include <archive/hashtoname.hpp>
#include <archive/ps2/reader.hpp>

// class SubstreamStream : public mco::Stream {
//	vector<mco::FileStream> streams;
//  u32 currentStream;
//  u32 seekptr; // seek pointer throughout ALL files.
// };

namespace vc::ps2 {
	bool ArchiveReader::init(const HashNameTable& table) {
		this->table = &table;

		// Read the archive header.
		if(auto n = archiveStream.read(&header, sizeof(header)) != sizeof(header))
			return false;

		// Allocate and read the TOC.
		toc.resize(header.fileCount);
		if(auto n = archiveStream.read(toc.data(), header.fileCount * sizeof(ArchiveTocEntry)) != header.fileCount * sizeof(ArchiveTocEntry))
			return false;
		return true;
	}

	const std::vector<ArchiveTocEntry>& ArchiveReader::getToc() const {
		return toc;
	}

	std::string ArchiveReader::getFilenameForEnt(const ArchiveTocEntry& ent) {
		// Look up the hash name table first. If it's there then just return that
		if(auto pathView = hashFindName(ent.hash, *table); pathView) {
			return std::string(*pathView);
		}

		// note the -1 missing is not a bug, but because we need the null terminator
		char fmt[sizeof("unnamed/unknown_ffffffff.bin")] {};
		sprintf(&fmt[0], "unnamed/unknown_%08x.bin", ent.hash);
		return std::string(fmt, sizeof("unnamed/unknown_ffffffff.bin") - 1);
	}

	std::filesystem::path ArchiveReader::getPathForEnt(const ArchiveTocEntry& ent) {
		auto dumpRoot = std::filesystem::current_path() / "dump";
		return dumpRoot / getFilenameForEnt(ent);
	}

	void ArchiveReader::dumpFile(const ArchiveTocEntry& ent) {
		auto path = getPathForEnt(ent);
		if(!std::filesystem::exists(path.parent_path()))
			std::filesystem::create_directories(path.parent_path());

		archiveStream.seek(ent.offset(), mco::Stream::Begin);

		auto fsOut = mco::FileStream::open(path.string().c_str(), mco::FileStream::ReadWrite | mco::FileStream::Create);
		mco::teeStreams(archiveStream, fsOut, ent.size);
		printf("Dumped to \"%s\"\n", path.string().c_str());
	}

} // namespace vc::ps2
