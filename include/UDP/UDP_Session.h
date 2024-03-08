/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 8. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_UDP_SESSION_H
#define IPK24_CHAT_CLIENT_UDP_SESSION_H

#include "../arg_parse.h"

class UDP_Session {
  private:
    uint16_t msgId = 0;
  public:
    UDP_Session(ArgsClient args);
    static void Start(ArgsClient args, int sockfd);
};


#endif //IPK24_CHAT_CLIENT_UDP_SESSION_H
