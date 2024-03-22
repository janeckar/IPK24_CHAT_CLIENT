/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_UDP_ERR_PACKET_H
#define IPK24_CHAT_CLIENT_UDP_ERR_PACKET_H

#include "UDP_Packet.h"

class UDP_ERR_Packet : public UDP_Packet {
  protected:
    string display_name;
    string msg_contents;
  public:
    const string & GetDisplayName() { return display_name; };
    const string & GetMsgContents() { return msg_contents; };

    UDP_ERR_Packet(unsigned short msgId, const string &displayName, const string &msgContents);
    explicit UDP_ERR_Packet(const vector<unsigned char> &new_buffer);
    void WritePacketContent() override;
    void ReadPacketContent() override;
    [[nodiscard]] Type GetPacketType() const override;
    void PrintPacket() const override;
};


#endif //IPK24_CHAT_CLIENT_UDP_ERR_PACKET_H
