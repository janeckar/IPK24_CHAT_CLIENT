/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 28. 3. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../../include/UDP/UDP_DemoServer_Session.h"

void UDP_DemoServer_Session::HandleCommand(Command &strCmd, UDP_Transmission &transmission) {
  UDP_Session::HandleCommand(strCmd, transmission);
}

void UDP_DemoServer_Session::HandleSessionStartOrAuth(Command &commands, UDP_Transmission &transmission) {
  UDP_Session::HandleSessionStartOrAuth(commands, transmission);
}

void UDP_DemoServer_Session::HandleSessionAuthorized(Command &commands, UDP_Transmission &transmission) {
  UDP_Session::HandleSessionAuthorized(commands, transmission);
}

void UDP_DemoServer_Session::HandleSessionError(UDP_Transmission &transmission) {
  UDP_Session::HandleSessionError(transmission);
}

void UDP_DemoServer_Session::HandleSessionBye(UDP_Transmission &transmission) {
  UDP_Session::HandleSessionBye(transmission);
}

void UDP_DemoServer_Session::HandleSessionTimeout(Command &commands, UDP_Transmission &transmission) {
  UDP_Session::HandleSessionTimeout(commands, transmission);
}

void UDP_DemoServer_Session::HandleSigint(UDP_Transmission &transmission) {
  UDP_Session::HandleSigint(transmission);
}
