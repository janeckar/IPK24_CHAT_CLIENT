/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_UDP_JOIN_PACKET_H
#define IPK24_CHAT_CLIENT_UDP_JOIN_PACKET_H

#include "UDP_Packet.h"

class UDP_JOIN_Packet : public UDP_Packet {
  protected:
    string channel_id;
    string display_name;
  public:
    const string & GetChannelId() { return channel_id; };
    const string & GetDisplayName() { return display_name; }

    UDP_JOIN_Packet(unsigned short msgId, const string &channelId, const string &displayName);
    explicit UDP_JOIN_Packet(const vector<unsigned char> &new_buffer);
    void WritePacketContent() override;
    void ReadPacketContent() override;
    [[nodiscard]] Type GetPacketType() const override;
    void PrintPacket() const override;
};


#endif //IPK24_CHAT_CLIENT_UDP_JOIN_PACKET_H
