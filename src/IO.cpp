/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include <iostream>
#include <sstream>
#include "../include/IO.h"

using namespace std;

const bool debug = true; // TODO before release set to false
const int BUFFER_SIZE = 100;

void io::printInternalError(const std::string &errorMsg) {
  cerr << "ERROR: " << errorMsg << endl;
}

void io::printIncomingError(const std::string &displayName, const std::string &messageContent) {
  cerr << "ERROR FROM " << displayName << ": " << messageContent << endl;
}

void io::printMessage(const std::string &displayName, const std::string &messageContent) {
  cout << displayName << ": " << messageContent << endl;
}

void io::printReply(bool result, const std::string &reason) {
  if(result){
    cerr << "Success: " << reason << endl;
  } else {
    cerr << "Failure: " << reason << endl;
  }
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

void io::exitInternalError(const std::string & error){
  printInternalError(error);
  exit(EXIT_FAILURE);
}

void io::dbgError(const std::string &error) {
  if(debug) {
    cerr << "Debug: " << error << endl;
  }
}

void io::readRedirectedFileToStdin(std::queue<std::string> & lines) {
  stringstream file;
  string line;
  char buffer[BUFFER_SIZE];
  do {
    cin.read(buffer, BUFFER_SIZE);
    file.write(buffer, cin.gcount());
  } while (cin.gcount() == BUFFER_SIZE);
  // push all lines into queue
  while (getline(file, line)) {
    lines.push(line);
  }
}

void io::readLineFromStdin(std::queue<std::string> & lines) {
  string line;
  getline(cin, line);
  lines.push(line);
}