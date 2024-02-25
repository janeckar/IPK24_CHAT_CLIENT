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

    static unsigned short ReadMsgId(const unsigned char *&buff_ptr, unsigned int &remainder);
    static Packet::Type ReadType(const unsigned char *&buff_ptr, unsigned int &remainder);
    static string ReadString(const unsigned char *&buff_ptr, unsigned int &remainder);
    void AppendMsgIdToBuffer(unsigned short msgId);
    void AppendTypeToBuffer(Packet::Type packet_type);
    void AppendStringToBuffer(string str);
  public:
    unsigned short msg_id;

    const vector<unsigned char> &GetPacketContent();
    static Packet::Type GetPacketType(const vector<unsigned char> &buffer);
};

#endif //IPK24_CHAT_CLIENT_UDP_PACKET_H
