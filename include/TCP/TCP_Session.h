/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 8. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_TCP_SESSION_H
#define IPK24_CHAT_CLIENT_TCP_SESSION_H

#include "../Session.h"
#include "../helpful_functions.h"


class TCP_Session : public Session {
  protected:

  public:
    TCP_Session() = default;
    static void Start(int sockfd);
};


#endif //IPK24_CHAT_CLIENT_TCP_SESSION_H
