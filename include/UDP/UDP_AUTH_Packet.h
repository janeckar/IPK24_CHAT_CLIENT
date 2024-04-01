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
    string username;
    string display_name;
    string secret;
  public:
    const string & GetUsername() { return username; };
    const string & GetDisplayName() { return display_name; };
    const string & GetSecret() { return secret; };

    UDP_AUTH_Packet(unsigned short msgId, const string &userName, const string &displayName, const string &secret);
    explicit UDP_AUTH_Packet(const vector<unsigned char> &new_buffer);
    void WritePacketContent() override;
    [[nodiscard]] Type GetPacketType() const override;
    void ReadPacketContent() override;
    void PrintPacket() const override;
};

#endif //IPK24_CHAT_CLIENT_UDP_AUTH_PACKET_H
