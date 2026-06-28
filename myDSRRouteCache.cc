#include "inet/routing/myDSR/myDSRRouteCache.h"

namespace inet {
namespace dsr {

void myDSRRouteCache::addRoute(const L3Address& dest, const std::vector<L3Address>& path, omnetpp::simtime_t lifetime) {
    DsrCacheEntry entry;
    entry.path = path;
    entry.expireTime = omnetpp::simTime() + lifetime;
    cache[dest] = entry;
}

bool myDSRRouteCache::hasRoute(const L3Address& dest) {
    auto it = cache.find(dest);
    if (it != cache.end()) {
        if (omnetpp::simTime() <= it->second.expireTime) return true;
        else cache.erase(it);
    }
    return false;
}

std::vector<L3Address> myDSRRouteCache::getRoute(const L3Address& dest) {
    return cache[dest].path;
}

void myDSRRouteCache::removeRouteWithLink(const L3Address& nodeA, const L3Address& nodeB) {
    for (auto it = cache.begin(); it != cache.end(); ) {
        bool linkBroken = false;
        const std::vector<L3Address>& path = it->second.path;
        for (size_t i = 0; i < path.size() - 1; ++i) {
            if (path[i] == nodeA && path[i+1] == nodeB) {
                linkBroken = true; break;
            }
        }
        if (linkBroken) it = cache.erase(it); 
        else ++it;
    }
}

std::string myDSRRouteCache::str() const {
    std::ostringstream out;
    if (cache.empty()) return "Route Cache is empty.";
    for (const auto& pair : cache) {
        out << "Dest: " << pair.first << " | Path: [ ";
        for (const auto& ip : pair.second.path) out << ip << " ";
        out << "]\n";
    }
    return out.str();
}

} // namespace dsr
} // namespace inet
