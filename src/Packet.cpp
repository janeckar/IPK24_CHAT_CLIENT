/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 24. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../include/Packet.h"

const map<Packet::Type, const string> Packet::type_str = {
   {Packet::Type::CONFIRM, "CONFIRM"},
   {Packet::Type::REPLY, "REPLY"},
   {Packet::Type::AUTH, "AUTH"},
   {Packet::Type::JOIN, "JOIN"},
   {Packet::Type::MSG, "MSG"},
   {Packet::Type::ERR, "ERR"},
   {Packet::Type::BYE, "BYE"}
 };

const map<const string, Packet::Type> Packet::str_type = {
    {"CONFIRM", Packet::Type::CONFIRM},
    {"REPLY", Packet::Type::REPLY},
    {"AUTH", Packet::Type::AUTH},
    {"JOIN", Packet::Type::JOIN},
    {"MSG", Packet::Type::MSG},
    {"ERR", Packet::Type::ERR},
    {"BYE", Packet::Type::BYE}
};

const string Packet::IS = "IS";
const string Packet::AS = "AS";
const string Packet::FROM = "FROM";
const string Packet::USING = "USING";
const string Packet::CRLF = "\r\n";
const string Packet::OK = "OK";
const string Packet::NOK = "NOK";

void Packet::WritePacketContent() {
  throw std::logic_error("WritePacketContent method is not implemented!");
}

void Packet::ReadPacketContent() {
  throw std::logic_error("ReadPacketContent method is not implemented!");
}

Packet::Type Packet::GetPacketType() const {
  throw std::logic_error("GetPacketType method is not implemented!");
}

void Packet::PrintPacket() const {
  throw std::logic_error("Print method is not implemented!");
}