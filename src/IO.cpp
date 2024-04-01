/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include <iostream>
#include <sstream>
#include <poll.h>
#include "../include/IO.h"

using namespace std;

const int BUFFER_SIZE = 100;

void io::printInternalError(const std::string &errorMsg) {
  cerr << "ERR: " << errorMsg << endl;
}

void io::printIncomingError(const std::string &displayName, const std::string &messageContent) {
  cerr << "ERR FROM " << displayName << ": " << messageContent << endl;
}

void io::printMessage(const std::string &displayName, const std::string &messageContent) {
  if(!debug) {
    cout << displayName << ": " << messageContent << endl;
  } else {
    cerr << displayName << ": " << messageContent << endl;
  }
}

void io::printReply(bool result, const std::string &reason) {
  if(result){
    cerr << "Success: " << reason << endl;
  } else {
    cerr << "Failure: " << reason << endl;
  }
}

void io::printConfirm(uint16_t refMsgID) {
  cerr << "|CONFIRM|" << refMsgID << "|" << endl;
}

void io::printAuth(uint16_t msgID, const std::string &username, const std::string &secret, const std::string &displayName) {
  cerr << "|AUTH|" << msgID << "| Username: " << username << ", Secret: " << secret << ", DisplayName: " << displayName << endl;
}

void io::printAuth(const std::string &username, const std::string &secret, const std::string &displayName) {
  cerr << "|AUTH|" << " Username: " << username << ", Secret: " << secret << ", DisplayName: " << displayName << endl;
}

void io::printJoin(uint16_t msgID, const std::string &channelID, const std::string & displayName) {
  cerr << "|JOIN|" << msgID << "| ChannelID: " << channelID << ", DisplayName: " << displayName << endl;
}

void io::printJoin(const std::string &channelID, const std::string & displayName) {
  cerr << "|JOIN|" << " ChannelID: " << channelID << ", DisplayName: " << displayName << endl;
}

void io::printBye(uint16_t msgID) {
  cerr << "|BYE|" << msgID << "|" << endl;
}

void io::printBye() {
  cerr << "|BYE|" << endl;
}

void io::printSentPrefix() {
  cerr << ">>";
}

void io::printCommandHelp(){
  cout << "========================================================================================" << endl
       << "Commands are prefixed with '/' and all fields in {} cannot contain spaces." << endl
       << "/auth {Username} {Secret} {DisplayName} ... authorize user, sets displayName " << endl
       << "   and joins user to default channel" << endl
       << "/join  {ChannelID} ........................ connects to specific channel" << endl
       << "/rename {DisplayName} ..................... locally changes user name which is displayed" << endl
       << "/help ..................................... prints this help" << endl
       << "========================================================================================" << endl;
}

void io::printCommandTestHelp(){
  cout << "========================================================================================" << endl
       << "Commands are prefixed with '/' and all fields in {} cannot contain spaces." << endl
       << "/auth {Username} {Secret} {DisplayName} ... authorize user, sets displayName " << endl
       << "   and joins user to default channel" << endl
       << "/join  {ChannelID} ........................ connects to specific channel" << endl
       << "/rename {DisplayName} ..................... locally changes user name which is displayed" << endl
       << "/reply {result} {DisplayName} {MsgContent} ... sends reply packet" << endl
       << "/loose {packet_type\\CONFIRM} ............. throws away specific packet" << endl
       << "/expect {packet_type\\CONFIRM} ............ expects specific packet type" << endl
       << "/error {errMsg} ........................... sends error packet" << endl
       << "/help ..................................... prints this help" << endl
       << "========================================================================================" << endl;
}

void io::exitInternalError(const std::string & error){
  printInternalError(error);
  exit(EXIT_FAILURE);
}

void io::printDbg(const std::string &error) {
  if(debug) {
    cerr << "Debug: " << error << endl;
  }
}

void io::readRedirectedFileToStdin(Command & commands) {
  stringstream file;
  string line;
  char buffer[BUFFER_SIZE];
  do {
    cin.read(buffer, BUFFER_SIZE);
    file.write(buffer, cin.gcount());
  } while (cin.gcount() == BUFFER_SIZE);
  // push all lines into queue
  while (getline(file, line)) {
    if(line.back() == '\r'){
      line.pop_back();
    }
    commands.Push(line);
  }
  commands.SetEndOfFile();
}

void io::readLineFromStdin(Command & commands, short & pollEvents) {
  string line;
  getline(cin, line);
  if(!cin.eof()) {
    if(line.back() == '\r'){
      line.pop_back();
    }
    commands.Push(line);
  } else {
    commands.SetEndOfFile();
    pollEvents = POLLREMOVE;
  }
}