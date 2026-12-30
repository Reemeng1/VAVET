#include <cstdio>
#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/mobility-module.h"
#include "ns3/internet-module.h"
#include "ns3/wifi-module.h"
#include "ns3/yans-wifi-helper.h"
#include "ns3/aodv-module.h"
#include "ns3/ipv4-l3-protocol.h"
#include "ns3/timestamp-tag.h"
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <deque>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include "ns3/rng-seed-manager.h"
#include "blackhole_rf_noroute_v2_generated.h"
using namespace ns3;

// Experimental reliable AI reporting.
static std::set<std::pair<uint32_t, uint32_t>> aiProcessedReports;
// Enable or disable AI mitigation independently.
static bool enableMitigation = true;
// Experimental mitigation alert transmission policy.
static bool alertOnce = false;
static std::set<uint32_t> aiAlertedNodes;
// Experimental ACK-based selective retransmission.
static bool reliableAlerts = false;
static uint32_t aiAlertSequence = 0;
static uint32_t aiAlertRetryLimit = 3;
static double aiAlertRetryInterval = 2.0;

// ACK tracking by (alert ID, vehicle ID).
static std::set<std::pair<uint32_t, uint32_t>> aiAcknowledgedAlerts;

// ACK receiver at RSU 80.
static Ptr<Socket> aiAckReceiver;

// Experimental centralized independent mitigation mode.
static bool independentAiMitigation = false;
static Ptr<Node> aiIndependentRsuNode;

// Active alert campaigns: AlertID -> malicious NodeID.
static std::map<uint32_t, uint32_t> aiActiveAlertNodes;



// AI mitigation alert sender and destination addresses.
static Ptr<Socket> aiMitigationSender;

static std::vector<Ipv4Address> aiMitigationVehicleAddresses;

// AI feature collection: packet event record.
struct AiPacketEvent
{
    uint32_t node;
    Ipv4Address source;
    Ipv4Address destination;
    uint16_t ipId;
    double time;
};

static bool
IsAiTransitPacket(const AiPacketEvent& e)
{
    if (e.node >= 82)
        return false;

    Ipv4Address localIp(
        ("10.1.1." + std::to_string(e.node + 1)).c_str());

    return e.source != localIp
        && e.destination != localIp
        && e.destination != Ipv4Address("10.1.1.255");
}

static std::vector<AiPacketEvent> aiRxEvents;
static std::vector<AiPacketEvent> aiForwardEvents;
static std::vector<AiPacketEvent> aiIpv4DropEvents;
static std::vector<AiPacketEvent> aiNoRouteEvents;


static bool
AiPacketMatches(const AiPacketEvent& rx,
                const AiPacketEvent& fw)
{
    return rx.node == fw.node
        && rx.source == fw.source
        && rx.destination == fw.destination
        && rx.ipId == fw.ipId
        && fw.time >= rx.time - 0.00001
        && fw.time <= rx.time + 0.1;
}



static bool
AiConsumeMatch(
    const AiPacketEvent& rx,
    const std::vector<AiPacketEvent>& events,
    std::vector<bool>& used)
{
    for (size_t j = 0; j < events.size(); ++j)
    {
        if (!used[j] && AiPacketMatches(rx, events[j]))
        {
            used[j] = true;
            return true;
        }
    }
    return false;
}

static void
PrintAiTtlStats()
{
    uint32_t matched = 0;
    std::vector<bool> used(aiIpv4DropEvents.size(), false);

    for (const auto& rx : aiRxEvents)
    {
        for (size_t j = 0; j < aiIpv4DropEvents.size(); ++j)
        {
            if (!used[j] &&
                AiPacketMatches(rx, aiIpv4DropEvents[j]))
            {
                used[j] = true;
                ++matched;
                break;
            }
        }
    }

    std::cout << "[AI TTL VALIDATION]"
              << " Stored=" << aiIpv4DropEvents.size()
              << " MatchedRX=" << matched
              << std::endl;
}

static void
PrintAiForwardingStats()
{
    std::vector<bool> used(aiForwardEvents.size(), false);
    std::map<uint32_t, uint32_t> rxCount;
    std::map<uint32_t, uint32_t> matchedCount;

    for (const auto& rx : aiRxEvents)
    {
        rxCount[rx.node]++;

        for (size_t j = 0; j < aiForwardEvents.size(); ++j)
        {
            if (!used[j] && AiPacketMatches(rx, aiForwardEvents[j]))
            {
                used[j] = true;
                matchedCount[rx.node]++;
                break;
            }
        }
    }

    std::cout << "\n===== AI FORWARDING VALIDATION =====\n";

    for (const auto& entry : rxCount)
    {
        uint32_t node = entry.first;
        std::cout << "[AI FEATURE] Node=" << node
                  << " RX=" << entry.second
                  << " MatchedForward=" << matchedCount[node]
                  << std::endl;
    }
}


static void
AiIpv4DropTrace(uint32_t nodeId,
                const Ipv4Header& header,
                Ptr<const Packet> packet,
                Ipv4L3Protocol::DropReason reason,
                Ptr<Ipv4> ipv4,
                uint32_t interface)
{
    if (header.GetProtocol() != 17)
        return;

    if (reason == Ipv4L3Protocol::DROP_TTL_EXPIRED)
    {
        AiPacketEvent event{
            nodeId,
            header.GetSource(),
            header.GetDestination(),
            header.GetIdentification(),
            Simulator::Now().GetSeconds()
        };

        if (IsAiTransitPacket(event))
            aiIpv4DropEvents.push_back(event);
    }

    if (reason == Ipv4L3Protocol::DROP_NO_ROUTE)
    {
        AiPacketEvent event{
            nodeId,
            header.GetSource(),
            header.GetDestination(),
            header.GetIdentification(),
            Simulator::Now().GetSeconds()
        };

        if (IsAiTransitPacket(event))
            aiNoRouteEvents.push_back(event);
    }

    std::cout << "[AI IPV4 DROP]"
              << " Time=" << Simulator::Now().GetSeconds()
              << " Node=" << nodeId
              << " Source=" << header.GetSource()
              << " Destination=" << header.GetDestination()
              << " IP_ID=" << header.GetIdentification()
              << " Reason=" << static_cast<int>(reason)
              << std::endl;
}

static void
ForwardTrace(uint32_t nodeId,
             const Ipv4Header& header,
             Ptr<const Packet> packet,
             uint32_t interface)
{
    aiForwardEvents.push_back({
        nodeId,
        header.GetSource(),
        header.GetDestination(),
        header.GetIdentification(),
        Simulator::Now().GetSeconds()
    });

    std::cout << "[FORWARD] "
              << "Time=" << Simulator::Now().GetSeconds()
              << "s Node=" << nodeId
              << " Source=" << header.GetSource()
              << " Destination=" << header.GetDestination()
              << " IP_ID=" << header.GetIdentification()
              << " Interface=" << interface
              << " Bytes=" << packet->GetSize()
              << " UID=" << packet->GetUid()
              << std::endl;
}


// Monitor incoming IPv4 packets
// Experimental ARP monitoring at Wi-Fi MAC.
static void
AiArpMacTrace(uint32_t node,
              const char* direction,
              Ptr<const Packet> packet)
{
    double t = Simulator::Now().GetSeconds();

    if ((node != 32 && node != 5) || t < 20.0 || t > 31.0)
        return;

    Ptr<Packet> copy = packet->Copy();

    LlcSnapHeader llc;
    if (copy->GetSize() < llc.GetSerializedSize())
        return;

    copy->RemoveHeader(llc);

    if (llc.GetType() != 0x0806)
        return;

    // Validate ARP header fields before deserialization.
    if (copy->GetSize() < 8)
        return;

    uint8_t fields[8] = {};
    copy->CopyData(fields, 8);

    uint16_t protocolType =
        (uint16_t(fields[2]) << 8) | fields[3];

    uint8_t hardwareLen = fields[4];
    uint8_t protocolLen = fields[5];

    uint16_t opcode =
        (uint16_t(fields[6]) << 8) | fields[7];

    if (protocolType != 0x0800 ||
        protocolLen != 4 ||
        (hardwareLen != 1 &&
         hardwareLen != 6 &&
         hardwareLen != 8) ||
        (opcode != 1 && opcode != 2))
        return;

    uint32_t requiredSize = 16 + 2 * hardwareLen;

    if (copy->GetSize() < requiredSize)
        return;

    ArpHeader arp;
    if (copy->RemoveHeader(arp) != requiredSize)
        return;

    Ipv4Address source = arp.GetSourceIpv4Address();
    Ipv4Address destination = arp.GetDestinationIpv4Address();

    if (source != Ipv4Address("10.1.1.33") &&
        destination != Ipv4Address("10.1.1.33") &&
        source != Ipv4Address("10.1.1.6") &&
        destination != Ipv4Address("10.1.1.6"))
        return;

    std::cout << "[AI ARP MAC]"
              << " Time=" << t
              << " Node=" << node
              << " Direction=" << direction
              << " Type=" << (arp.IsRequest() ? "REQUEST" :
                            arp.IsReply() ? "REPLY" : "OTHER")
              << " Source=" << source
              << " Target=" << destination
              << " UID=" << packet->GetUid()
              << std::endl;
}

static void
AiArpMacTx(uint32_t node, Ptr<const Packet> packet)
{
    AiArpMacTrace(node, "TX", packet);
}

static void
AiArpMacRx(uint32_t node, Ptr<const Packet> packet)
{
    AiArpMacTrace(node, "RX", packet);
}

static void
AiWifiMacTx(uint32_t node, Ptr<const Packet> packet)
{
    double t = Simulator::Now().GetSeconds();

    if (node == 32 && t >= 40.15 && t <= 40.35)
    {
        std::cout << "[AI WIFI MAC TX]"
                  << " Time=" << t
                  << " Node=" << node
                  << " Bytes=" << packet->GetSize()
                  << " UID=" << packet->GetUid()
                  << std::endl;
    }
}

static void
AiWifiTxBegin(uint32_t node,
              Ptr<const Packet> packet,
              double txPower)
{
    double t = Simulator::Now().GetSeconds();

    if (node == 32 &&
        ((t >= 25.7 && t <= 28.7) ||
         (t >= 40.15 && t <= 40.35)))
    {
        std::cout << "[AI WIFI TX BEGIN]"
                  << " Time=" << t
                  << " Node=" << node
                  << " Bytes=" << packet->GetSize()
                  << " UID=" << packet->GetUid()
                  << " TxPower=" << txPower
                  << std::endl;
    }
}

static void
AiWifiTxDrop(uint32_t node, Ptr<const Packet> packet)
{
    double t = Simulator::Now().GetSeconds();

    if (t >= 40.0 && t <= 41.0)
    {
        std::cout << "[AI WIFI TX DROP]"
                  << " Time=" << t
                  << " Node=" << node
                  << " Bytes=" << packet->GetSize()
                  << " UID=" << packet->GetUid()
                  << std::endl;
    }
}

