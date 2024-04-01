/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 29. 3. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../../include/TCP/TCP_DemoServer_Session.h"

// protected

void TCP_DemoServer_Session::ProcessErr(TCP_Packet & sentPacket, TCP_Transmission & transmission, const string & errMsg) {

}

void TCP_DemoServer_Session::ProcessBye(TCP_Packet & sentPacket, TCP_Transmission & transmission) {

}

// public

void TCP_DemoServer_Session::HandleCommand(Command & cmd, TCP_Packet & sentPacket, TCP_Transmission & transmission) {

}

void TCP_DemoServer_Session::HandleStartOrAuth(TCP_Packet & sentPacket, TCP_Transmission & transmission) {

}

void TCP_DemoServer_Session::HandleAuthorized(TCP_Packet & sentPacket, TCP_Transmission & transmission) {

}

void TCP_DemoServer_Session::HandleSigint(TCP_Packet & sentPacket, TCP_Transmission & transmission) {

}
