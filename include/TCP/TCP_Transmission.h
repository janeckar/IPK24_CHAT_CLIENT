/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 24. 3. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_TCP_TRANSMISSION_H
#define IPK24_CHAT_CLIENT_TCP_TRANSMISSION_H

#include <queue>
#include "TCP_Packet.h"

class TCP_Transmission {
  private:
    string recvBuffer;
    string partialMsgBuff;
    queue<string> messages;
    TCP_Packet sentPacket;
    bool waitingReply = false;
    int sockfd;
  public:
    explicit TCP_Transmission(int sock_fd);
    [[nodiscard]] bool IsWaitingReply() const { return waitingReply; };
    void SetWaitingForReply() { waitingReply = true; };
    void ClearWaitingForReply() { waitingReply = false; };
    /**
     * Send packet just one time
     * @param packet packet to be sent
     */
    void SendPacket(TCP_Packet & packet) const;

    /**
     * Method which purpose is to receive bytes from established connection
     * @brief blocking operation
     */
    void ReceivePacket();

    /**
     * Testing method for availability of messages
     * @return true whether there is message ready to be read
     */
    [[nodiscard]] bool IsPendingMessage() const { return !messages.empty();};
    /**
     * Removes one message from queue
     * @return first message in queue
     */
    [[nodiscard]] string GetPendingMessage();

    [[nodiscard]] int GetSockFd() const { return sockfd; };
};


#endif //IPK24_CHAT_CLIENT_TCP_TRANSMISSION_H
