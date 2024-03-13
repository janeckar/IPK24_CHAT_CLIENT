/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 12. 3. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_UDP_TRANSMISSION_H
#define IPK24_CHAT_CLIENT_UDP_TRANSMISSION_H

#include <iostream>
#include <arpa/inet.h>
#include <sys/types.h>
#include <unistd.h>
#include <netdb.h>
#include <vector>
#include "../arg_parse.h"

using namespace std;

const int MAX_PACKET_LENGHT = 1500;

class UDP_Transmission {
  private:
    vector<unsigned char> buffer;
    struct sockaddr_in server;
    u_int32_t udpRetransmissions;
    int sockfd;
  public:
    UDP_Transmission(const ArgsClient & args, int sock_fd);
    vector<unsigned char> GetBuffer() { return buffer; };
    u_int16_t GetUdpRetransmissions() { return udpRetransmissions; };
    void SendPacket(const vector<unsigned char> & buffer);
    bool ReceivePacket();
    bool ReceivePacketCheckSrcPort();
    bool TryReceivePacket();
    bool TryReceivePacketCheckSrcPort();
};


#endif //IPK24_CHAT_CLIENT_UDP_TRANSMISSION_H
