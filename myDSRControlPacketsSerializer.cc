#include "inet/routing/myDSR/myDSRControlPacketsSerializer.h"
#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"
#include "inet/routing/myDSR/myDSRControlPackets_m.h"

namespace inet {
namespace dsr {

Register_Serializer(DsrControlPacket, myDSRControlPacketsSerializer);
Register_Serializer(DsrRreq, myDSRControlPacketsSerializer);
Register_Serializer(DsrRrep, myDSRControlPacketsSerializer);
Register_Serializer(DsrRerr, myDSRControlPacketsSerializer);

void myDSRControlPacketsSerializer::serialize(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk, b offset, b length) const {
    const auto& dsrControlPacket = staticPtrCast<const DsrControlPacket>(chunk);
    stream.writeByte(dsrControlPacket->getType());

    switch (dsrControlPacket->getType()) {
        case 1: {
            const auto& dsrRreq = CHK(dynamicPtrCast<const DsrRreq>(chunk));
            stream.writeUint32Be(dsrRreq->getRreqId());
            stream.writeIpv4Address(dsrRreq->getTargetAddress().toIpv4());
            stream.writeIpv4Address(dsrRreq->getSrcAddress().toIpv4());
            uint8_t routeSize = dsrRreq->getRouteAddressesArraySize();
            stream.writeByte(routeSize);
            for (uint8_t i = 0; i < routeSize; ++i) stream.writeIpv4Address(dsrRreq->getRouteAddresses(i).toIpv4());
            break;
        }
        case 2: {
            const auto& dsrRrep = CHK(dynamicPtrCast<const DsrRrep>(chunk));
            stream.writeIpv4Address(dsrRrep->getDestAddr().toIpv4());
            stream.writeIpv4Address(dsrRrep->getSrcAddress().toIpv4());
            uint8_t routeSize = dsrRrep->getRouteAddressesArraySize();
            stream.writeByte(routeSize);
            for (uint8_t i = 0; i < routeSize; ++i) stream.writeIpv4Address(dsrRrep->getRouteAddresses(i).toIpv4());
            break;
        }
        case 3: {
            const auto& dsrRerr = CHK(dynamicPtrCast<const DsrRerr>(chunk));
            stream.writeIpv4Address(dsrRerr->getErrorNodeAddress().toIpv4());
            stream.writeIpv4Address(dsrRerr->getUnreachableAddress().toIpv4());
            break;
        }
        default: throw cRuntimeError("Unsupported DSR packet type");
    }
}

const Ptr<Chunk> myDSRControlPacketsSerializer::deserialize(MemoryInputStream& stream, const std::type_info& typeInfo) const {
    int packetType = stream.readByte();

    switch (packetType) {
        case 1: {
            auto dsrRreq = makeShared<DsrRreq>();
            dsrRreq->setType(static_cast<DsrControlPacketType>(packetType));
            dsrRreq->setRreqId(stream.readUint32Be());
            dsrRreq->setTargetAddress(L3Address(stream.readIpv4Address()));
            dsrRreq->setSrcAddress(L3Address(stream.readIpv4Address()));
            uint8_t routeSize = stream.readByte();
            dsrRreq->setRouteAddressesArraySize(routeSize);
            for (uint8_t i = 0; i < routeSize; ++i) dsrRreq->setRouteAddresses(i, L3Address(stream.readIpv4Address()));
            return dsrRreq;
        }
        case 2: {
            auto dsrRrep = makeShared<DsrRrep>();
            dsrRrep->setType(static_cast<DsrControlPacketType>(packetType));
            dsrRrep->setDestAddr(L3Address(stream.readIpv4Address()));
            dsrRrep->setSrcAddress(L3Address(stream.readIpv4Address()));
            uint8_t routeSize = stream.readByte();
            dsrRrep->setRouteAddressesArraySize(routeSize);
            for (uint8_t i = 0; i < routeSize; ++i) dsrRrep->setRouteAddresses(i, L3Address(stream.readIpv4Address()));
            return dsrRrep;
        }
        case 3: {
            auto dsrRerr = makeShared<DsrRerr>();
            dsrRerr->setType(static_cast<DsrControlPacketType>(packetType));
            dsrRerr->setErrorNodeAddress(L3Address(stream.readIpv4Address()));
            dsrRerr->setUnreachableAddress(L3Address(stream.readIpv4Address()));
            return dsrRerr;
        }
        default: {
            auto dsrControlPacket = makeShared<DsrControlPacket>();
            dsrControlPacket->markIncorrect();
            return dsrControlPacket;
        }
    }
}

} // namespace dsr
} // namespace inet