static void
AiWifiRxDrop(uint32_t node,
             Ptr<const Packet> packet,
             WifiPhyRxfailureReason reason)
{
    double t = Simulator::Now().GetSeconds();

    if ((node == 5 && t >= 25.7 && t <= 28.7) ||
        (t >= 40.0 && t <= 41.0))
    {
        std::cout << "[AI WIFI RX DROP]"
                  << " Time=" << t
                  << " Node=" << node
                  << " Reason=" << static_cast<int>(reason)
                  << " Bytes=" << packet->GetSize()
                  << " UID=" << packet->GetUid()
                  << std::endl;
    }
}

static void
AiArpDropTrace(uint32_t nodeId, Ptr<const Packet> packet)
{
    double t = Simulator::Now().GetSeconds();

    if (nodeId != 32 || t < 40.15 || t > 41.0)
        return;

    std::cout << "[AI ARP DROP]"
              << " Time=" << t
              << " Node=" << nodeId
              << " Bytes=" << packet->GetSize()
              << " UID=" << packet->GetUid();

    Ipv4Header header;

    if (packet->PeekHeader(header) &&
        header.GetSource() == Ipv4Address("10.1.1.33") &&
        header.GetDestination() == Ipv4Address("10.1.1.81"))
    {
        std::cout << " Source=" << header.GetSource()
                  << " Destination=" << header.GetDestination()
                  << " IP_ID=" << header.GetIdentification();
    }

    std::cout << std::endl;

    if (nodeId == 32 && packet->GetUid() == 60932)
    {
        Ptr<Node> node = NodeList::GetNode(nodeId);
        Ptr<Ipv4L3Protocol> ipv4 =
            node->GetObject<Ipv4L3Protocol>();

        if (ipv4 && ipv4->GetNInterfaces() > 1)
        {
            Ptr<Ipv4Interface> iface = ipv4->GetInterface(1);
            Ptr<ArpCache> cache = iface->GetArpCache();

            if (cache)
            {
                std::cout << "[AI ARP STATE]"
                          << " Time=" << t
                          << " Node=" << nodeId
                          << " UID=" << packet->GetUid()
                          << std::endl;

                Ptr<OutputStreamWrapper> stream =
                    Create<OutputStreamWrapper>(&std::cout);

                cache->PrintArpCache(stream);

                ArpCache::Entry* nextHopEntry =
                    cache->Lookup(Ipv4Address("10.1.1.6"));

                if (nextHopEntry)
                {
                    std::cout << "[AI ARP NEXT HOP DETAIL]"
                              << " Time=" << t
                              << " Node=" << nodeId
                              << " NextHop=10.1.1.6"
                              << " UID=" << packet->GetUid()
                              << " State=";

                    nextHopEntry->Print(std::cout);

                    std::cout << " Expired="
                              << (nextHopEntry->IsExpired() ? "YES" : "NO")
                              << std::endl;
                }

                Ptr<aodv::RoutingProtocol> aodvProtocol =
                    node->GetObject<aodv::RoutingProtocol>();

                if (aodvProtocol)
                {
                    std::cout << "[AI AODV ROUTE AT ARP DROP]"
                              << " Time=" << t
                              << " Node=" << nodeId
                              << " UID=" << packet->GetUid()
                              << std::endl;

                    aodvProtocol->PrintRoutingTable(stream);
                }
            }
        }
    }
}

static void
AiIpv4TxTrace(uint32_t nodeId,
              Ptr<const Packet> packet,
              Ptr<Ipv4> ipv4,
              uint32_t interface)
{
    if (nodeId != 32)
        return;

    double t = Simulator::Now().GetSeconds();

    if (t < 40.15 || t > 40.35)
        return;

    Ipv4Header header;

    if (!packet->PeekHeader(header))
        return;

    if (header.GetProtocol() != 17 ||
        header.GetSource() != Ipv4Address("10.1.1.33") ||
        header.GetDestination() != Ipv4Address("10.1.1.81"))
        return;

    std::cout << "[AI IPV4 TX]"
              << " Time=" << t
              << " Node=" << nodeId
              << " Source=" << header.GetSource()
              << " Destination=" << header.GetDestination()
              << " IP_ID=" << header.GetIdentification()
              << " Interface=" << interface
              << " Bytes=" << packet->GetSize()
              << " UID=" << packet->GetUid()
              << std::endl;
}

static void
RxTrace(uint32_t nodeId,
        Ptr<const Packet> packet,
        Ptr<Ipv4> ipv4,
        uint32_t interface)
{
    Ipv4Header header;
    if (!packet->PeekHeader(header))
    {
        return;
    }

    if (interface != 0 && header.GetProtocol() == 17 &&
        IsAiTransitPacket({
            nodeId,
            header.GetSource(),
            header.GetDestination(),
            header.GetIdentification(),
            Simulator::Now().GetSeconds()
        }))
    {
        aiRxEvents.push_back({
            nodeId,
            header.GetSource(),
            header.GetDestination(),
            header.GetIdentification(),
            Simulator::Now().GetSeconds()
        });
    }

    std::cout << "[RX MONITOR] "
              << "Source=" << header.GetSource()
              << " Destination=" << header.GetDestination()
              << " Protocol=" << unsigned(header.GetProtocol())
              << " IP_ID=" << header.GetIdentification()
              << " Time=" << Simulator::Now().GetSeconds()
              << "s Node=" << nodeId
              << " Interface=" << interface
              << " Bytes=" << packet->GetSize()
              << " UID=" << packet->GetUid()
              << std::endl;
}

NS_LOG_COMPONENT_DEFINE("VanetSpoofing");

int sentPackets = 0;
int receivedPackets = 0;
int totalBytes = 0;
double totalDelayMs = 0.0;
int delaySamples = 0;
int beaconMessages = 0;
int safetyMessages = 0;
int trafficMessages = 0;

int normalMessages = 0;
int spoofedMessagesSent = 0;
int spoofedMessagesDetected = 0;
int blockedSpoofedMessages = 0;

std::ofstream visualFile;

std::string detectionField = "sender vs claimedId";
int attackerVehicle = 19;
int spoofedIdentity = 0;
int victimVehicle = 2;
// Receive Black Hole mitigation alerts from RSU.
static void
ReceiveMitigationAlert(Ptr<Socket> socket)
{
    Ptr<Packet> packet;
    Address from;

    while ((packet = socket->RecvFrom(from)))
    {
        std::string payload(packet->GetSize(), '\0');

        if (!payload.empty())
        {
            packet->CopyData(
                reinterpret_cast<uint8_t*>(&payload[0]),
                packet->GetSize());
        }

        unsigned int nodeId = 0;
        unsigned int alertId = 0;
        int consumed = -1;
        bool hasAlertId = false;

        // Reliable format: BLOCK;node=20;id=1
        int parsed = std::sscanf(
            payload.c_str(),
            "BLOCK;node=%u;id=%u%n",
            &nodeId, &alertId, &consumed);

        if (parsed == 2 &&
            consumed == static_cast<int>(payload.size()) &&
            alertId > 0)
        {
            hasAlertId = true;
        }
        else
        {
            // Legacy format: BLOCK;node=20
            consumed = -1;
            parsed = std::sscanf(
                payload.c_str(),
                "BLOCK;node=%u%n",
                &nodeId, &consumed);

            if (parsed != 1 ||
                consumed != static_cast<int>(payload.size()))
            {
                std::cout << "[AI MITIGATION INVALID ALERT]"
                          << std::endl;
                continue;
            }
        }

        if (nodeId >= aiMitigationVehicleAddresses.size())
        {
            std::cout << "[AI MITIGATION INVALID NODE]"
                      << std::endl;
            continue;
        }

        // Reject legacy alerts when reliable mode is enabled.
        if (reliableAlerts && !hasAlertId)
        {
            std::cout << "[AI ALERT LEGACY REJECTED] "
                      << "Reason=MISSING_ALERT_ID"
                      << std::endl;
            continue;
        }

        // Source IP consistency check for all accepted alerts.
        // This is NOT cryptographic authentication.
        if (!InetSocketAddress::IsMatchingType(from) ||
            InetSocketAddress::ConvertFrom(from).GetIpv4() !=
                Ipv4Address("10.1.1.81"))
        {
            std::cout << "[AI ALERT SOURCE MISMATCH]"
                      << std::endl;
            continue;
        }

        Ptr<Node> receiverNode = socket->GetNode();

        Ptr<aodv::RoutingProtocol> protocol =
            receiverNode->GetObject<aodv::RoutingProtocol>();

        if (!protocol)
        {
            std::cout << "[AI MITIGATION AODV MISSING]"
                      << std::endl;
            continue;
        }

        Ipv4Address attackerAddress(
            ("10.1.1." +
             std::to_string(nodeId + 1)).c_str());

        protocol->BlockMaliciousNextHop(attackerAddress);

        std::cout << "[AI MITIGATION ALERT RECEIVED] "
                  << "Time=" << Simulator::Now().GetSeconds()
                  << " Receiver=" << receiverNode->GetId()
                  << " BlockedNode=" << nodeId
                  << " BlockedIP=" << attackerAddress
                  << std::endl;

        if (hasAlertId && reliableAlerts)
        {
            uint32_t vehicleId = receiverNode->GetId();

            std::string ack =
                "ACK;node=" + std::to_string(nodeId) +
                ";id=" + std::to_string(alertId) +
                ";vehicle=" + std::to_string(vehicleId);

            Ptr<Packet> ackPacket = Create<Packet>(
                reinterpret_cast<const uint8_t*>(ack.data()),
                ack.size());

            int result = socket->SendTo(
                ackPacket,
                0,
                InetSocketAddress(
                    Ipv4Address("10.1.1.81"), 8300));

            std::cout << "[AI ACK SENT] "
                      << "Time=" << Simulator::Now().GetSeconds()
                      << " Vehicle=" << vehicleId
                      << " AlertID=" << alertId
                      << " SendResult=" << result
                      << std::endl;
        }
    }
}
// Send mitigation alerts from RSU to vehicles.
// Send one alert round, skipping vehicles with confirmed ACKs.
static void
SendSelectiveAlertRound(uint32_t maliciousNode,
                        uint32_t alertId,
                        uint32_t attempt)
{
    std::string payload =
        "BLOCK;node=" + std::to_string(maliciousNode) +
        ";id=" + std::to_string(alertId);

    uint32_t sent = 0;
    uint32_t skipped = 0;

    for (uint32_t i = 0;
         i < aiMitigationVehicleAddresses.size(); ++i)
    {
        if (i == maliciousNode)
            continue;

        if (aiAcknowledgedAlerts.count({alertId, i}) != 0)
        {
            ++skipped;
            continue;
        }

        Ptr<Packet> packet = Create<Packet>(
            reinterpret_cast<const uint8_t*>(payload.data()),
            payload.size());

        int result = aiMitigationSender->SendTo(
            packet, 0,
            InetSocketAddress(
                aiMitigationVehicleAddresses[i], 8200));

        ++sent;

        std::cout << "[AI MITIGATION ALERT SENT] "
                  << "Time=" << Simulator::Now().GetSeconds()
                  << " Target=" << i
                  << " MaliciousNode=" << maliciousNode
                  << " AlertID=" << alertId
                  << " Attempt=" << attempt
                  << " SendResult=" << result
                  << std::endl;
    }

    std::cout << "[AI SELECTIVE ROUND] "
              << "Time=" << Simulator::Now().GetSeconds()
              << " AlertID=" << alertId
              << " Attempt=" << attempt
              << " Sent=" << sent
              << " AlreadyAcknowledged=" << skipped
              << std::endl;
}

