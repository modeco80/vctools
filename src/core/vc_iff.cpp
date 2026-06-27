#include <core/vc_iff.hpp>
#include <vector>

namespace vc::iff {

    void readChunksFromStream(mco::Stream& stream, IffChunkSink& sink) {
        Chunk chunk;
        std::vector<u8> chunkData;

        while(true) {
            if(auto n = stream.read(&chunk, sizeof(chunk)) != sizeof(chunk))
                break;

            chunkData.resize(chunk.chunkSize);
            if(auto n = stream.read(chunkData.data(), chunk.chunkSize) != chunk.chunkSize)
                break;

            sink.onChunk(chunk.chunkId, chunkData);
            // FIXME: some may need alignment
        }
    }
}
