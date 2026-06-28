#ifndef __INET_MYDSRCONTROLPACKETSSERIALIZER_H
#define __INET_MYDSRCONTROLPACKETSSERIALIZER_H

#include "inet/common/packet/serializer/ChunkSerializer.h"

namespace inet {
namespace dsr {

class INET_API myDSRControlPacketsSerializer : public ChunkSerializer {
  public:
    myDSRControlPacketsSerializer() {}
    virtual void serialize(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk, b offset, b length) const override;
    virtual const Ptr<Chunk> deserialize(MemoryInputStream& stream, const std::type_info& typeInfo) const override;
};

} // namespace dsr
} // namespace inet

#endif