// Retry the same AlertID, not a new campaign.
static void
RetryMitigationAlerts(uint32_t maliciousNode,
                      uint32_t alertId,
                      uint32_t retry)
{
    auto it = aiActiveAlertNodes.find(alertId);

    if (it == aiActiveAlertNodes.end() ||
        it->second != maliciousNode)
    {
        return;
    }

    SendSelectiveAlertRound(
        maliciousNode, alertId, retry);

    if (retry < aiAlertRetryLimit)
    {
        Simulator::Schedule(
            Seconds(aiAlertRetryInterval),
            &RetryMitigationAlerts,
            maliciousNode, alertId, retry + 1);
    }
}

// Start mitigation alert distribution.
static void
SendMitigationAlerts(uint32_t maliciousNode)
{
    if (!aiMitigationSender ||
        maliciousNode >= aiMitigationVehicleAddresses.size())
    {
        std::cout << "[AI MITIGATION ERROR] Invalid sender or node"
                  << std::endl;
        return;
    }

    if (reliableAlerts)
    {
        ++aiAlertSequence;

        if (aiAlertSequence == 0)
        {
            NS_FATAL_ERROR("AI AlertID overflow");
        }

        uint32_t alertId = aiAlertSequence;

        aiActiveAlertNodes[alertId] = maliciousNode;

        std::cout << "[AI RELIABLE ALERT CREATED] "
                  << "Time=" << Simulator::Now().GetSeconds()
                  << " MaliciousNode=" << maliciousNode
                  << " AlertID=" << alertId
                  << std::endl;

        SendSelectiveAlertRound(
            maliciousNode, alertId, 0);

        if (aiAlertRetryLimit > 0)
        {
            Simulator::Schedule(
                Seconds(aiAlertRetryInterval),
                &RetryMitigationAlerts,
                maliciousNode, alertId, 1);
        }

        return;
    }

    // Preserve the original legacy alert behavior.
    std::string payload =
        "BLOCK;node=" + std::to_string(maliciousNode);

    for (uint32_t i = 0;
         i < aiMitigationVehicleAddresses.size(); ++i)
    {
        if (i == maliciousNode)
            continue;

        Ptr<Packet> packet = Create<Packet>(
            reinterpret_cast<const uint8_t*>(payload.data()),
            payload.size());

        int result = aiMitigationSender->SendTo(
            packet, 0,
            InetSocketAddress(
                aiMitigationVehicleAddresses[i], 8200));

        std::cout << "[AI MITIGATION ALERT SENT] "
                  << "Time=" << Simulator::Now().GetSeconds()
                  << " Target=" << i
                  << " MaliciousNode=" << maliciousNode
                  << " SendResult=" << result
                  << std::endl;
    }
}

// Receive mitigation acknowledgements at RSU 80.
static void
ReceiveMitigationAck(Ptr<Socket> socket)
{
    Ptr<Packet> packet;
    Address from;

    while ((packet = socket->RecvFrom(from)))
    {
        std::string payload(packet->GetSize(), '\0');

        if (!payload.empty())
        {
            packet->CopyData(
                reinterpret_cast<uint8_t*>(&payload[0]),
                packet->GetSize());
        }

        unsigned int node = 0;
        unsigned int id = 0;
        unsigned int vehicle = 0;
        char extra = '\0';

        int parsed = std::sscanf(
            payload.c_str(),
            "ACK;node=%u;id=%u;vehicle=%u%c",
            &node, &id, &vehicle, &extra);

        if (parsed != 3 ||
            vehicle >= aiMitigationVehicleAddresses.size() ||
            node >= aiMitigationVehicleAddresses.size() ||
            id == 0)
        {
            std::cout << "[AI ACK INVALID] "
                      << "Payload=" << payload
                      << std::endl;
            continue;
        }

        // Validate the claimed vehicle against the UDP source IP.
        if (!InetSocketAddress::IsMatchingType(from) ||
            InetSocketAddress::ConvertFrom(from).GetIpv4() !=
                aiMitigationVehicleAddresses[vehicle])
        {
            std::cout << "[AI ACK SOURCE MISMATCH] "
                      << "Vehicle=" << vehicle
                      << std::endl;
            continue;
        }

        auto active = aiActiveAlertNodes.find(id);

        if (active == aiActiveAlertNodes.end() ||
            active->second != node ||
            vehicle == node)
        {
            std::cout << "[AI ACK UNKNOWN CAMPAIGN] "
                      << "AlertID=" << id
                      << " Node=" << node
                      << " Vehicle=" << vehicle
                      << std::endl;
            continue;
        }

        bool firstAck =
            aiAcknowledgedAlerts.insert({id, vehicle}).second;

        std::cout << "[AI ACK RECEIVED] "
                  << "Time=" << Simulator::Now().GetSeconds()
                  << " Node=" << node
                  << " AlertID=" << id
                  << " Vehicle=" << vehicle
                  << " FirstAck=" << firstAck
                  << std::endl;
    }
}

static void
ReceiveAiReport(Ptr<Socket> socket)
{
    Ptr<Packet> packet;

    while ((packet = socket->Recv()))
    {
        if (independentAiMitigation)
        {
            std::cout << "[AI UDP REPORT IGNORED] "
                      << "Time=" << Simulator::Now().GetSeconds()
                      << " Reason=INDEPENDENT_MODE"
                      << std::endl;
            continue;
        }
        std::cout << "[RSU AI REPORT] "
                  << "Time=" << Simulator::Now().GetSeconds()
                  << "s Bytes=" << packet->GetSize();

        std::string payload(packet->GetSize(), '\0');

        if (!payload.empty())
        {
            packet->CopyData(
                reinterpret_cast<uint8_t*>(&payload[0]),
                packet->GetSize());
        }

        if (payload.rfind("AI;", 0) == 0)
        {
            std::cout << " Payload=" << payload;
        }
        else
        {
            std::cout << " Payload=TEST_OR_INVALID";
        }

        std::cout << std::endl;

        if (payload.rfind("AI;", 0) == 0)
        {
            std::map<std::string, std::string> fields;

            std::string::size_type pos = 3;

            while (pos < payload.size())
            {
                auto end = payload.find(';', pos);
                if (end == std::string::npos)
                    end = payload.size();

                auto eq = payload.find('=', pos);

                if (eq != std::string::npos && eq < end)
                {
                    fields[payload.substr(pos, eq - pos)] =
                        payload.substr(eq + 1, end - eq - 1);
                }

                pos = end + 1;
            }

            try
            {
                int node = std::stoi(fields.at("node"));
                int window = std::stoi(fields.at("window"));

                double rx = std::stod(fields.at("rx"));
                double forwarded = std::stod(fields.at("forwarded"));
                double inactive = std::stod(fields.at("inactive"));
                double eligible = std::stod(fields.at("eligible"));
                double unexplained = std::stod(fields.at("unexplained"));
                double ratio = std::stod(fields.at("ratio"));

                if (node < 0 || node >= 80 ||
                    window < 0 ||
                    rx < 0 || forwarded < 0 ||
                    inactive < 0 || eligible < 0 ||
                    unexplained < 0 ||
                    ratio < 0 || ratio > 100)
                {
                    std::cout << "[RSU AI ERROR] Invalid feature values"
                              << std::endl;
                    continue;
                }

                // Identify reports by vehicle and time window.
                auto reportKey = std::make_pair(
                    static_cast<uint32_t>(node),
                    static_cast<uint32_t>(window));

                if (!aiProcessedReports.insert(reportKey).second)
                {
                    std::cout << "[RSU AI DUPLICATE]"
                              << " Time=" << Simulator::Now().GetSeconds()
                              << " Node=" << node
                              << " Window=" << window
                              << " Action=IGNORED"
                              << std::endl;
                    continue;
                }

                if (eligible < 3)
                {
                    std::cout << "[RSU AI DECISION] "
                              << "Node=" << node
                              << " Window=" << window
                              << " Decision=INSUFFICIENT_DATA"
                              << std::endl;
                    continue;
                }

                std::array<double, 6> features = {
                    rx, forwarded, inactive,
                    eligible, unexplained, ratio
                };

                double score =
                    VanetAiRf::PredictProbability(features);

                std::cout << "[RSU AI DECISION] "
                          << "Time=" << Simulator::Now().GetSeconds()
                          << " Node=" << node
                          << " Window=" << window
                          << " Score=" << score
                          << " Decision="
                          << (score > 0.5 ? "BLACK_HOLE" : "NORMAL")
                          << std::endl;
                // Trigger mitigation only after AI detection.
                if (score > 0.5 && enableMitigation)
                {
                    std::cout << "[AI MITIGATION TRIGGER] "
                              << "Time=" << Simulator::Now().GetSeconds()
                              << " DetectedNode=" << node
                              << " Score=" << score
                              << std::endl;

                    uint32_t maliciousNode = static_cast<uint32_t>(node);
                    // Protect RSU AODV locally before distributing alerts.
                    Ptr<Node> rsuNode = socket->GetNode();

                    Ptr<aodv::RoutingProtocol> rsuAodv =
                        rsuNode->GetObject<aodv::RoutingProtocol>();

                    if (!rsuAodv)
                    {
                        NS_FATAL_ERROR("RSU AODV protocol missing");
                    }

                    Ipv4Address attackerAddress(
                        ("10.1.1." +
                         std::to_string(maliciousNode + 1)).c_str());

                    rsuAodv->BlockMaliciousNextHop(attackerAddress);

                    std::cout << "[AI RSU PROTECTION] "
                              << "Time=" << Simulator::Now().GetSeconds()
                              << " RSU=" << rsuNode->GetId()
                              << " BlockedNode=" << maliciousNode
                              << " BlockedIP=" << attackerAddress
                              << std::endl;


                    if (!alertOnce ||
                        aiAlertedNodes.insert(maliciousNode).second)
                    {
                        SendMitigationAlerts(maliciousNode);
                    }
                    else
                    {
                        std::cout << "[AI ALERT DUPLICATE SKIPPED] "
                                  << "Time=" << Simulator::Now().GetSeconds()
                                  << " Node=" << maliciousNode
                                  << std::endl;
                    }
                }
            }
            catch (const std::exception&)
            {
                std::cout << "[RSU AI ERROR] Invalid report format"
                          << std::endl;
            }
        }
    }
}

