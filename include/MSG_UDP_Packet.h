//
// Created by radek on 025, 25-Feb-24.
//

#ifndef IPK24_CHAT_CLIENT_MSG_UDP_PACKET_H
#define IPK24_CHAT_CLIENT_MSG_UDP_PACKET_H

#include "UDP_Packet.h"

class MSG_UDP_Packet : public UDP_Packet {
  protected:
    string _display_name;
    string _msg_contents;
  public:
    const string &display_name = _display_name;
    const string &msg_contents = _msg_contents;

    MSG_UDP_Packet(unsigned short msgId, const string &displayName, const string &msgContents);
    explicit MSG_UDP_Packet(const vector<unsigned char> &new_buffer);
    void WritePacketContent() override;
    void ReadPacketContent() override;
    void PrintPacket() override;
};


#endif //IPK24_CHAT_CLIENT_MSG_UDP_PACKET_H
