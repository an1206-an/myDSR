#include "inet/routing/myDSR/myDSR.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/ipv4/Ipv4Header_m.h"

namespace inet {
namespace dsr {

Define_Module(myDSR);

myDSR::~myDSR() {
    cancelAndDelete(cacheTimer);
    
    // Dọn dẹp rác RAM nếu mô phỏng tắt đột ngột
    for (auto it = targetAddressToDelayedPackets.begin(); it != targetAddressToDelayedPackets.end(); ++it) {
        delete it->second;
    }
    targetAddressToDelayedPackets.clear();
}

void myDSR::initialize(int stage) {
    RoutingProtocolBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        rreqId = 0;
        host = getContainingNode(this);
        interfaceTable.reference(this, "interfaceTableModule", true);
        networkProtocol.reference(this, "networkProtocolModule", true);
        
        routeCacheTimeout = par("routeCacheTimeout").doubleValue(); 
        maxRouteRequestRetries = par("maxRouteRequestRetries").intValue();
        
        cacheTimer = new cMessage("CacheCleanupTimer");
    }
    else if (stage == INITSTAGE_ROUTER_ID_ASSIGNMENT) {
        // GỘP CHUNG VÀO ĐÂY: Vừa nhận diện Card mạng, vừa đăng ký Hook đánh chặn
        interface = interfaceTable->findInterfaceByName(par("interface"));
        networkProtocol->registerHook(0, this);
    }
}

void myDSR::handleStartOperation(LifecycleOperation *operation) {
    addressType = getSelfIPAddress().getAddressType();
    socket.setOutputGate(gate("socketOut"));
    socket.setCallback(this);
    socket.bind(L3Address(), par("udpPort"));
    socket.setBroadcast(true);

    if (routeCacheTimeout > 0) {
        scheduleAt(simTime() + routeCacheTimeout, cacheTimer);
    }
}

void myDSR::handleStopOperation(LifecycleOperation *operation) { 
    socket.close(); 
    if (cacheTimer->isScheduled()) cancelEvent(cacheTimer); 
}

void myDSR::handleCrashOperation(LifecycleOperation *operation) { 
    socket.destroy(); 
    if (cacheTimer->isScheduled()) cancelEvent(cacheTimer); 
}

void myDSR::handleMessageWhenUp(cMessage *msg) {
    if (msg->isSelfMessage()) {
        if (msg == cacheTimer) {
            handleCacheTimer(); 
        }
    } else {
        socket.processMessage(msg); 
    }
}

void myDSR::handleCacheTimer() {
    EV_INFO << "[DSR-CACHE] Chuông báo Timeout (" << routeCacheTimeout << "s) reo! Đang dọn dẹp Route Cache...\n";
    routeCache.clearAll(); 
    
    // Xóa các gói tin bị kẹt quá lâu trong hàng đợi để tránh Memory Leak
    for (auto it = targetAddressToDelayedPackets.begin(); it != targetAddressToDelayedPackets.end(); ++it) {
        delete it->second;
    }
    targetAddressToDelayedPackets.clear();

    scheduleAt(simTime() + routeCacheTimeout, cacheTimer);
}

L3Address myDSR::getSelfIPAddress() const {
    return interface->getNetworkAddress();
}

void myDSR::processPacket(Packet *packet) {
    auto dsrPacket = packet->peekAtFront<DsrControlPacket>();
    
    switch (dsrPacket->getType()) {
        case DsrControlPacketType::RREQ:
            processRreq(packet, dynamicPtrCast<const DsrRreq>(dsrPacket));
            break;
        case DsrControlPacketType::RREP:
            processRrep(packet, dynamicPtrCast<const DsrRrep>(dsrPacket));
            break;
        case DsrControlPacketType::RERR:
            processRerr(packet, dynamicPtrCast<const DsrRerr>(dsrPacket));
            break;
        default:
            delete packet;
            break;
    }
}

NetfilterBase::HookBase::Result myDSR::datagramLocalOutHook(Packet *datagram) {
    auto networkHeader = datagram->peekAtFront<Ipv4Header>();
    L3Address destAddr = L3Address(networkHeader->getDestAddress());

    if (destAddr.isBroadcast() || destAddr.isMulticast()) {
        return ACCEPT;
    }

    EV_INFO << "[DSR] Phát hiện gói tin cần gửi đi tới: " << destAddr << "\n";

    if (routeCache.hasRoute(destAddr)) {
        EV_INFO << "[DSR] Đã có sẵn tuyến đường trong Cache. Cho phép gửi đi.\n";
        return ACCEPT; 
    } else {
        EV_INFO << "[DSR] Chưa có đường! Lưu gói tin vào hàng đợi delayed và phát RREQ.\n";
        targetAddressToDelayedPackets.insert(std::make_pair(destAddr, datagram));
        sendRreq(destAddr);
        return DROP; 
    }
}

void myDSR::processRreq(Packet *packet, const Ptr<const DsrRreq>& rreq) {
    L3Address target = rreq->getTargetAddress();
    L3Address src = rreq->getSrcAddress();
    
    RreqIdentifier rreqKey(src, rreq->getRreqId());
    if (rreqsArrivalTime.find(rreqKey) != rreqsArrivalTime.end()) {
        delete packet;
        return;
    }
    rreqsArrivalTime[rreqKey] = simTime();

    if (target == getSelfIPAddress()) {
        EV_INFO << "[DSR] BINGO! Tôi là đích đến (" << target << "). Đang trả lời bằng RREP.\n";
        std::vector<L3Address> path;
        for (unsigned int i = 0; i < rreq->getRouteAddressesArraySize(); i++) {
            path.push_back(rreq->getRouteAddresses(i));
        }
        path.push_back(getSelfIPAddress()); 
        sendRrep(src, src, path); 
    } 
    else {
        EV_INFO << "[DSR] Tôi là trạm trung gian (" << getSelfIPAddress() << "). Chuyển tiếp RREQ.\n";
        auto rreqCopy = dynamicPtrCast<DsrRreq>(rreq->dupShared());
        unsigned int currentSize = rreqCopy->getRouteAddressesArraySize();
        rreqCopy->setRouteAddressesArraySize(currentSize + 1);
        rreqCopy->setRouteAddresses(currentSize, getSelfIPAddress());
        
        Packet *forwardPacket = new Packet("DSR_RREQ_FORWARD");
        forwardPacket->insertAtFront(rreqCopy);
        socket.sendTo(forwardPacket, L3Address(Ipv4Address::ALLONES_ADDRESS), par("udpPort"));
    }
    delete packet;
}

void myDSR::processRrep(Packet *packet, const Ptr<const DsrRrep>& rrep) {
    L3Address originator = rrep->getSrcAddress(); 
    
    
        if (originator == getSelfIPAddress()) {
        EV_INFO << "[DSR] Nhận được RREP! Lưu Cache và giải phóng delayed packets!\n";
        
        // Chạy vòng lặp xử lý từng gói tin đang bị kẹt
        for (auto it = targetAddressToDelayedPackets.begin(); it != targetAddressToDelayedPackets.end(); ++it) {
            L3Address dest = it->first; // Lấy IP đích của gói tin đang đợi
            std::vector<L3Address> dummyPath; 
            
            // 1. BẮT BUỘC: Lưu IP đích vào Cache để hàm Hook (datagramLocalOutHook) cho phép đi qua
            routeCache.addRoute(dest, dummyPath, simTime() + routeCacheTimeout);
            
            // 2. Bơm gói tin trở lại luồng IP (Lần này nó sẽ được ACCEPT)
            networkProtocol->reinjectQueuedDatagram(it->second);
        }
        
        // Xóa sạch hàng đợi sau khi đã giải phóng xong
        targetAddressToDelayedPackets.clear();
        
    } else {
        EV_INFO << "[DSR] Chuyển tiếp Unicast gói RREP về hướng nguồn.\n";
        auto rrepCopy = dynamicPtrCast<DsrRrep>(rrep->dupShared());
        Packet *forwardPacket = new Packet("DSR_RREP_FORWARD");
        forwardPacket->insertAtFront(rrepCopy);
        socket.sendTo(forwardPacket, L3Address(Ipv4Address::ALLONES_ADDRESS), par("udpPort"));
    }
    delete packet;
}

void myDSR::processRerr(Packet *packet, const Ptr<const DsrRerr>& rerr) {
    L3Address brokenNode = rerr->getUnreachableAddress();
    L3Address errorNode = packet->getTag<L3AddressInd>()->getSrcAddress(); 
    
    EV_INFO << "[DSR-RERR] Phát hiện đứt link giữa " << errorNode << " và " << brokenNode << ". Xóa khỏi Route Cache!\n";
    routeCache.removeRouteWithLink(errorNode, brokenNode); 
    
    auto rerrCopy = dynamicPtrCast<DsrRerr>(rerr->dupShared());
    Packet *forwardPacket = new Packet("DSR_RERR_FORWARD");
    forwardPacket->insertAtFront(rerrCopy);
    socket.sendTo(forwardPacket, L3Address(Ipv4Address::ALLONES_ADDRESS), par("udpPort"));

    delete packet;
}

void myDSR::sendRreq(const L3Address& destAddr) {
    rreqId++;
    auto rreq = makeShared<DsrRreq>();
    rreq->setType(DsrControlPacketType::RREQ);
    rreq->setSrcAddress(getSelfIPAddress());
    rreq->setTargetAddress(destAddr);
    rreq->setRreqId(rreqId);
    rreq->setRouteAddressesArraySize(0);

    Packet *packet = new Packet("DSR_RREQ");
    packet->insertAtBack(rreq);
    socket.sendTo(packet, L3Address(Ipv4Address::ALLONES_ADDRESS), par("udpPort"));
}

void myDSR::sendRrep(const L3Address& destAddr, const L3Address& originatorAddr, const std::vector<L3Address>& path) {
    auto rrep = makeShared<DsrRrep>();
    rrep->setType(DsrControlPacketType::RREP);
    rrep->setSrcAddress(originatorAddr); 
    
    Packet *packet = new Packet("DSR_RREP");
    packet->insertAtBack(rrep);
    socket.sendTo(packet, L3Address(Ipv4Address::ALLONES_ADDRESS), par("udpPort"));
}

void myDSR::sendRerr(const L3Address& brokenLinkDest) {
    auto rerr = makeShared<DsrRerr>();
    rerr->setType(DsrControlPacketType::RERR);
    rerr->setUnreachableAddress(brokenLinkDest);

    Packet *packet = new Packet("DSR_RERR");
    packet->insertAtBack(rerr);
    socket.sendTo(packet, L3Address(Ipv4Address::ALLONES_ADDRESS), par("udpPort"));
}

} // namespace dsr
} // namespace inet