static void
ReceivePacket(Ptr<Socket> socket)
{
    Ptr<Packet> packet;
    Address from;

    while ((packet = socket->RecvFrom(from)))
    {
TimestampTag timestamp;

if (packet->FindFirstMatchingByteTag(timestamp))
{
    Time delay = Simulator::Now() - timestamp.GetTimestamp();
    totalDelayMs += delay.GetMilliSeconds();
    delaySamples++;
}
        receivedPackets++;
        totalBytes += packet->GetSize();

        uint8_t *buffer = new uint8_t[packet->GetSize() + 1];
        packet->CopyData(buffer, packet->GetSize());
        buffer[packet->GetSize()] = '\0';

        std::string msg = std::string(reinterpret_cast<char *>(buffer));
        delete[] buffer;

        std::cout << "\n[APP PACKET]" << std::endl;
        std::cout << "Time: " << Simulator::Now().GetSeconds() << " s" << std::endl;
        std::cout << "Payload: " << msg << std::endl;

        if (msg.find("msgType=SAFETY_ALERT") != std::string::npos)
        {
            safetyMessages++;
            std::cout << "[SECURITY CLASS] High-priority safety message" << std::endl;
        }
        else if (msg.find("msgType=SPEED_REPORT") != std::string::npos ||
                 msg.find("msgType=TRAFFIC_STATUS") != std::string::npos)
        {
            trafficMessages++;
            std::cout << "[SECURITY CLASS] Traffic information message" << std::endl;
        }
        else if (msg.find("msgType=BEACON") != std::string::npos)
        {
            beaconMessages++;
            std::cout << "[SECURITY CLASS] Periodic beacon message" << std::endl;
        }

        size_t senderPos = msg.find("sender=vehicle");
        size_t claimedPos = msg.find("claimedId=");

        if (senderPos != std::string::npos && claimedPos != std::string::npos)
        {
            size_t senderStart = senderPos + std::string("sender=vehicle").length();
            size_t senderEnd = msg.find(";", senderStart);
            if (senderEnd == std::string::npos)
            {
                senderEnd = msg.length();
            }
            std::string senderId = msg.substr(senderStart, senderEnd - senderStart);

            size_t claimedStart = claimedPos + std::string("claimedId=").length();
            size_t claimedEnd = msg.find(";", claimedStart);
            if (claimedEnd == std::string::npos)
            {
                claimedEnd = msg.length();
            }
            std::string claimedId = msg.substr(claimedStart, claimedEnd - claimedStart);

            if (senderId != claimedId)
            {
                spoofedMessagesDetected++;
                blockedSpoofedMessages++;

                std::cout << "[DETECTION] " << Simulator::Now().GetSeconds()
                          << "s -> spoofing detected: sender=vehicle" << senderId
                          << " but claimedId=" << claimedId << std::endl;

                std::cout << "[DETECTION FIELD] detection based on mismatch between sender and claimedId"
                          << std::endl;

                std::cout << "[AI DECISION] message classified as malicious" << std::endl;
                std::cout << "[PREVENTION] spoofed packet dropped" << std::endl;
                std::cout << "[PREVENTION] attacker vehicle" << senderId
                          << " marked as suspicious" << std::endl;
                return;
            }
            else
            {
                normalMessages++;
                std::cout << "[DETECTION] " << Simulator::Now().GetSeconds()
                          << "s -> no spoofing: sender matches claimedId" << std::endl;
            }
        }
    }
}
#if 0  // Unused while spoofing attack is disabled
static void
SendMessage(Ptr<Socket> socket, std::string message)
{
    Ptr<Packet> packet = Create<Packet>(
        reinterpret_cast<const uint8_t *>(message.c_str()),
        message.size());
TimestampTag timestamp;
timestamp.SetTimestamp(Simulator::Now());
packet->AddByteTag(timestamp);
    socket->Send(packet);
}
#endif  // End unused SendMessage

static void
SendPeriodicMessage(Ptr<Socket> socket, std::string message, double interval, double stopTime)
{
    if (Simulator::Now().GetSeconds() >= stopTime)
    {
        return;
    }

    Ptr<Packet> packet = Create<Packet>(
        reinterpret_cast<const uint8_t *>(message.c_str()),
        message.size());
TimestampTag timestamp;
timestamp.SetTimestamp(Simulator::Now());
packet->AddByteTag(timestamp);
    socket->Send(packet);
    sentPackets++;

    Simulator::Schedule(Seconds(interval), &SendPeriodicMessage, socket, message, interval, stopTime);
}


// ACTIVITY-AWARE APPLICATION TRAFFIC
struct ActivityWindow
{
    double first = 0.0;
    double last = 0.0;
    bool defined = false;
};

static std::vector<ActivityWindow> vehicleActivity;
// Dense traffic monitoring
static std::vector<uint64_t> denseSentPerVehicle;
static std::vector<Ipv4Address> denseVehicleAddresses;
static uint64_t denseTotalSent = 0;

static bool
IsVehicleActive(uint32_t id, double now)
{
    if (id >= vehicleActivity.size())
        return false;

    const auto &a = vehicleActivity[id];
    return a.defined && now >= a.first && now < a.last;
}


static void
PrintAiUnifiedStats()
{
    std::vector<bool> usedFw(aiForwardEvents.size(), false);
    std::vector<bool> usedTtl(aiIpv4DropEvents.size(), false);
    std::vector<bool> usedNoRoute(aiNoRouteEvents.size(), false);

    struct Counts {
        uint32_t rx = 0, forwarded = 0;
        uint32_t ttl = 0, inactive = 0, noRoute = 0;
        uint32_t unexplained = 0;
    };

    std::map<uint32_t, Counts> stats;
    std::map<std::pair<uint32_t, int>, Counts> windows;

    for (const auto& rx : aiRxEvents)
    {
        int start = static_cast<int>(rx.time / 10.0) * 10;

        auto& c = stats[rx.node];
        auto& w = windows[{rx.node, start}];

        c.rx++;
        w.rx++;

        if (AiConsumeMatch(rx, aiForwardEvents, usedFw))
        {
            c.forwarded++;
            w.forwarded++;
        }
        else if (AiConsumeMatch(rx, aiIpv4DropEvents, usedTtl))
        {
            c.ttl++;
            w.ttl++;
        }
        else if (!IsVehicleActive(rx.node, rx.time))
        {
            c.inactive++;
            w.inactive++;
        }
        else if (AiConsumeMatch(rx, aiNoRouteEvents, usedNoRoute))
        {
            c.noRoute++;
            w.noRoute++;
        }
        else
        {
            c.unexplained++;
            w.unexplained++;
        }
    }

    std::cout << "\n===== AI UNIFIED VALIDATION =====\n";

    for (const auto& entry : stats)
    {
        const auto& c = entry.second;

        std::cout << "[AI UNIFIED] Node=" << entry.first
                  << " RX=" << c.rx
                  << " Forwarded=" << c.forwarded
                  << " TTL=" << c.ttl
                  << " Inactive=" << c.inactive
                  << " NoRoute=" << c.noRoute
                  << " Unexplained=" << c.unexplained
                  << std::endl;
    }

    std::cout << "\n===== AI 10-SECOND FEATURES =====\n";

    for (const auto& entry : windows)
    {
        uint32_t node = entry.first.first;
        int start = entry.first.second;
        const auto& w = entry.second;

        uint32_t eligible = w.rx - w.inactive - w.ttl - w.noRoute;

        double ratio = eligible > 0
            ? 100.0 * w.unexplained / eligible
            : 0.0;

        std::cout << "[AI WINDOW] Node=" << node
                  << " Start=" << start
                  << " End=" << start + 10
                  << " RX=" << w.rx
                  << " Forwarded=" << w.forwarded
                  << " Inactive=" << w.inactive
                  << " TTL=" << w.ttl
                  << " NoRoute=" << w.noRoute
                  << " Eligible=" << eligible
                  << " Unexplained=" << w.unexplained
                  << " Ratio=" << ratio
                  << std::endl;
    }
}

static void
SendAiWindowReport(Ptr<Socket> socket,
                   uint32_t node,
                   double start,
                   double end)
{
    uint32_t rxCount = 0;
    uint32_t forwarded = 0;
    uint32_t ttl = 0;
    uint32_t inactive = 0;
    uint32_t noRoute = 0;
    uint32_t unexplained = 0;

    std::vector<bool> usedFw(aiForwardEvents.size(), false);
    std::vector<bool> usedTtl(aiIpv4DropEvents.size(), false);
    std::vector<bool> usedNr(aiNoRouteEvents.size(), false);

    for (const auto& rx : aiRxEvents)
    {
        if (rx.node != node ||
            rx.time < start ||
            rx.time >= end)
            continue;

        rxCount++;

        if (AiConsumeMatch(rx, aiForwardEvents, usedFw))
            forwarded++;
        else if (AiConsumeMatch(rx, aiIpv4DropEvents, usedTtl))
            ttl++;
        else if (!IsVehicleActive(node, rx.time))
            inactive++;
        else if (AiConsumeMatch(rx, aiNoRouteEvents, usedNr))
            noRoute++;
        else
            unexplained++;
    }

    uint32_t eligible = rxCount - inactive - ttl - noRoute;

    double ratio = eligible > 0
        ? 100.0 * unexplained / eligible
        : 0.0;

    std::string payload =
        "AI;node=" + std::to_string(node) +
        ";window=" + std::to_string(static_cast<int>(start)) +
        ";rx=" + std::to_string(rxCount) +
        ";forwarded=" + std::to_string(forwarded) +
        ";inactive=" + std::to_string(inactive) +
        ";ttl=" + std::to_string(ttl) +
        ";noroute=" + std::to_string(noRoute) +
        ";eligible=" + std::to_string(eligible) +
        ";unexplained=" + std::to_string(unexplained) +
        ";ratio=" + std::to_string(ratio);

    Ptr<Packet> packet = Create<Packet>(
        reinterpret_cast<const uint8_t*>(payload.data()),
        payload.size());

    uint64_t reportUid = packet->GetUid();

    int result = socket->Send(packet);

    std::cout << "[AI LIVE SEND] "
              << "UID=" << reportUid << " "
              << "Time=" << Simulator::Now().GetSeconds()
              << " Node=" << node
              << " Window=" << start
              << " RX=" << rxCount
              << " Unexplained=" << unexplained
              << " Ratio=" << ratio
              << " SendResult=" << result
              << std::endl;
}


