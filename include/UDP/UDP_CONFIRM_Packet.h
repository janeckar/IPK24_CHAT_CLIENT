/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_UDP_CONFIRM_PACKET_H
#define IPK24_CHAT_CLIENT_UDP_CONFIRM_PACKET_H

#include "UDP_Packet.h"

class UDP_CONFIRM_Packet : public UDP_Packet {
  protected:
  public:
    explicit UDP_CONFIRM_Packet(unsigned short msgId);
    explicit UDP_CONFIRM_Packet(const vector<unsigned char> &new_buffer);
    void WritePacketContent() override;
    [[nodiscard]] Type GetPacketType() const override;
    void ReadPacketContent() override;
    void PrintPacket() const override;
};

#endif //IPK24_CHAT_CLIENT_UDP_CONFIRM_PACKET_H
