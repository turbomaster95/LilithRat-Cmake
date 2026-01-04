#include "PacketStructs.h"

#include <winsock2.h>   // MUST come first
#include <windows.h>

#include <cstring>
#include <cstdint>
#include <string>

namespace PS
{
    Message::Message(std::string msg)
        : message(std::move(msg))
    {
    }

    Packet Message::toPacket(PacketType _packettype)
    {
        const int32_t msgLen = static_cast<int32_t>(message.size());

        const int packetsize =
            sizeof(int32_t) * 2 + msgLen;

        char* buffer = new char[packetsize];

        const int32_t packettype = htonl(static_cast<int32_t>(_packettype));
        const int32_t messagesize = htonl(msgLen);

        std::memcpy(buffer, &packettype, sizeof(int32_t));
        std::memcpy(buffer + sizeof(int32_t), &messagesize, sizeof(int32_t));
        std::memcpy(buffer + sizeof(int32_t) * 2, message.data(), msgLen);

        Packet p(buffer, packetsize);  // assumes Packet takes ownership
        return p;
    }
}
