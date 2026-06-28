#ifndef __INET_MYDSR_H
#define __INET_MYDSR_H

#include "inet/common/ModuleRefByPar.h"
#include "inet/networklayer/contract/IInterfaceTable.h"
#include "inet/networklayer/contract/INetfilter.h"
#include "inet/routing/base/RoutingProtocolBase.h"
#include "inet/transportlayer/contract/udp/UdpSocket.h"

#include "inet/routing/myDSR/myDSRControlPackets_m.h"
#include "inet/routing/myDSR/myDSRRouteCache.h" 

namespace inet {
namespace dsr {

class INET_API myDSR : public RoutingProtocolBase, public NetfilterBase::HookBase, public UdpSocket::ICallback, public cListener {
  protected:
    class INET_API RreqIdentifier {
      public:
        L3Address originatorAddr;
        unsigned int rreqID;
        RreqIdentifier(const L3Address& originatorAddr, unsigned int rreqID) : originatorAddr(originatorAddr), rreqID(rreqID) {};
        bool operator<(const RreqIdentifier& other) const {
            if (originatorAddr != other.originatorAddr) return originatorAddr < other.originatorAddr;
            return rreqID < other.rreqID;
        }
    };

    const IL3AddressType *addressType = nullptr;
    cModule *host = nullptr;
    ModuleRefByPar<IInterfaceTable> interfaceTable;
    ModuleRefByPar<INetfilter> networkProtocol;
    UdpSocket socket;
    NetworkInterface *interface;

    myDSRRouteCache routeCache; 

    simtime_t routeDiscoveryTimeout;
    unsigned int maxRouteRequestRetries = 0;
    simtime_t routeCacheTimeout;
    unsigned int rreqId = 0; 
    std::map<RreqIdentifier, simtime_t> rreqsArrivalTime; 
    std::multimap<L3Address, Packet *> targetAddressToDelayedPackets; 

    // --- ĐÃ THÊM: Biến con trỏ cho đồng hồ đếm giờ ---
    cMessage *cacheTimer = nullptr;

  protected:
    void initialize(int stage) override;
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    void handleMessageWhenUp(cMessage *msg) override;
    
    // --- ĐÃ THÊM: Khai báo hàm xử lý khi báo thức reo ---
    virtual void handleCacheTimer();
    
    L3Address getSelfIPAddress() const;

    // ==========================================================
    // --- KHAI BÁO CÁC HÀM XỬ LÝ VÀ PHÁT GÓI TIN ĐỊNH TUYẾN ---
    // ==========================================================

    // Hàm trung tâm phân loại gói tin
    void processPacket(Packet *packet);

    // Các hàm bóc tách và xử lý logic
    void processRreq(Packet *packet, const Ptr<const DsrRreq>& rreq);
    void processRrep(Packet *packet, const Ptr<const DsrRrep>& rrep);
    void processRerr(Packet *packet, const Ptr<const DsrRerr>& rerr);

    // Các hàm đóng gói và gửi lên mạng
    void sendRreq(const L3Address& destAddr);
    void sendRrep(const L3Address& destAddr, const L3Address& originatorAddr, const std::vector<L3Address>& path);
    void sendRerr(const L3Address& brokenLinkDest);

    // ==========================================================

    virtual Result datagramPreRoutingHook(Packet *datagram) override { return ACCEPT; }
    virtual Result datagramForwardHook(Packet *datagram) override { return ACCEPT; }
    virtual Result datagramPostRoutingHook(Packet *datagram) override { return ACCEPT; }
    virtual Result datagramLocalInHook(Packet *datagram) override { return ACCEPT; }

    virtual Result datagramLocalOutHook(Packet *datagram) override;

    virtual void receiveSignal(cComponent *source, simsignal_t signalID, cObject *obj, cObject *details) override {}
    virtual void socketDataArrived(UdpSocket *socket, Packet *packet) override { processPacket(packet); }
    virtual void socketErrorArrived(UdpSocket *socket, Indication *indication) override { delete indication; }
    virtual void socketClosed(UdpSocket *socket) override {}

    virtual void handleStartOperation(LifecycleOperation *operation) override;
    virtual void handleStopOperation(LifecycleOperation *operation) override;
    virtual void handleCrashOperation(LifecycleOperation *operation) override;

  public:
    myDSR() {}
    
    // --- ĐÃ SỬA: Chỉ khai báo, phần thực thi nằm bên myDSR.cc ---
    virtual ~myDSR(); 
};

} // namespace dsr
} // namespace inet

#endif
