/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 8. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_TCP_SESSION_H
#define IPK24_CHAT_CLIENT_TCP_SESSION_H

#include "../helpful_functions.h"

class TCP_Session {
  private:
  public:
    TCP_Session(ArgsClient args);
    static void Start(ArgsClient args);
};


#endif //IPK24_CHAT_CLIENT_TCP_SESSION_H
