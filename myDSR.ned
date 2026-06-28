package inet.routing.myDSR;

import inet.common.SimpleModule;
import inet.applications.contract.IApp;

simple myDSR extends SimpleModule like IApp
{
    parameters:
        @class(dsr::myDSR);
        @display("i=block/network2");
        
        string interfaceTableModule = default("^.interfaceTable");
        string networkProtocolModule = default("^.ipv4.ip");
        string interface = default("wlan0"); 
        int udpPort = default(1048); 

        // --- CÁC THAM SỐ ĐÃ ĐƯỢC BỔ SUNG ĐỂ CẤU HÌNH TỪ INI ---
        double routeCacheTimeout @unit(s) = default(10s);
        int maxRouteRequestRetries = default(2); 
        // ----------------------------------------------------

        double maxJitter @unit(s) = default(5ms);
        volatile double jitter @unit(s) = default(uniform(0ms, maxJitter)); 

        int netDiameter = default(35); 
        double nodeTraversalTime @unit(s) = default(0.04s); 
        double routeDiscoveryTimeout @unit(s) = default(2 * nodeTraversalTime * netDiameter); 

    gates:
        input socketIn;
        output socketOut;
}
