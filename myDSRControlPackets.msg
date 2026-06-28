import inet.common.INETDefs;
import inet.common.packet.chunk.Chunk;
import inet.common.packet.Packet;
import inet.networklayer.common.L3Address;

namespace inet::dsr;

enum DsrControlPacketType {
    RREQ = 1;
    RREP = 2;
    RERR = 3;
};

class DsrControlPacket extends FieldsChunk {
    DsrControlPacketType type = static_cast<DsrControlPacketType>(-1); 
}

class DsrRreq extends DsrControlPacket {
    uint32_t rreqId;              
    L3Address targetAddress;      
    L3Address srcAddress;         
    L3Address routeAddresses[];   
}

class DsrRrep extends DsrControlPacket {
    L3Address destAddr;           
    L3Address srcAddress;         
    L3Address routeAddresses[];   
}

class DsrRerr extends DsrControlPacket {
    L3Address errorNodeAddress;   
    L3Address unreachableAddress; 
}
