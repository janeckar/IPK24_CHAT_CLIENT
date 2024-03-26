/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 24. 3. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../../include/TCP/TCP_Transmission.h"
#include "../../include/helpful_functions.h"
#include "../../include/IO.h"
#include "../../include/Str.h"

TCP_Transmission::TCP_Transmission(int sock_fd) {
  recvBuffer.reserve(MAX_PACKET_LENGHT);
  sockfd = sock_fd;
}

void TCP_Transmission::SendPacket(TCP_Packet &packet) const {
  string message = packet.GetMsg();
  long result = send(sockfd, message.data(), message.size(), 0);
  if(result == -1){
    close(sockfd);
    io::exitInternalError("Send failed.");
  }
  if(io::debug){
    io::printSentPrefix();
    packet.PrintPacket();
  }
}

void TCP_Transmission::ReceivePacket() {
  string message;
  recvBuffer.resize(MAX_PACKET_LENGHT);
  long lenght = recv(sockfd, recvBuffer.data(), MAX_PACKET_LENGHT, 0);
  recvBuffer.resize(lenght);
  partialMsgBuff.append(recvBuffer);
  while(!(message = str::getTCPMessage(partialMsgBuff)).empty()){
    messages.push(message);
  }
}

string TCP_Transmission::GetPendingMessage() {
  string pendingMsg = messages.front();
  messages.pop();
  return pendingMsg;
}
