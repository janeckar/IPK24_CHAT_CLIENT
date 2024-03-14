/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 22. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_UDP_PACKET_H
#define IPK24_CHAT_CLIENT_UDP_PACKET_H

#include <vector>
#include "../Packet.h"

using namespace std;

class UDP_Packet : public Packet {
  private:
    static string ReadString(const unsigned char *&buff_ptr, unsigned int &remainder);
    static unsigned char ReadByte(const unsigned char *&buff_ptr, unsigned int &remainder);
  protected:
    vector<unsigned char> buffer;
    uint16_t msg_id;

    static unsigned short ReadMsgId(const unsigned char **buff_ptr, unsigned int &remainder);
    static Packet::Type ReadType(const unsigned char *&buff_ptr, unsigned int &remainder);
    static bool ReadBool(const unsigned char *&buff_ptr, unsigned int &remainder);
    static string ReadDisplayName(const unsigned char *&buff_ptr, unsigned int &remainder);
    static string ReadMsgContents(const unsigned char *&buff_ptr, unsigned int &remainder);
    static string ReadUsername(const unsigned char *&buff_ptr, unsigned int &remainder);
    static string ReadChannelId(const unsigned char *&buff_ptr, unsigned int &remainder);
    static string ReadSecret(const unsigned char *&buff_ptr, unsigned int &remainder);
    void AppendMsgIdToBuffer(unsigned short msgId);
    void AppendTypeToBuffer(Packet::Type packet_type);
    void AppendBoolToBuffer(bool value);
    void AppendStringToBuffer(string str);
  public:
    vector<unsigned char> GetBuffer() { return buffer; };
    uint16_t GetMsgId() { return msg_id; };

    const vector<unsigned char> &GetPacketContent();
    static Packet::Type GetPacketType(const vector<unsigned char> &buffer);
    Packet::Type GetPacketType() override;
};

#endif //IPK24_CHAT_CLIENT_UDP_PACKET_H
