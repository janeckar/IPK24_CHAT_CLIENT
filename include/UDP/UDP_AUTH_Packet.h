/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_UDP_AUTH_PACKET_H
#define IPK24_CHAT_CLIENT_UDP_AUTH_PACKET_H

#include "UDP_Packet.h"

class UDP_AUTH_Packet : public UDP_Packet {
  protected:
    string _username;
    string _display_name;
    string _secret;
  public:
    const string &username = _username;
    const string &display_name = _display_name;
    const string &secret = _secret;

    UDP_AUTH_Packet(unsigned short msgId, const string &userName, const string &displayName, const string &secret);
    explicit UDP_AUTH_Packet(const vector<unsigned char> &new_buffer);
    void WritePacketContent() override;
    void ReadPacketContent() override;
};

#endif //IPK24_CHAT_CLIENT_UDP_AUTH_PACKET_H
