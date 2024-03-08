/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 7. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_ARG_PARSE_H
#define IPK24_CHAT_CLIENT_ARG_PARSE_H

#include <sys/socket.h>

const uint16_t IPK24CHAT_SERVER_PORT = 4567;
const uint32_t IPK24CHAT_DEFAULT_TIMEOUT = 250; // ms
const uint32_t IPK24CHAT_DEFAULT_RETRANSMISSIONS = 3;

struct ArgsClient {
    __socket_type socketType = SOCK_STREAM;
    const char* hostname_ipaddress = "";
    uint16_t server_port = IPK24CHAT_SERVER_PORT;
    uint32_t udp_timeout = IPK24CHAT_DEFAULT_TIMEOUT;
    u_int32_t udp_retransmissions= IPK24CHAT_DEFAULT_RETRANSMISSIONS;
};

int connectClientSocket(const ArgsClient & args);

ArgsClient parse_args(int argc, char *argv[]);

#endif //IPK24_CHAT_CLIENT_ARG_PARSE_H