// Independent AI evaluation using centralized ns-3 traces.
// Experimental simulation observer, not a physical RSU sensor.
static void
EvaluateAiWindowIndependent(uint32_t node,
                            double start,
                            double end)
{
    uint32_t rxCount = 0;
    uint32_t forwarded = 0;
    uint32_t ttl = 0;
    uint32_t inactive = 0;
    uint32_t noRoute = 0;
    uint32_t unexplained = 0;

    std::vector<bool> usedFw(aiForwardEvents.size(), false);
    std::vector<bool> usedTtl(aiIpv4DropEvents.size(), false);
    std::vector<bool> usedNr(aiNoRouteEvents.size(), false);

    for (const auto& rx : aiRxEvents)
    {
        if (rx.node != node ||
            rx.time < start ||
            rx.time >= end)
            continue;

        ++rxCount;

        if (AiConsumeMatch(rx, aiForwardEvents, usedFw))
            ++forwarded;
        else if (AiConsumeMatch(rx, aiIpv4DropEvents, usedTtl))
            ++ttl;
        else if (!IsVehicleActive(node, rx.time))
            ++inactive;
        else if (AiConsumeMatch(rx, aiNoRouteEvents, usedNr))
            ++noRoute;
        else
            ++unexplained;
    }

    uint32_t eligible =
        rxCount - inactive - ttl - noRoute;

    double ratio = eligible > 0
        ? 100.0 * unexplained / eligible
        : 0.0;

    if (eligible < 3)
    {
        std::cout << "[AI INDEPENDENT DECISION] "
                  << "Time=" << Simulator::Now().GetSeconds()
                  << " Node=" << node
                  << " Window=" << start
                  << " RX=" << rxCount
                  << " Forwarded=" << forwarded
                  << " ExcludedTTL=" << ttl
                  << " ExcludedInactive=" << inactive
                  << " ExcludedNoRoute=" << noRoute
                  << " Eligible=" << eligible
                  << " Unexplained=" << unexplained
                  << " Decision=INSUFFICIENT_DATA"
                  << std::endl;
        return;
    }

    std::array<double, 6> features = {
        static_cast<double>(rxCount),
        static_cast<double>(forwarded),
        static_cast<double>(inactive),
        static_cast<double>(eligible),
        static_cast<double>(unexplained),
        ratio
    };

    double score =
        VanetAiRf::PredictProbability(features);

    std::cout << "[AI INDEPENDENT DECISION] "
              << "Time=" << Simulator::Now().GetSeconds()
              << " Node=" << node
              << " Window=" << start
              << " RX=" << rxCount
              << " Forwarded=" << forwarded
              << " Eligible=" << eligible
              << " Unexplained=" << unexplained
              << " Ratio=" << ratio
              << " Score=" << score
              << " Decision="
              << (score > 0.5 ? "BLACK_HOLE" : "NORMAL")
              << std::endl;

    // Diagnostic-only unless independent mitigation is enabled.
    if (!independentAiMitigation ||
        !enableMitigation ||
        score <= 0.5)
    {
        return;
    }

    if (!aiIndependentRsuNode)
    {
        NS_FATAL_ERROR("Independent AI RSU is not configured");
    }

    uint32_t maliciousNode = node;

    Ptr<aodv::RoutingProtocol> rsuAodv =
        aiIndependentRsuNode->GetObject<aodv::RoutingProtocol>();

    if (!rsuAodv)
    {
        NS_FATAL_ERROR("Independent AI RSU AODV missing");
    }

    Ipv4Address attackerAddress(
        ("10.1.1." +
         std::to_string(maliciousNode + 1)).c_str());

    // Protect the RSU immediately.
    rsuAodv->BlockMaliciousNextHop(attackerAddress);

    std::cout << "[AI INDEPENDENT MITIGATION] "
              << "Time=" << Simulator::Now().GetSeconds()
              << " RSU=" << aiIndependentRsuNode->GetId()
              << " BlockedNode=" << maliciousNode
              << " Score=" << score
              << std::endl;

    // One alert campaign per attacker; selective retries
    // are handled by the existing reliable-alert mechanism.
    if (aiAlertedNodes.insert(maliciousNode).second)
    {
        SendMitigationAlerts(maliciousNode);
    }
    else
    {
        std::cout << "[AI INDEPENDENT ALERT SKIPPED] "
                  << "Node=" << maliciousNode
                  << " Reason=ALREADY_ALERTED"
                  << std::endl;
    }

}

static void
SendPeriodicMessageActive(
    Ptr<Socket> socket,
    uint32_t sender,
    uint32_t receiver,
    std::string message,
    double interval,
    double stopTime)
{
    double now = Simulator::Now().GetSeconds();

    if (now >= stopTime)
        return;

    if (IsVehicleActive(sender, now) &&
        IsVehicleActive(receiver, now))
    {
        Ptr<Packet> packet = Create<Packet>(
            reinterpret_cast<const uint8_t*>(message.c_str()),
            message.size());

        TimestampTag timestamp;
        timestamp.SetTimestamp(Simulator::Now());
        packet->AddByteTag(timestamp);

        int result = socket->Send(packet);

        if (result >= 0)
            sentPackets++;
    }

    Simulator::Schedule(
        Seconds(interval),
        &SendPeriodicMessageActive,
        socket,
        sender,
        receiver,
        message,
        interval,
        stopTime);
}

