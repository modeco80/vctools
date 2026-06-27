#pragma once

#include <span>
#include <mco/fourcc.hpp>
#include <mco/io/stream.hpp>

namespace vc::iff {

    /// Chunk structure as stored in all .iff or such files.
    struct Chunk {
        mco::FourCC chunkId;
        u32 chunkSize;
    };

    class IffChunkSink {
    public:
        virtual ~IffChunkSink() = default;
        virtual void onChunk(mco::FourCC chunkId, std::span<u8> chunkData) = 0;
    };

    void readChunksFromStream(mco::Stream& stream, IffChunkSink& sink);

    /// readChunksFromStream template overload so you can just use a lambda function
    /// if that happens to be simpler...
    template<class F>
    void readChunksFromStream(mco::Stream& stream, F&& fun) {
        class FunSink : public IffChunkSink {
          F function;
        public:
            explicit FunSink(F&& f)
                : function(static_cast<F&&>(f)) {}

            void onChunk(mco::FourCC chunkId, std::span<u8> chunkData) override {
                function(chunkId, chunkData);
            }
        };

        FunSink fnsink(static_cast<F&&>(fun));
        readChunksFromStream(stream, static_cast<IffChunkSink&>(fnsink));
    }
}
