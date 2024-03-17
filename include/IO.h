/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_IO_H
#define IPK24_CHAT_CLIENT_IO_H

#include <queue>
#include <string>

namespace io {
  // output
  void printIncomingError(const std::string & displayName, const std::string & messageContent);
  void printInternalError(const std::string & errorMsg);
  void printMessage(const std::string & displayName, const std::string & messageContent);
  void printReply(bool result, const std::string & reason);
  void printCommandHelp();
  void exitInternalError(const std::string & error);
  void dbgError(const std::string & error);

  // input
  void readRedirectedFileToStdin(std::queue<std::string> & lines);
  void readLineFromStdin(std::queue<std::string> & lines);
}


#endif //IPK24_CHAT_CLIENT_IO_H
