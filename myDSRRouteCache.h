#ifndef __INET_MYDSRROUTECACHE_H
#define __INET_MYDSRROUTECACHE_H

#include <map>
#include <vector>
#include <string>
#include <sstream>
#include <omnetpp.h>
#include "inet/networklayer/common/L3Address.h"

namespace inet {
namespace dsr {

struct DsrCacheEntry {
    std::vector<L3Address> path;
    omnetpp::simtime_t expireTime;
};

class INET_API myDSRRouteCache {
  private:
    std::map<L3Address, DsrCacheEntry> cache;

  public:
    myDSRRouteCache() {}
    virtual ~myDSRRouteCache() {}

    void addRoute(const L3Address& dest, const std::vector<L3Address>& path, omnetpp::simtime_t lifetime);
    bool hasRoute(const L3Address& dest);
    std::vector<L3Address> getRoute(const L3Address& dest);
    void removeRouteWithLink(const L3Address& nodeA, const L3Address& nodeB);
    std::string str() const;

    // --- ĐÃ THÊM: Hàm xóa toàn bộ dữ liệu trong bản đồ cache ---
    void clearAll() {
        cache.clear();
    }
};

} // namespace dsr
} // namespace inet

#endif
