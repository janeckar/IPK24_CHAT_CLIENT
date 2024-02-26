#include <iostream>
#include "include/Str.h"
#include "include/Packet.h"
#include "include/MSG_UDP_Packet.h"

using namespace std;

int main() {
  std::string hello = "Hello World!";
  cout << str::to_upper(hello) << endl;
  cout << sizeof(long) << endl;
  MSG_UDP_Packet packet(9, "Temeraire", "Welcome in our intro");
  packet.PrintPacket();
  cout << "Type: " << Packet::type_str.at(Packet::Type::MSG) << " id: "
       << packet.msg_id << " name: " << packet.display_name << " msg: "
       << packet.msg_contents << endl;
  packet.WritePacketContent();
  packet.PrintPacket();
  cout << "Type: " << Packet::type_str.at(Packet::Type::MSG) << " id: "
       << packet.msg_id << " name: " << packet.display_name << " msg: "
       << packet.msg_contents << endl;
  return 0;
}
