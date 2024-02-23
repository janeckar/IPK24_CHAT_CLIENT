/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 22. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_UDP_PACKET_H
#define IPK24_CHAT_CLIENT_UDP_PACKET_H

#include <vector>
#include "Packet.h"

using namespace std;

class UDP_Packet : Packet {
  protected:
    vector<unsigned char> buffer;
    void WritePacketContent() override;
  public:
    unsigned short msg_id;

    vector<unsigned char> GetPacketBuffer();
    void ReadPacketContent() override;

};

#endif //IPK24_CHAT_CLIENT_UDP_PACKET_H