static void
PrintAttackStep(std::string msg)
{
    std::cout << "[ATTACK STEP] " << Simulator::Now().GetSeconds()
              << "s -> " << msg << std::endl;
}
// DENSE TRAFFIC: 10 packets per second
static void
SendDenseTraffic(Ptr<Socket> socket,
                 uint32_t sender,
                 double stopTime)
{
    double now = Simulator::Now().GetSeconds();

    if (now >= stopTime ||
        !IsVehicleActive(sender, now))
        return;

    uint32_t count = denseVehicleAddresses.size();

    for (uint32_t offset = 1; offset < count; ++offset)
    {
        uint32_t receiver = (sender + offset) % count;

        if (!IsVehicleActive(receiver, now))
            continue;
        std::string msg =
            "msgType=BEACON;sender=vehicle" +
            std::to_string(sender) +
            ";claimedId=" + std::to_string(sender);

        Ptr<Packet> packet = Create<Packet>(
            reinterpret_cast<const uint8_t*>(msg.c_str()),
            msg.size());

        TimestampTag tag;
        tag.SetTimestamp(Simulator::Now());
        packet->AddByteTag(tag);

        int result = socket->SendTo(
            packet, 0,
            InetSocketAddress(
                denseVehicleAddresses[receiver], 7001));

        if (result >= 0)
        {
            sentPackets++;
            denseTotalSent++;
            denseSentPerVehicle[sender]++;
        }
        break;
    }

    Simulator::Schedule(
        Seconds(0.1), &SendDenseTraffic,
        socket, sender, stopTime);
}
int
 main(int argc, char *argv[])
{
bool enableBlackhole = true;

uint32_t attackerId = 20;
bool securityInjectionTest = false;
bool normalAiEvaluation = false;
bool disableAttackerAiReports = false;

    double trafficScale = 1.0;
bool enableDenseTraffic = false;
    uint64_t runId = 1;
    CommandLine cmd(__FILE__);
cmd.AddValue(
    "enableMitigation",
    "Enable or disable AI-based Black Hole mitigation",
    enableMitigation);
    cmd.AddValue("enableBlackhole",
                 "Enable or disable Black Hole packet dropping",
                 enableBlackhole);
    cmd.AddValue(
        "disableAttackerAiReports",
        "Disable attacker AI reports for independent detection test",
        disableAttackerAiReports);
    cmd.AddValue("attackerId",
                 "Vehicle ID used as Black Hole attacker",
                 attackerId);
    cmd.AddValue("trafficScale", "Multiplier for periodic message intervals", trafficScale);
cmd.AddValue("enableDenseTraffic", "Enable 10 packets/s per active vehicle", enableDenseTraffic);
    cmd.AddValue("runId", "NS-3 random run number", runId);
    cmd.AddValue("alertOnce", "Send AI mitigation alerts only once per attacker", alertOnce);
    cmd.AddValue(
        "independentAiMitigation",
        "Use centralized independent AI decisions for mitigation",
        independentAiMitigation);
    cmd.AddValue("reliableAlerts", "Enable ACK-based selective mitigation alerts", reliableAlerts);
    cmd.AddValue(
        "securityInjectionTest",
        "Inject unauthorized BLOCK and ACK messages",
        securityInjectionTest);
    cmd.AddValue(
        "normalAiEvaluation",
        "Evaluate normal vehicles without enabling mitigation",
        normalAiEvaluation);
    cmd.Parse(argc, argv);
    if (runId == 0)
        NS_FATAL_ERROR("runId must be >= 1");
    if (trafficScale <= 0.0 || !std::isfinite(trafficScale))
        NS_FATAL_ERROR("trafficScale must be positive and finite");

    RngSeedManager::SetSeed(12345);
RngSeedManager::SetRun(runId);
    std::srand(std::time(nullptr));

    visualFile.open("/home/adnan/vanet/attack_visual.txt");
    if (!visualFile.is_open())
    {
        std::cerr << "Could not open attack_visual.txt" << std::endl;
        return 1;
    }

    uint32_t numVehicles = 80;
    uint32_t numRsu = 2;
    double simTime = 120.0;

    vehicleActivity.assign(numVehicles, ActivityWindow{});

    std::ifstream activityFile(
        "/home/adnan/vanet/vehicle_activity.txt");

    if (!activityFile.is_open())
        NS_FATAL_ERROR("Cannot open vehicle_activity.txt");

    int id;
    double first, last;
    uint32_t loaded = 0;

    while (activityFile >> id >> first >> last)
    {
        if (id < 0 || id >= static_cast<int>(numVehicles))
            NS_FATAL_ERROR("Invalid vehicle ID in activity file");

        if (first < 0 || last <= first || last > simTime)
            NS_FATAL_ERROR("Invalid vehicle activity times");

        if (vehicleActivity[id].defined)
            NS_FATAL_ERROR("Duplicate vehicle activity entry");

        vehicleActivity[id] = {first, last, true};
        loaded++;
    }

    if (loaded != numVehicles)
        NS_FATAL_ERROR("Incomplete vehicle activity data");


    std::cout << "[ACTIVITY TRAFFIC] Loaded "
              << loaded << " vehicles" << std::endl;


spoofedIdentity = 1 + std::rand() % 15;
while (spoofedIdentity == attackerVehicle)
{
    spoofedIdentity = 1 + std::rand() % 15;
}

victimVehicle = 1 + std::rand() % 15;
while (victimVehicle == attackerVehicle || victimVehicle == spoofedIdentity)
{
    victimVehicle = 1 + std::rand() % 15;
}
double attackTime1 = 15.0;
double attackTime2 = 18.0;
double attackTime3 = 22.0;
double attackTime4 = 26.0;
    visualFile << (int)attackTime1 << " " << attackerVehicle << " attacker\n";
    visualFile << (int)attackTime1 << " " << spoofedIdentity << " spoofed\n";
    visualFile << (int)attackTime1 << " " << victimVehicle << " victim\n";
visualFile << (int)attackTime1 << " " << attackerVehicle << " accident\n";
    visualFile << (int)attackTime2 << " " << attackerVehicle << " attacker\n";
    visualFile << (int)attackTime2 << " " << spoofedIdentity << " spoofed\n";

    visualFile << (int)attackTime3 << " " << attackerVehicle << " attacker\n";
    visualFile << (int)attackTime3 << " " << victimVehicle << " victim\n";

    visualFile << (int)attackTime4 << " " << attackerVehicle << " blocked\n";

    std::cout << "===== RANDOM SCENARIO SETTINGS =====" << std::endl;
    std::cout << "Attacker Vehicle: " << attackerVehicle << std::endl;
    std::cout << "Spoofed Identity: " << spoofedIdentity << std::endl;
    std::cout << "Victim Vehicle: " << victimVehicle << std::endl;
    std::cout << "Attack Time 1: " << attackTime1 << " s" << std::endl;
    std::cout << "Attack Time 2: " << attackTime2 << " s" << std::endl;
    std::cout << "Attack Time 3: " << attackTime3 << " s" << std::endl;
    std::cout << "Attack Time 4: " << attackTime4 << " s" << std::endl;

    NodeContainer vehicles;
    vehicles.Create(numVehicles);

    NodeContainer rsus;
    rsus.Create(numRsu);

    NodeContainer allNodes;
    allNodes.Add(vehicles);
    allNodes.Add(rsus);

    YansWifiChannelHelper channel = YansWifiChannelHelper::Default();
    YansWifiPhyHelper phy;
    phy.SetChannel(channel.Create());
    phy.Set("TxPowerStart", DoubleValue(33.0));
phy.Set("TxPowerEnd", DoubleValue(33.0));

    WifiHelper wifi;
    wifi.SetStandard(WIFI_STANDARD_80211a);

    WifiMacHelper mac;
    mac.SetType("ns3::AdhocWifiMac");

    NetDeviceContainer devices = wifi.Install(phy, mac, allNodes);

    // Experimental Wi-Fi drop tracing.
    for (uint32_t i = 0; i < devices.GetN(); ++i)
    {
        Ptr<WifiNetDevice> device =
            DynamicCast<WifiNetDevice>(devices.Get(i));

        if (!device)
            NS_FATAL_ERROR("Wi-Fi device not found");

        device->GetMac()->TraceConnectWithoutContext(
            "MacTx",
            MakeBoundCallback(&AiWifiMacTx, i));

        device->GetMac()->TraceConnectWithoutContext(
            "MacTx",
            MakeBoundCallback(&AiArpMacTx, i));

        device->GetMac()->TraceConnectWithoutContext(
            "MacRx",
            MakeBoundCallback(&AiArpMacRx, i));

        device->GetPhy()->TraceConnectWithoutContext(
            "PhyTxBegin",
            MakeBoundCallback(&AiWifiTxBegin, i));

        device->GetPhy()->TraceConnectWithoutContext(
            "PhyTxDrop",
            MakeBoundCallback(&AiWifiTxDrop, i));

        device->GetPhy()->TraceConnectWithoutContext(
            "PhyRxDrop",
            MakeBoundCallback(&AiWifiRxDrop, i));
    }

    std::cout << "[AI WIFI] Drop tracing enabled"
              << std::endl;



    MobilityHelper mobility;
    mobility.SetMobilityModel("ns3::ConstantPositionMobilityModel");
    mobility.Install(vehicles);

    mobility.SetMobilityModel("ns3::ConstantPositionMobilityModel");
    mobility.Install(rsus);

    rsus.Get(0)->GetObject<MobilityModel>()->SetPosition(Vector(50.0, 20.0, 0.0));
    rsus.Get(1)->GetObject<MobilityModel>()->SetPosition(Vector(140.0, 20.0, 0.0));

    std::ifstream file("/home/adnan/vanet/positions.txt");
    if (!file.is_open())
    {
        std::cerr << "Could not open /home/adnan/vanet/positions.txt" << std::endl;
        return 1;
    }

    int step, vehId;
    double x, y;

    while (file >> step >> vehId >> x >> y)
    {
        if (vehId >= 0 && vehId < (int)numVehicles)
        {
            Ptr<MobilityModel> mob = vehicles.Get(vehId)->GetObject<MobilityModel>();

            Simulator::Schedule(Seconds(step),
                                &MobilityModel::SetPosition,
                                mob,
                                Vector(x, y, 0.0));
        }
    }
    file.close();

    AodvHelper aodv;
    InternetStackHelper internet;
    internet.SetRoutingHelper(aodv);
    internet.Install(allNodes);

    // Dedicated AI report receiver on RSU 80.
    Ptr<Socket> aiRsuReceiver = Socket::CreateSocket(
        rsus.Get(0), UdpSocketFactory::GetTypeId());

    aiRsuReceiver->Bind(
        InetSocketAddress(Ipv4Address::GetAny(), 8100));

    aiRsuReceiver->SetRecvCallback(
        MakeCallback(&ReceiveAiReport));

    std::cout << "[RSU AI] Receiver configured on port 8100"
              << std::endl;


    // AODV ACTIVITY SCHEDULING
    for (uint32_t vid = 0; vid < numVehicles; ++vid)
    {
        Ptr<aodv::RoutingProtocol> protocol =
            vehicles.Get(vid)->GetObject<aodv::RoutingProtocol>();

        if (!protocol)
            NS_FATAL_ERROR("AODV protocol not found");

        const auto &a = vehicleActivity[vid];

        protocol->SetAttribute(
            "IsVehicleActive",
            BooleanValue(a.first <= 0.0));

        Simulator::Schedule(
            Seconds(a.first),
            [protocol]()
            {
                protocol->SetAttribute(
                    "IsVehicleActive",
                    BooleanValue(true));
            });

        Simulator::Schedule(
            Seconds(a.last),
            [protocol]()
            {
                protocol->SetAttribute(
                    "IsVehicleActive",
                    BooleanValue(false));
            });
    }


// Configure Black Hole on selected vehicle
if (attackerId >= numVehicles)
    {
        NS_FATAL_ERROR("Invalid attackerId: must be less than numVehicles");
    }

Ptr<aodv::RoutingProtocol> attackerAodv =
    vehicles.Get(attackerId)->GetObject<aodv::RoutingProtocol>();

if (attackerAodv)
{
    attackerAodv->SetAttribute("IsBlackhole", BooleanValue(enableBlackhole));

    std::cout << "[BLACKHOLE CONFIG] Vehicle " << attackerId << " flag "
                  << (enableBlackhole ? "enabled" : "disabled")
              << std::endl;
}
else
{
    std::cerr << "[ERROR] Could not find AODV on Vehicle " << attackerId
              << std::endl;
}
for (uint32_t i = 0; i < allNodes.GetN(); ++i)
{
    Ptr<Ipv4L3Protocol> ipv4 =
        allNodes.Get(i)->GetObject<Ipv4L3Protocol>();

    Ptr<ArpL3Protocol> arp =
        allNodes.Get(i)->GetObject<ArpL3Protocol>();

    if (arp)
    {
        arp->TraceConnectWithoutContext(
            "Drop",
            MakeBoundCallback(&AiArpDropTrace, allNodes.Get(i)->GetId()));
    }

    ipv4->TraceConnectWithoutContext(
        "Tx",
        MakeBoundCallback(&AiIpv4TxTrace, allNodes.Get(i)->GetId()));

    ipv4->TraceConnectWithoutContext(
        "UnicastForward",
        MakeBoundCallback(&ForwardTrace, allNodes.Get(i)->GetId()));

    ipv4->TraceConnectWithoutContext(
        "Rx",
        MakeBoundCallback(&RxTrace, allNodes.Get(i)->GetId()));

    ipv4->TraceConnectWithoutContext(
        "Drop",
        MakeBoundCallback(&AiIpv4DropTrace, allNodes.Get(i)->GetId()));

}

    Ipv4AddressHelper ipv4;
    ipv4.SetBase("10.1.1.0", "255.255.255.0");
    Ipv4InterfaceContainer interfaces = ipv4.Assign(devices);
    // AI MITIGATION: Configure alert receivers on vehicles.
    std::vector<Ptr<Socket>> mitigationReceivers;

    for (uint32_t i = 0; i < numVehicles; ++i)
    {
        Ptr<Socket> receiver = Socket::CreateSocket(
            vehicles.Get(i),
            UdpSocketFactory::GetTypeId());

        int result = receiver->Bind(
            InetSocketAddress(
                Ipv4Address::GetAny(), 8200));

        if (result != 0)
        {
            NS_FATAL_ERROR(
                "Cannot bind mitigation receiver on vehicle "
                << i);
        }

        receiver->SetRecvCallback(
            MakeCallback(&ReceiveMitigationAlert));

        mitigationReceivers.push_back(receiver);
    }

    std::cout << "[AI MITIGATION] "
              << mitigationReceivers.size()
              << " vehicle alert receivers configured"
              << std::endl;
    // AI MITIGATION: Configure RSU alert sender.
    aiIndependentRsuNode = rsus.Get(0);

    aiMitigationSender = Socket::CreateSocket(
        rsus.Get(0),
        UdpSocketFactory::GetTypeId());


    // ACK receiver at RSU 80, UDP port 8300.
    aiAckReceiver = Socket::CreateSocket(
        rsus.Get(0),
        UdpSocketFactory::GetTypeId());

    int ackBindResult = aiAckReceiver->Bind(
        InetSocketAddress(Ipv4Address::GetAny(), 8300));

    if (ackBindResult != 0)
    {
        NS_FATAL_ERROR("Cannot bind RSU ACK receiver");
    }

    aiAckReceiver->SetRecvCallback(
        MakeCallback(&ReceiveMitigationAck));

    std::cout << "[AI ACK RECEIVER READY] "
              << "RSU=" << rsus.Get(0)->GetId()
              << " Port=8300"
              << std::endl;

    aiMitigationVehicleAddresses.clear();

    for (uint32_t i = 0; i < numVehicles; ++i)
    {
        aiMitigationVehicleAddresses.push_back(
            interfaces.GetAddress(i));
    }

    std::cout << "[AI MITIGATION] "
              << "RSU alert sender configured. Targets="
              << aiMitigationVehicleAddresses.size()
              << std::endl;
    // Experimental live AI report: Vehicle 5, window 0-10.
    Ptr<Socket> aiVehicle5Sender = Socket::CreateSocket(
        vehicles.Get(5), UdpSocketFactory::GetTypeId());

    aiVehicle5Sender->Connect(InetSocketAddress(
        interfaces.GetAddress(numVehicles), 8100));

    Simulator::Schedule(
        Seconds(10.2),
        &SendAiWindowReport,
        aiVehicle5Sender,
        uint32_t(5),
        0.0,
        10.0);

    std::cout << "[AI LIVE] Vehicle 5 report scheduled at 10.2s"
              << std::endl;

    // Additional experimental AI windows for Vehicle 5.
    for (double start : {10.0, 20.0})
    {
        Simulator::Schedule(
            Seconds(start + 10.2),
            &SendAiWindowReport,
            aiVehicle5Sender,
            uint32_t(5),
            start,
            start + 10.0);
    }

    // Normal vehicle control: Vehicle 32.
    Ptr<Socket> aiVehicle32Sender = Socket::CreateSocket(
        vehicles.Get(32), UdpSocketFactory::GetTypeId());

    aiVehicle32Sender->Connect(InetSocketAddress(
        interfaces.GetAddress(numVehicles), 8100));

    for (double start : {30.0, 40.0})
    {
        Simulator::Schedule(
            Seconds(start + 10.2),
            &SendAiWindowReport,
            aiVehicle32Sender,
            uint32_t(32),
            start,
            start + 10.0);
    }

    std::cout << "[AI LIVE] Multi-window reports scheduled"
              << std::endl;

    // Independent AI evaluation from centralized ns-3 traces.
    // Diagnostic only: does not trigger mitigation.
    if (enableBlackhole && attackerId < numVehicles)
    {
        for (double start : {0.0, 10.0, 20.0, 30.0, 40.0})
        {
            Simulator::Schedule(
                Seconds(start + 10.21),
                &EvaluateAiWindowIndependent,
                attackerId,
                start,
                start + 10.0);
        }
    }

    // Normal vehicle control for independent AI evaluation.
    if (numVehicles > 32)
    {
        for (double start : {30.0, 40.0})
        {
            Simulator::Schedule(
                Seconds(start + 10.21),
                &EvaluateAiWindowIndependent,
                uint32_t(32),
                start,
                start + 10.0);
        }
    }

    std::cout
        << "[AI INDEPENDENT] "
        << "Independent centralized AI evaluation scheduled"
        << std::endl;


    // Diagnostic-only evaluation of normal control vehicles.
    if (normalAiEvaluation)
    {
        if (enableMitigation)
        {
            NS_FATAL_ERROR(
                "Normal AI evaluation requires enableMitigation=0");
        }

        const std::vector<std::pair<uint32_t, double>> controls = {
            {0, 10.0},
            {0, 20.0},
            {9, 10.0},
            {5, 10.0},
            {22, 20.0},
            {2, 10.0},
            {28, 20.0},
            {10, 20.0},
            {0, 30.0},
            {0, 40.0},
            {26, 20.0},
            {26, 30.0}
        };

        for (const auto& control : controls)
        {
            if (control.first >= numVehicles)
                continue;

            Simulator::Schedule(
                Seconds(control.second + 10.21),
                &EvaluateAiWindowIndependent,
                control.first,
                control.second,
                control.second + 10.0);
        }

        std::cout << "[AI NORMAL TEST READY] "
                  << "Windows=" << controls.size()
                  << " Mitigation=OFF"
                  << std::endl;
    }

    // BLACK HOLE AI REPORTS: Vehicle 20.
    if (enableBlackhole &&
        attackerId < numVehicles &&
        !disableAttackerAiReports)
    {
        Ptr<Socket> aiAttackerSender = Socket::CreateSocket(
            vehicles.Get(attackerId),
            UdpSocketFactory::GetTypeId());

        aiAttackerSender->Connect(InetSocketAddress(
            interfaces.GetAddress(numVehicles), 8100));

        for (double start : {0.0, 10.0, 20.0, 30.0, 40.0})
        {
            Simulator::Schedule(
                Seconds(start + 10.2),
                &SendAiWindowReport,
                aiAttackerSender,
                attackerId,
                start,
                start + 10.0);
        }

        std::cout << "[AI LIVE] Black Hole Node "
                  << attackerId
                  << " reports scheduled"
                  << std::endl;
    }
    // TEST: Vehicle 0 sends AI reports to RSU 80.
    Ptr<Socket> aiSender = Socket::CreateSocket(
        vehicles.Get(0), UdpSocketFactory::GetTypeId());

    aiSender->Connect(InetSocketAddress(
        interfaces.GetAddress(numVehicles), 8100));

    for (double t : {25.0, 27.0, 29.0})
    {
        Simulator::Schedule(Seconds(t), [aiSender]() {
            aiSender->Send(Create<Packet>(48));
        });
    }

    std::cout << "[AI TEST] Reports scheduled to RSU 80"
              << std::endl;


    // DENSE TRAFFIC: UDP receivers for all 80 vehicles
    std::vector<Ptr<Socket>> denseReceivers;
    std::vector<Ptr<Socket>> denseSenders;

    if (enableDenseTraffic)
    {
        denseSentPerVehicle.assign(numVehicles, 0);
        denseTotalSent = 0;

        for (uint32_t i = 0; i < numVehicles; ++i)
        {
            denseVehicleAddresses.push_back(
                interfaces.GetAddress(i));

            Ptr<Socket> receiver = Socket::CreateSocket(
                vehicles.Get(i),
                UdpSocketFactory::GetTypeId());

            if (receiver->Bind(
                    InetSocketAddress(
                        Ipv4Address::GetAny(), 7001)) != 0)
            {
                NS_FATAL_ERROR("Dense UDP bind failed");
            }

            receiver->SetRecvCallback(
                MakeCallback(&ReceivePacket));

            denseReceivers.push_back(receiver);
        }
    }

    // Schedule dense traffic for all active vehicles
    if (enableDenseTraffic)
    {
        for (uint32_t i = 0; i < numVehicles; ++i)
        {
            Ptr<Socket> sendSock = Socket::CreateSocket(
                vehicles.Get(i),
                UdpSocketFactory::GetTypeId());

            denseSenders.push_back(sendSock);

            const auto &a = vehicleActivity[i];
            double start = a.first + 0.001;

            if (start < a.last)
            {
                Simulator::Schedule(
                    Seconds(start),
                    &SendDenseTraffic,
                    sendSock, i, a.last);
            }
        }

        std::cout << "[DENSE TRAFFIC] "
                  << "Vehicles=80 Rate=10pps"
                  << std::endl;
    }

    uint16_t spoofPort = 7000;

    Ptr<Socket> recvSocket = Socket::CreateSocket(vehicles.Get(1), UdpSocketFactory::GetTypeId());
    InetSocketAddress local = InetSocketAddress(Ipv4Address::GetAny(), spoofPort);
    recvSocket->Bind(local);
    recvSocket->SetRecvCallback(MakeCallback(&ReceivePacket));
    if (!enableDenseTraffic)
    {
    Ptr<Socket> normalSocket = Socket::CreateSocket(vehicles.Get(0), UdpSocketFactory::GetTypeId());
    InetSocketAddress remoteNormal = InetSocketAddress(interfaces.GetAddress(1), spoofPort);
    normalSocket->Connect(remoteNormal);

    Simulator::Schedule(Seconds(2.0), &PrintAttackStep,
                        std::string("normal communication: vehicle0 starts periodic beacon transmission"));

    Simulator::Schedule(Seconds(2.0), &SendPeriodicMessageActive,
                        normalSocket,
                        0u, 1u,
                        std::string("msgType=BEACON;sender=vehicle0;claimedId=0;speed=16;posX=45;posY=80;lane=A1;status=normal"),
                        1.0 * trafficScale, 115.0);

    Ptr<Socket> normalSocket2 = Socket::CreateSocket(vehicles.Get(3), UdpSocketFactory::GetTypeId());
    normalSocket2->Connect(remoteNormal);

    Simulator::Schedule(Seconds(2.5), &SendPeriodicMessageActive,
                        normalSocket2,
                        3u, 1u,
                        std::string("msgType=BEACON;sender=vehicle3;claimedId=3;speed=14;posX=60;posY=90;lane=B1;status=normal"),
                        1.5 * trafficScale, 115.0);

    Ptr<Socket> normalSocket3 = Socket::CreateSocket(vehicles.Get(5), UdpSocketFactory::GetTypeId());
    normalSocket3->Connect(remoteNormal);

    Simulator::Schedule(Seconds(3.0), &SendPeriodicMessageActive,
                        normalSocket3,
                        5u, 1u,
                        std::string("msgType=TRAFFIC_STATUS;sender=vehicle5;claimedId=5;speed=12;posX=75;posY=95;density=medium;status=normal"),
                        2.0 * trafficScale, 115.0);

    // ADDITIONAL VANET TRAFFIC SOURCES

    // ADDITIONAL UDP RECEIVERS
    std::vector<Ptr<Socket>> extraReceivers;

    for (uint32_t receiverId : {2u, 4u, 6u, 8u})
    {
        Ptr<Socket> recvSock =
            Socket::CreateSocket(
                vehicles.Get(receiverId),
                UdpSocketFactory::GetTypeId());

        int result = recvSock->Bind(
            InetSocketAddress(
                Ipv4Address::GetAny(),
                spoofPort));

        if (result != 0)
        {
            NS_FATAL_ERROR("Failed to bind receiver socket");
        }

        recvSock->SetRecvCallback(
            MakeCallback(&ReceivePacket));

        extraReceivers.push_back(recvSock);
    }

    struct TrafficFlow
    {
        uint32_t sender;
        uint32_t receiver;
        double startTime;
        double interval;
        std::string message;
    };

    std::vector<TrafficFlow> flows = {
        {10, 1, 4.0, 1.5, "msgType=BEACON;sender=vehicle10;claimedId=10;status=normal"},
        {15, 2, 4.5, 1.8, "msgType=TRAFFIC_STATUS;sender=vehicle15;claimedId=15;density=medium"},
        {25, 4, 5.0, 1.2, "msgType=BEACON;sender=vehicle25;claimedId=25;status=normal"},
        {35, 4, 26.0, 2.0, "msgType=SAFETY_ALERT;sender=vehicle35;claimedId=35;event=road_hazard"},
        {45, 8, 6.0, 1.6, "msgType=TRAFFIC_STATUS;sender=vehicle45;claimedId=45;density=medium"}
    };

    for (const auto &flow : flows)
    {
        Ptr<Socket> sendSock =
            Socket::CreateSocket(vehicles.Get(flow.sender),
                                 UdpSocketFactory::GetTypeId());

        sendSock->Connect(
            InetSocketAddress(interfaces.GetAddress(flow.receiver), spoofPort));

        Simulator::Schedule(Seconds(flow.startTime),
                            &SendPeriodicMessageActive,
                            sendSock,
                            flow.sender,
                            flow.receiver,
                            flow.message,
                            flow.interval * trafficScale,
                            115.0);
    }
}

#if 0  // Disable spoofing attack in baseline scenario

    Ptr<Socket> maliciousSocket = Socket::CreateSocket(vehicles.Get(attackerVehicle), UdpSocketFactory::GetTypeId());
    InetSocketAddress remoteAttack = InetSocketAddress(interfaces.GetAddress(victimVehicle), spoofPort);
    maliciousSocket->Connect(remoteAttack);

    Simulator::Schedule(Seconds(attackTime1), &PrintAttackStep,
                        std::string("attack starts: vehicle19 launches ID spoofing"));

    Simulator::Schedule(Seconds(attackTime1), &PrintAttackStep,
                        std::string("vehicle19 pretends to be vehicle" + std::to_string(spoofedIdentity)));

    Simulator::Schedule(Seconds(attackTime1), &PrintAttackStep,
                        std::string("a fake accident alert is injected into the network"));

    Simulator::Schedule(Seconds(attackTime1), &SendMessage,
                        maliciousSocket,
                        std::string("msgType=SAFETY_ALERT;sender=vehicle19;claimedId=" + std::to_string(spoofedIdentity) +
                                    ";speed=18;posX=102;posY=55;event=accident_warning;priority=high;attack=spoofing"));
    sentPackets++;
    spoofedMessagesSent++;

    Simulator::Schedule(Seconds(attackTime1 + 2.0), &SendMessage,
                        maliciousSocket,
                        std::string("msgType=SAFETY_ALERT;sender=vehicle19;claimedId=" + std::to_string(spoofedIdentity) +
                                    ";speed=18;posX=104;posY=58;event=accident_warning;priority=high;attack=spoofing"));
    sentPackets++;
    spoofedMessagesSent++;

    Simulator::Schedule(Seconds(attackTime2), &SendMessage,
                        maliciousSocket,
                        std::string("msgType=SAFETY_ALERT;sender=vehicle19;claimedId=" + std::to_string(spoofedIdentity) +
                                    ";speed=17;posX=108;posY=60;event=accident_warning;priority=high;attack=spoofing"));
    sentPackets++;
    spoofedMessagesSent++;

    Simulator::Schedule(Seconds(attackTime2), &PrintAttackStep,
                        std::string("third spoofing phase: vehicle19 sends fake collision warning"));

    Simulator::Schedule(Seconds(attackTime2), &SendMessage,
                        maliciousSocket,
                        std::string("msgType=SAFETY_ALERT;sender=vehicle19;claimedId=" + std::to_string(spoofedIdentity) +
                                    ";speed=19;posX=112;posY=64;event=collision_warning;priority=high;attack=spoofing"));
    sentPackets++;
    spoofedMessagesSent++;

    Simulator::Schedule(Seconds(attackTime3), &PrintAttackStep,
                        std::string("fourth spoofing phase: vehicle19 sends fake emergency brake alert"));

    Simulator::Schedule(Seconds(attackTime3), &SendMessage,
                        maliciousSocket,
                        std::string("msgType=SAFETY_ALERT;sender=vehicle19;claimedId=" + std::to_string(spoofedIdentity) +
                                    ";speed=21;posX=118;posY=67;event=emergency_brake;priority=high;attack=spoofing"));
    sentPackets++;
    spoofedMessagesSent++;

    Simulator::Schedule(Seconds(attackTime4), &PrintAttackStep,
                        std::string("fifth spoofing phase: vehicle19 sends fake congestion message"));

    Simulator::Schedule(Seconds(attackTime4), &SendMessage,
                        maliciousSocket,
                        std::string("msgType=TRAFFIC_STATUS;sender=vehicle19;claimedId=" + std::to_string(spoofedIdentity) +
                                    ";speed=8;posX=125;posY=70;density=heavy;status=congested;attack=spoofing"));
    sentPackets++;
    spoofedMessagesSent++;

    uint16_t rsuPort = 8000;

    Ptr<Socket> rsuRecvSocket = Socket::CreateSocket(rsus.Get(0), UdpSocketFactory::GetTypeId());
    InetSocketAddress rsuLocal = InetSocketAddress(Ipv4Address::GetAny(), rsuPort);
    rsuRecvSocket->Bind(rsuLocal);
    rsuRecvSocket->SetRecvCallback(MakeCallback(&ReceivePacket));

    Ptr<Socket> maliciousRsuSocket = Socket::CreateSocket(vehicles.Get(attackerVehicle), UdpSocketFactory::GetTypeId());
    InetSocketAddress remoteRsu = InetSocketAddress(interfaces.GetAddress(numVehicles), rsuPort);
    maliciousRsuSocket->Connect(remoteRsu);

    Simulator::Schedule(Seconds(attackTime3), &PrintAttackStep,
                        std::string("second spoofing phase: vehicle19 pretends to be vehicle" + std::to_string(spoofedIdentity)));

    Simulator::Schedule(Seconds(attackTime3), &PrintAttackStep,
                        std::string("a fake speed value is sent to mislead the network"));

    Simulator::Schedule(Seconds(attackTime3), &SendMessage,
                        maliciousRsuSocket,
                        std::string("msgType=SPEED_REPORT;sender=vehicle19;claimedId=" + std::to_string(spoofedIdentity) +
                                    ";speed=120;posX=110;posY=60;event=fake_speed_report;priority=medium;attack=spoofing"));
    sentPackets++;
    spoofedMessagesSent++;
#endif  // End disabled spoofing attack
Ptr<OutputStreamWrapper> routingStream =
    Create<OutputStreamWrapper>(
        "/home/adnan/vanet-backups/aodv-routes.txt",
        std::ios::out);


    aodv.PrintRoutingTableAllAt(Seconds(10.0), routingStream);
aodv.PrintRoutingTableAllAt(Seconds(20.0), routingStream);
aodv.PrintRoutingTableAllAt(Seconds(30.0), routingStream);
   

    // Isolated negative-security tests; disabled by default.
    if (securityInjectionTest)
    {
        if (numVehicles <= 32)
        {
            NS_FATAL_ERROR(
                "Security injection test requires vehicles 5 and 32");
        }

        Ptr<Socket> testSender = Socket::CreateSocket(
            vehicles.Get(5),
            UdpSocketFactory::GetTypeId());

        auto inject = [testSender](
            std::string label,
            std::string payload,
            Ipv4Address destination,
            uint16_t port)
        {
            Ptr<Packet> packet = Create<Packet>(
                reinterpret_cast<const uint8_t*>(payload.data()),
                payload.size());

            int result = testSender->SendTo(
                packet,
                0,
                InetSocketAddress(destination, port));

            std::cout << "[SECURITY TEST INJECT] "
                      << "Time=" << Simulator::Now().GetSeconds()
                      << " Test=" << label
                      << " Payload=" << payload
                      << " SendResult=" << result
                      << std::endl;
        };

        Ipv4Address vehicle32Address =
            interfaces.GetAddress(32);

        Ipv4Address rsuAddress =
            interfaces.GetAddress(numVehicles);

        Simulator::Schedule(
            Seconds(15.0),
            [inject, vehicle32Address]() {
                inject(
                    "LEGACY_BLOCK",
                    "BLOCK;node=32",
                    vehicle32Address,
                    uint16_t(8200));
            });

        Simulator::Schedule(
            Seconds(16.0),
            [inject, vehicle32Address]() {
                inject(
                    "FORGED_BLOCK",
                    "BLOCK;node=32;id=999",
                    vehicle32Address,
                    uint16_t(8200));
            });

        Simulator::Schedule(
            Seconds(17.0),
            [inject, rsuAddress]() {
                inject(
                    "UNKNOWN_ACK",
                    "ACK;node=20;id=999;vehicle=5",
                    rsuAddress,
                    uint16_t(8300));
            });

        std::cout << "[SECURITY TEST READY] "
                  << "Unauthorized injection tests scheduled"
                  << std::endl;
    }

    Simulator::Stop(Seconds(simTime));
    Simulator::Run();
    PrintAiForwardingStats();
    PrintAiTtlStats();
    PrintAiUnifiedStats();
    uint32_t inactiveRx42 = 0;

    for (const auto& rx : aiRxEvents)
    {
        if (rx.node == 42 &&
            !IsVehicleActive(rx.node, rx.time))
        {
            ++inactiveRx42;
        }
    }

    std::cout << "[AI INACTIVE TEST] Node=42"
              << " InactiveRX=" << inactiveRx42
              << std::endl;

    if (enableDenseTraffic)
    {
        std::cout << "\n===== DENSE TRAFFIC RESULTS =====\n";
        std::cout << "Configured Vehicles: " << numVehicles << "\n";
        std::cout << "Target Rate: 10 packets/s/vehicle\n";
        std::cout << "Dense Packets Sent: "
                  << denseTotalSent << "\n";
        for (uint32_t i = 0; i < numVehicles; ++i)
        {
            std::cout << "[DENSE VEHICLE] ID=" << i
                      << " Sent=" << denseSentPerVehicle[i]
                      << " ActiveSeconds="
                      << vehicleActivity[i].last -
                         vehicleActivity[i].first
                      << "\n";
        }
    }
    std::cout << "\n===== RESULTS =====\n";
    std::cout << "Sent Packets: " << sentPackets << std::endl;
    std::cout << "Received Packets: " << receivedPackets << std::endl;

    double pdr = 0.0;
    if (sentPackets > 0)
    {
        pdr = (double)receivedPackets / sentPackets * 100.0;
    }

    std::cout << "PDR: " << pdr << " %" << std::endl;
    std::cout << "Packet Loss: " << (sentPackets - receivedPackets) << std::endl;

    double throughput = (totalBytes * 8.0) / simTime / 1000.0;
    std::cout << "Throughput: " << throughput << " Kbps" << std::endl;

    std::cout << "\n===== MESSAGE PROFILE =====\n";
    std::cout << "Beacon Messages: " << beaconMessages << std::endl;
    std::cout << "Safety Messages: " << safetyMessages << std::endl;
    std::cout << "Traffic Messages: " << trafficMessages << std::endl;

    std::cout << "\n===== ATTACK FIELD ANALYSIS =====\n";
    std::cout << "Attack-Causing Field: claimedId" << std::endl;
    std::cout << "Normal Example: sender=vehicle0, claimedId=0" << std::endl;
    std::cout << "Spoofed Example: sender=vehicle19, claimedId=" << spoofedIdentity << std::endl;
    std::cout << "Attack Condition: sender != claimedId" << std::endl;
double averageDelayMs = 0.0;

if (delaySamples > 0)
{
    averageDelayMs = totalDelayMs / delaySamples;
}

std::cout << "Average End-to-End Delay: "
          << averageDelayMs << " ms" << std::endl;
    double detectionAccuracy = 0.0;
    if (spoofedMessagesSent > 0)
    {
        detectionAccuracy = ((double)spoofedMessagesDetected / (double)spoofedMessagesSent) * 100.0;
    }

    double mitigationRate = 0.0;
    if (spoofedMessagesSent > 0)
    {
        mitigationRate = ((double)blockedSpoofedMessages / (double)spoofedMessagesSent) * 100.0;
    }

    std::cout << "\n===== SECURITY EVALUATION =====\n";
    std::cout << "Normal Messages: " << normalMessages << std::endl;
    std::cout << "Spoofed Messages Sent: " << spoofedMessagesSent << std::endl;
    std::cout << "Spoofed Messages Detected: " << spoofedMessagesDetected << std::endl;
    std::cout << "Detection Accuracy: " << detectionAccuracy << " %" << std::endl;
    std::cout << "Attacker Vehicle: " << attackerVehicle << std::endl;
    std::cout << "Spoofed Identity: " << spoofedIdentity << std::endl;
    std::cout << "Victim Vehicle: " << victimVehicle << std::endl;
    std::cout << "Detection Field: " << detectionField << std::endl;
    std::cout << "Blocked Spoofed Messages: " << blockedSpoofedMessages << std::endl;
    std::cout << "Mitigation Rate: " << mitigationRate << " %" << std::endl;

    Simulator::Destroy();
    visualFile.close();
    return 0;
}
