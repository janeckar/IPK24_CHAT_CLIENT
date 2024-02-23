/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 22. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../include/TCP_Packet.h"
#include <iostream>

const string & TCP_Packet::GetPacketContent() {
  const string & msg_ref = msg;
  return msg_ref;
}

Packet::Type TCP_Packet::GetPacketType(string msg_str) {
  string msg_type;
  for(char c: msg_str){
    if(c == ' ' && ("msg" == msg_type. std::toupper())){
      std::toupper(msg_type)
      // check for Equality with "MSG" or "ERROR"

    }

    msg_type

  }
}